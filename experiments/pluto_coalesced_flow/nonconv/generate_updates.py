#!/usr/bin/env python3
"""Generate one MiniVGGNet Momentum SGD baseline per trainable layer shape."""

import argparse
import csv
import json
from pathlib import Path
import re
import shlex
import shutil
import subprocess

from study import FLAGS, digest, flow, parse_schedule


LAYERS = {
    "conv": {
        "conv1_1": (864, 32),
        "conv1_2": (9216, 32),
        "conv2_1": (18432, 64),
        "conv2_2": (36864, 64),
    },
    "fc": {"fc1": (4096 * 512, 512), "fc2": (512 * 100, 100)},
    "operators": {"bn1_bn2": (32, 32), "bn3_bn4": (64, 64), "bn5": (512, 512)},
}


def wrapper(layer, count_a, count_b, batchnorm):
    a, b = ("gamma", "beta") if batchnorm else ("weights", "bias")
    decay = "0.0f" if batchnorm else "5e-4f"
    return f"""
void update_{layer}(float {a}[restrict {count_a}],
                    float v_{a}[restrict {count_a}],
                    const float d_{a}[restrict {count_a}],
                    float {b}[restrict {count_b}],
                    float v_{b}[restrict {count_b}],
                    const float d_{b}[restrict {count_b}],
                    float lr)
{{
    update_tensor({a}, v_{a}, d_{a}, {count_a}, {decay}, lr);
    update_tensor({b}, v_{b}, d_{b}, {count_b}, 0.0f, lr);
}}
"""


SCALAR = """#include <math.h>

static void update_tensor(float *restrict w, float *restrict v, const float *restrict dw,
                          int count, float decay, float lr)
{
#pragma scop
    for (int p = 0; p < count; ++p) {
        v[p] = fmaf(-lr, fmaf(decay, w[p], dw[p]), 0.9f * v[p]);
        v[p] = v[p] > 1.0f ? 1.0f : (v[p] < -1.0f ? -1.0f : v[p]);
        w[p] += v[p];
    }
#pragma endscop
}
"""


RVV = r"""#include <stddef.h>

enum { update_tile_width = @WIDTH@ };

static inline void update_strip(float *w, float *v, const float *dw, float decay, float lr)
{
    const float momentum = 0.9f;
    const float lo = -1.0f, hi = 1.0f;
    asm volatile(
        "vle32.v v2, (%[v])\n\t"
        "vle32.v v4, (%[dw])\n\t"
        "vle32.v v6, (%[w])\n\t"
        "vfmacc.vf v4, %[decay], v6\n\t"
        "vfmul.vf v2, v2, %[momentum]\n\t"
        "vfnmsac.vf v2, %[lr], v4\n\t"
        "vmfgt.vf v0, v2, %[hi]\n\t"
        "vfmerge.vfm v2, v2, %[hi], v0\n\t"
        "vmflt.vf v0, v2, %[lo]\n\t"
        "vfmerge.vfm v2, v2, %[lo], v0\n\t"
        "vfadd.vv v6, v6, v2\n\t"
        "vse32.v v2, (%[v])\n\t"
        "vse32.v v6, (%[w])"
        :
        : [w] "r"(w), [v] "r"(v), [dw] "r"(dw), [decay] "f"(decay), [lr] "f"(lr),
          [momentum] "f"(momentum), [lo] "f"(lo), [hi] "f"(hi)
        : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
}

static void update_tensor(float *restrict w, float *restrict v, const float *restrict dw,
                          size_t count, float decay, float lr)
{
    size_t full_vl;
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
                 : "=r"(full_vl) : "r"((size_t)update_tile_width));

    size_t tile = 0;
    for (; count - tile >= update_tile_width; tile += update_tile_width) {
        const size_t end = tile + update_tile_width;
        for (size_t p = tile; p < end; p += full_vl)
            update_strip(w + p, v + p, dw + p, decay, lr);
    }
    for (size_t p = tile; p < count;) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
                     : "=r"(vl) : "r"(count - p));
        update_strip(w + p, v + p, dw + p, decay, lr);
        p += vl;
    }
}
"""

def tile_width(directory):
    stored = json.loads((directory / "schedule.json").read_text())
    if parse_schedule((directory / "pluto.log").read_text()) != stored:
        raise ValueError(f"{directory}: schedule.json disagrees with the Pluto log")
    phase = stored["After tiling"]
    if set(phase) != {"S1", "S2", "S3"}:
        raise ValueError(f"{directory}: expected velocity, clamp and parameter statements")
    band = phase["S1"][:2]
    if not (len(band) == 2 and re.fullmatch(r"p/\d+", band[0]) and band[1] == "p"):
        raise ValueError(f"{directory}: unsupported tile band {band}")
    if any(phase[name][:2] != band for name in ("S2", "S3")) or (
            [phase[name][2:] for name in ("S1", "S2", "S3")] != sorted(phase[name][2:] for name in phase)):
        raise ValueError(f"{directory}: the update statements do not share the tile in dependence order")
    width = int(band[0][2:])
    if width <= 0 or width & (width - 1):
        raise ValueError(f"{directory}: uniform VL requires a power-of-two full tile")
    return width


def generate(pluto, family, layer, sizes, retile):
    count_a, count_b = sizes
    batchnorm = family == "operators"
    layout = "NC" if family == "fc" else "FLAT"
    directory = flow(family) / "minivggnet" / layer / "update" / layout
    harness = directory / "harness"
    harness.mkdir(parents=True, exist_ok=True)
    entry = wrapper(layer, count_a, count_b, batchnorm)
    scalar = directory / "scalar.c"
    snapshot = directory / "source_hashes.json"
    if retile or not snapshot.exists():
        scalar.write_text(SCALAR + entry)
        command = [str(pluto), "scalar.c", *FLAGS, "-o", "tiled.c"]
        (directory / "pluto_command.txt").write_text(shlex.join(command) + "\n")
        with (directory / "pluto.log").open("w") as log:
            subprocess.run(command, cwd=directory, stdout=log, stderr=subprocess.STDOUT, check=True, timeout=60)
        phases = parse_schedule((directory / "pluto.log").read_text())
        (directory / "schedule.json").write_text(json.dumps(phases, indent=2) + "\n")
        snapshot.write_text(json.dumps({name: digest(directory / name) for name in
                                       ("scalar.c", "tiled.c", "schedule.json")}, indent=2) + "\n")
    for name, sha in json.loads(snapshot.read_text()).items():
        if digest(directory / name) != sha:
            raise ValueError(f"{directory}: {name} differs from the Pluto run")
    if scalar.read_text() != SCALAR + entry:
        raise ValueError(f"{directory}: scalar template changed, rerun with --retile")
    width = tile_width(directory)
    code = RVV.replace("@WIDTH@", str(width)) + entry
    simple = directory / "simple.c"
    same_code = simple.exists() and simple.read_text() == code
    if not same_code:
        simple.write_text(code)
    (harness / "check.c").write_text(
        f"#define UPDATE update_{layer}\n#define A_COUNT {count_a}\n#define B_COUNT {count_b}\n"
        f'#define A_DECAY {"0.0f" if batchnorm else "5e-4f"}\n#include "../../../../update_check.h"\n')
    row = dict(layer=layer, op="update", layout=layout, variant="simple", source="simple.c", lmul=2,
               uv=1, vector_registers=7, vector_axis="p", tile_width=width, maximal_vlens="", fpga_status="NOT_RUN")
    manifest = directory / "measurements.csv"
    previous = []
    if same_code and manifest.exists():
        with manifest.open() as stream:
            previous = list(csv.DictReader(stream))
    records = [dict(record, **{key: value for key, value in row.items() if key != "fpga_status"})
               for record in previous] if previous else [row]
    with manifest.open("w") as stream:
        fields = list(dict.fromkeys(key for record in records for key in record))
        writer = csv.DictWriter(stream, fieldnames=fields, lineterminator="\n")
        writer.writeheader()
        writer.writerows(records)
    print(f"{family}/{layer}: {count_a} + {count_b} parameters, p/{width}, simple only")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pluto", type=Path, default=Path.home() / "pluto/polycc")
    parser.add_argument("--retile", action="store_true", help="reproduce the saved Pluto output before lowering")
    args = parser.parse_args()
    for family, layers in LAYERS.items():
        target = flow(family) / "minivggnet"
        shutil.copy2(Path(__file__).with_name("update_check.h"), target)
        for layer, sizes in layers.items():
            generate(args.pluto.resolve(), family, layer, sizes, args.retile)


if __name__ == "__main__":
    main()

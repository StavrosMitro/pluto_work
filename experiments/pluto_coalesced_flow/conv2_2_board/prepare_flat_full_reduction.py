#!/usr/bin/env python3
"""Generate the paired fwd/FLAT case with a complete reduction in each MAC tile."""

import argparse
import csv
import json
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[3]
FLOW = ROOT / "conv/pluto_coalesced_flow"
CELL = "fwd/FLAT"
# C, K, H, k channels per MAC tile, expected footprint in bytes.
GEOMETRY = {
    "conv2_2": (64, 64, 16, 16, 3297280),
    "conv2_1": (32, 64, 16, 16, 1943552),
    "conv1_2": (32, 32, 32, 16, 3450880),
}


def make_pluto_case(directory, layer, pluto):
    channels, outputs, height, k_tile, footprint = GEOMETRY[layer]
    pad = height + 2
    extent = height * pad
    template = FLOW / "investigation/trials" / (layer + "_kernel_coalescing") / "n_k_t__crs" / CELL
    prefix = (template / "scalar.c").read_text().split("#pragma scop", 1)[0].split("void fwd_FLAT", 1)[0]
    scalar = prefix + f"""void fwd_FLAT(void)
{{
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < {outputs}; ++k)
            for (int t = 0; t < {extent}; ++t)
                O[n][k][t] = bias[k];

    for (int kb = 0; kb < {outputs // k_tile}; ++kb) {{
#pragma scop
        for (int n = 0; n < 32; ++n)
            for (int k = {k_tile} * kb; k < {k_tile} * kb + {k_tile}; ++k)
                for (int t = 0; t < {extent}; ++t)
                    for (int q = 0; q < {9 * channels}; ++q)
                        O[n][k][t] += I[n][q / 9][t + {pad} * (q / 3 % 3) + q % 3]
                                    * W[k][q / 9][q / 3 % 3][q % 3];
#pragma endscop
    }}
}}
"""
    (directory / "scalar.c").write_text(scalar)
    original = FLOW / "minivggnet" / layer / CELL
    cmd = [str(pluto), *shlex.split((original / "pluto_command.txt").read_text())[1:]]
    (directory / "pluto_command.txt").write_text(shlex.join(cmd) + "\n")
    with (directory / "pluto.log").open("w") as log:
        subprocess.run(cmd, cwd=directory, stdout=log, stderr=subprocess.STDOUT, check=True, timeout=60)

    log = (directory / "pluto.log").read_text()
    pattern = r"After tiling:.*?T\(S1\): \(n/(\d+), k/(\d+), t/(\d+), q/(\d+), n, k, t, q\)"
    match = re.search(pattern, log, re.S)
    if not match:
        raise ValueError(f"{layer}: unexpected Pluto tile order")
    band = tuple(map(int, match.groups()))
    if band != (32, 1024, 512, 4088) or "n, k, q, t)" not in log:
        raise ValueError(f"{layer}: unexpected Pluto tile widths or point order {band}")
    n_width, _, t_width, _ = band
    span = min(extent, t_width)
    measured = 4 * (n_width * (channels * (span + 2 * pad + 2) + k_tile * span) + k_tile * 9 * channels)
    if measured != footprint:
        raise ValueError(f"{layer}: unexpected footprint {measured} bytes")
    schedule = {
        "After tiling": {"S1": ["n/32", "k/1024", "t/512", "q/4088", "n", "k", "t", "q"]},
        "MAC": {"outer_channel_block": k_tile, "batch": n_width, "spatial_width": t_width,
                "reduction_terms": 9 * channels, "reduction_passes": 1, "footprint_bytes": footprint},
    }
    (directory / "schedule.json").write_text(json.dumps(schedule, indent=2) + "\n")


def generate_rvv(directory, original, layer):
    channels, outputs, height, k_tile, footprint = GEOMETRY[layer]
    schedule = json.loads((directory / "schedule.json").read_text())
    band = schedule["After tiling"]["S1"]
    if band[4:] != ["n", "k", "t", "q"]:
        raise ValueError(f"{layer}: unsupported point order")
    n_width, k_width, t_width, q_width = (int(term.split("/")[1]) for term in band[:4])
    mac = schedule["MAC"]
    if (n_width, t_width, mac["outer_channel_block"], mac["reduction_terms"],
            mac["footprint_bytes"]) != (32, 512, k_tile, 9 * channels, footprint) or (
            k_width < outputs or q_width < 9 * channels or mac["reduction_passes"] != 1):
        raise ValueError(f"{layer}: incompatible tile geometry")

    sys.path.insert(0, str(ROOT / "conv/pluto_flow/minivggnet" / layer))
    from fwd.generate_unrolls import Emitter
    from generate_scheduled_unrolls import ScheduledEmitter, group_count, maximal_blocks, operand_groups, source_parts

    extent = height * (height + 2)
    axes = (("n", "0", n_width), ("k", f"{k_tile} * k_tile", k_tile))
    shape = axes, ("t", min(t_width, extent))
    baseline = (original / CELL / "simple.c").read_text()

    class FullReduction(ScheduledEmitter):
        def __init__(self, mode, lmul, factors):
            self.path, self.mode, self.layout = CELL, mode, "FLAT"
            self.cell, self.horizontal = None, False
            self.lmul, self.factors, self.strips = lmul, factors, factors[-1]
            self.axes, (self.vector, self.span) = shape
            prefix, _, _, _ = source_parts(CELL, baseline, lmul)
            self.lines = [
                f"/* {layer} fwd/FLAT, full reduction, {mode}, m{lmul}, block {factors}. */",
                self.configure_prefix(prefix),
            ]

        def output_group(self, level, points, length):
            strips = range(length)
            scratch = length * len(points) * self.lmul
            self.select_vl(level, "vl")
            self.transfer(level, points, strips, self.load)
            self.emit(level, f"for (int c = 0; c < {channels}; ++c) {{")
            self.emit(level + 1, "for (int r = 0; r < 3; ++r) {")
            self.emit(level + 2, "const int s_lo = 0, s_hi = 2;")
            if self.mode == "plain":
                Emitter.flat_macs(self, level + 2, points, strips, "vl", scratch)
            else:
                self.planar_macs(level + 2, points, strips, scratch)
            self.emit(level + 1, "}")
            self.emit(level, "}")
            self.transfer(level, points, strips, self.store)

        def generate(self):
            self.emit(1, f"for (int k_tile = 0; k_tile < {outputs // k_tile}; ++k_tile) {{")
            self.emit(2, f"for (int t_tile = 0; t_tile < {(extent + t_width - 1) // t_width}; ++t_tile) {{")
            self.emit(3, f"const size_t tile_span = min({t_width}, {extent} - {t_width} * t_tile);")
            self.block_loops(3)
            self.emit(2, "}")
            self.emit(1, "}")
            self.emit(0, "}")
            return "\n".join(self.lines) + "\n"

    cases = [("simple", "plain", 4, (1, 1, 1), ())]
    for mode in ("plain", "sc", "sp"):
        for (lmul, factors), vlens in maximal_blocks(CELL, mode, shape=shape):
            n, k, strips = factors
            cases.append((f"m{lmul}_un{n}_uk{k}_uv{strips}_{mode}", mode, lmul, factors, vlens))
    rows = []
    (directory / "rvv").mkdir(exist_ok=True)
    for variant, mode, lmul, factors, vlens in cases:
        source = "simple.c" if variant == "simple" else f"rvv/{variant}.c"
        (directory / source).write_text(FullReduction(mode, lmul, factors).generate())
        n, k, strips = factors
        rows.append(dict(layer=layer, op="fwd", layout="FLAT", variant=variant, source=source, lmul=lmul,
                         un=n, uk=k, uv=strips, schedule=mode, reduction="output_stationary",
                         vector_axis="t", vector_registers=group_count(mode, factors) * lmul,
                         input_groups=operand_groups(mode, factors)[0],
                         maximal_vlens=" ".join(map(str, vlens)), batch=32, fpga_status="NOT_RUN"))
    with (directory / "measurements.csv").open("w") as target:
        writer = csv.DictWriter(target, fieldnames=list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)
    print(f"{layer}: {footprint} bytes, 1 reduction pass, simple + {len(rows) - 1} maximal blocks")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--layer", required=True, choices=GEOMETRY)
    parser.add_argument("--out", required=True, type=Path)
    parser.add_argument("--pluto", type=Path, default=Path.home() / "pluto/polycc")
    args = parser.parse_args()
    original = FLOW / "minivggnet" / args.layer
    staged = args.out / args.layer
    directory = staged / CELL
    directory.mkdir(parents=True)
    for path in original.glob("*.h"):
        shutil.copy2(path, staged)
    shutil.copytree(original / "harness", staged / "harness")
    shutil.copytree(original / CELL / "harness", directory / "harness")
    make_pluto_case(directory, args.layer, args.pluto.resolve())
    generate_rvv(directory, original, args.layer)


if __name__ == "__main__":
    main()

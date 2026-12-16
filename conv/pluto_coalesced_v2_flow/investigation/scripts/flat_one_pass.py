#!/usr/bin/env python3
"""Change 5 of the v2 flow: fwd/FLAT with one reduction pass and Pluto's own k tile.

    python3 -B flat_one_pass.py [--layer conv2_1 ...] [--pluto ~/pluto/polycc]

Same case as experiments/pluto_coalesced_flow/conv2_2_board/prepare_flat_full_reduction.py (the board test of
2026-12-13: q = 9c + 3r + s, bias pass separate, RVV lowering of the full q reduction), with one difference: there
the k channels came in blocks of 16 from a kb loop OUTSIDE the scop (16 = v1's k/16 of the old input). Here the scop
holds all K channels, so the k tile is the one Pluto chooses with the same command (n/32, k/1024, t/512, q/4088:
k is not split). The cell keeps its harness (pad_I_FLAT, fwd_FLAT, compact_output); scalar.c is the new reference.

Writes conv/pluto_coalesced_v2_flow/minivggnet/<layer>/fwd/FLAT: scalar.c, pluto.log, tiled.c, tiled.pluto.cloog,
schedule.json, simple.c, rvv/, measurements.csv, ONE_PASS (marker read by generate_unrolls.py and verify.py), and a
row in investigation/schedule_changes.tsv. conv1_1 already has one pass in v1 and is not touched.
"""

import argparse
import csv
import json
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory

FLOW = Path(__file__).resolve().parents[2]
ROOT = FLOW.parents[1]
CELL = "fwd/FLAT"
LAYERS = {"conv2_2": (64, 64, 16), "conv2_1": (32, 64, 16), "conv1_2": (32, 32, 32)}
BAND = ["n/32", "k/1024", "t/512", "q/4088", "n", "k", "t", "q"]


def scalar_source(layer):
    C, K, H = LAYERS[layer]
    pad, extent = H + 2, H * (H + 2)
    template = ROOT / "conv/pluto_coalesced_flow/investigation/trials" / f"{layer}_kernel_coalescing/n_k_t__crs" / CELL
    prefix = (template / "scalar.c").read_text().split("#pragma scop", 1)[0].split("void fwd_FLAT", 1)[0]
    return prefix + f"""/* v2 change 5: one reduction pass over q = 9c + 3r + s; all {K} output channels in the scop, so the k tile is
 * Pluto's choice (the 2026-12-13 board test split k into blocks of 16 outside the scop). Bias pass separate. */
void fwd_FLAT(void)
{{
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < {K}; ++k)
            for (int t = 0; t < {extent}; ++t)
                O[n][k][t] = bias[k];

#pragma scop
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < {K}; ++k)
            for (int t = 0; t < {extent}; ++t)
                for (int q = 0; q < {9 * C}; ++q)
                    O[n][k][t] += I[n][q / 9][t + {pad} * (q / 3 % 3) + q % 3]
                                * W[k][q / 9][q / 3 % 3][q % 3];
#pragma endscop
}}
"""


def run_pluto(layer, directory):
    command = shlex.split((directory / "pluto_command.txt").read_text())
    with TemporaryDirectory(prefix=f"flat-one-pass-{layer}-") as work:
        root = Path(work)
        for header in (FLOW / "minivggnet" / layer).glob("*.h"):
            (root / header.name).symlink_to(header)
        target = root / "cell"
        target.mkdir()
        shutil.copyfile(directory / "scalar.c", target / "scalar.c")
        process = subprocess.run(command, cwd=target, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                                 timeout=600)
        (directory / "pluto.log").write_text(process.stdout)
        process.check_returncode()
        for name in ("tiled.c", "tiled.pluto.cloog"):
            shutil.copyfile(target / name, directory / name)
    log = (directory / "pluto.log").read_text()
    match = re.search(r"After tiling:.*?T\(S1\): \((.*?)\)\n", log, re.S)
    band = match[1].split(", ") if match else []
    if band != BAND or "n, k, q, t)" not in log:
        raise ValueError(f"{layer}: Pluto band {band}; the full-reduction lowering supports {BAND} with q before t")
    return band


def generate(layer, directory, band):
    C, K, H = LAYERS[layer]
    pad, extent = H + 2, H * (H + 2)
    n_width, k_width, t_width, q_width = (int(term.split("/")[1]) for term in band[:4])
    span = min(extent, t_width)
    footprint = 4 * (n_width * (C * (span + 2 * pad + 2) + K * span) + K * 9 * C)
    schedule = {
        "After tiling": {"S1": band},
        "MAC": {"outer_channel_block": K, "batch": n_width, "spatial_width": t_width, "reduction_terms": 9 * C,
                "reduction_passes": 1, "footprint_bytes": footprint, "k_tile": "Pluto k/1024 (k not split)"},
    }
    (directory / "schedule.json").write_text(json.dumps(schedule, indent=2) + "\n")

    sys.path.insert(0, str(ROOT / "conv/pluto_flow/minivggnet" / layer))
    from fwd.generate_unrolls import Emitter
    from generate_scheduled_unrolls import ScheduledEmitter, group_count, maximal_blocks, operand_groups, source_parts

    axes = (("n", "0", n_width), ("k", "0", K))
    shape = axes, ("t", span)
    baseline = (ROOT / "conv/pluto_flow/minivggnet" / layer / CELL / "simple.c").read_text()

    class FullReduction(ScheduledEmitter):
        """The emitter of the 2026-12-13 board test with the k block = all K channels (one block, no kb loop)."""

        def __init__(self, mode, lmul, factors):
            self.path, self.mode, self.layout = CELL, mode, "FLAT"
            self.cell, self.horizontal = None, False
            self.lmul, self.factors, self.strips = lmul, factors, factors[-1]
            self.axes, (self.vector, self.span) = shape
            prefix, _, _, _ = source_parts(CELL, baseline, lmul)
            self.lines = [
                f"/* {layer} fwd/FLAT, v2 one reduction pass, Pluto tiles {', '.join(band[:4])}, {mode}, m{lmul}, "
                f"block {factors}. */",
                self.configure_prefix(prefix),
            ]

        def output_group(self, level, points, length):
            strips = range(length)
            scratch = length * len(points) * self.lmul
            self.select_vl(level, "vl")
            self.transfer(level, points, strips, self.load)
            self.emit(level, f"for (int c = 0; c < {C}; ++c) {{")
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
            self.emit(1, f"for (int t_tile = 0; t_tile < {(extent + t_width - 1) // t_width}; ++t_tile) {{")
            self.emit(2, f"const size_t tile_span = min({t_width}, {extent} - {t_width} * t_tile);")
            self.block_loops(2)
            self.emit(1, "}")
            self.emit(0, "}")
            return "\n".join(self.lines) + "\n"

    cases = [("simple", "plain", 4, (1, 1, 1), ())]
    for mode in ("plain", "sc", "sp"):
        for (lmul, factors), vlens in maximal_blocks(CELL, mode, shape=shape):
            n, k, strips = factors
            cases.append((f"m{lmul}_un{n}_uk{k}_uv{strips}_{mode}", mode, lmul, factors, vlens))
    rvv = directory / "rvv"
    if rvv.exists():
        shutil.rmtree(rvv)
    rvv.mkdir()
    rows = []
    for variant, mode, lmul, factors, vlens in cases:
        source = "simple.c" if variant == "simple" else f"rvv/{variant}.c"
        text = FullReduction(mode, lmul, factors).generate()
        if variant != "simple":
            text = re.sub(r'^#include "\.\./', '#include "../../', text, flags=re.MULTILINE)
        (directory / source).write_text(text)
        n, k, strips = factors
        rows.append(dict(layer=layer, op="fwd", layout="FLAT", batch=32, variant=variant, lmul=lmul, source=source,
                         fpga_status="NOT_RUN", un=n, uk=k, uv=strips, schedule=mode, vector_axis="t",
                         vector_registers=group_count(mode, factors) * lmul, maximal_vlens=" ".join(map(str, vlens)),
                         reduction="output_stationary", input_groups=operand_groups(mode, factors)[0],
                         gradient_groups=0))
    with (directory / "measurements.csv").open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=list(rows[0]), lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)
    (directory / "ONE_PASS").write_text(f"v2 change 5: flat_one_pass.py, Pluto {', '.join(band)}; "
                                        f"MAC tile {footprint} B; {len(rows) - 1} register blocks\n")
    sys.path.pop(0)
    for name in [m for m in sys.modules if m in ("fwd", "fwd.generate_unrolls", "generate_scheduled_unrolls")]:
        del sys.modules[name]
    return footprint, len(rows) - 1


def record(layer, band, footprint):
    changes = FLOW / "investigation/schedule_changes.tsv"
    rows = list(csv.reader(changes.open(), delimiter="\t"))
    rows = [rows[0]] + [row for row in rows[1:] if row[:2] != [layer, CELL]]
    rows.append([layer, CELL, f"change 5: one reduction pass q = 9c+3r+s, all K in the scop; Pluto {', '.join(band)}; "
                              f"bias pass separate; MAC tile {footprint} B (flat_one_pass.py)"])
    with changes.open("w", newline="") as stream:
        csv.writer(stream, delimiter="\t", lineterminator="\n").writerows(rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--layer", action="append", choices=LAYERS)
    args = parser.parse_args()
    for layer in args.layer or LAYERS:
        directory = FLOW / "minivggnet" / layer / CELL
        (directory / "scalar.c").write_text(scalar_source(layer))
        band = run_pluto(layer, directory)
        footprint, count = generate(layer, directory, band)
        record(layer, band, footprint)
        print(f"{layer} {CELL}: Pluto {', '.join(band[:4])}, one pass, MAC tile {footprint} B, "
              f"simple + {count} register blocks", flush=True)


if __name__ == "__main__":
    main()

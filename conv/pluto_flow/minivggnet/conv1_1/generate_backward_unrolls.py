#!/usr/bin/env python3
"""Generate maximal VLEN-agnostic register blocks for conv1_1 backward."""

import argparse
import csv
from dataclasses import dataclass
from itertools import product
from math import prod
from pathlib import Path
import re
from textwrap import dedent

from fwd.generate_unrolls import Emitter, LMULS, VLENS, clobbers


ROOT = Path(__file__).resolve().parent
K32 = ("k", "0", 32)
CHANNEL = ("c", "0", 3)
TAP_R = ("r", "0", 3)
TAP_S = ("s", "0", 3)


@dataclass(frozen=True)
class Cell:
    directory: str
    axes: tuple
    vector: str
    span: int
    tile: str
    point: str
    reduction: str
    mode: str

    @property
    def horizontal(self):
        return self.mode == "dw_reduce"

    @property
    def operation(self):
        return "dWeights"

    @property
    def layout(self):
        return self.directory.replace("dWeights_reduction_", "/").split("/")[-1].upper()


CELLS = (
    Cell("dWeights_pluto_order/NCHW", (K32, CHANNEL, TAP_R), "s", 3,
         "for (int t6 = 0;", "for (int k = 0;", "for (int n = n_lo;", "dw_output"),
    Cell("dWeights_pluto_order/NHWC", (TAP_R, TAP_S, CHANNEL), "k", 32,
         "for (int t6 = 0;", "for (int r = 0;", "for (int n = n_lo;", "dw_output"),
    Cell("dWeights_reduction_NCHW", (K32, CHANNEL, TAP_R, TAP_S), "w", 24,
         "for (int t5 = 0;", "for (int k = 0;", "for (int n = n_lo;", "dw_reduce"),
    Cell("dWeights_reduction_flat", (K32, CHANNEL, TAP_R, TAP_S), "t", 80,
         "for (int t6 = 0;", "for (int k = 0;", "for (int n = n_lo;", "dw_reduce"),
)


def register_count(cell, factors, lmul):
    return (prod(factors) + (2 if cell.horizontal else 1)) * lmul


def maximal_blocks(cell):
    sizes = tuple(axis[2] for axis in cell.axes)
    blocks = {}
    for vlen in VLENS:
        for lmul in LMULS:
            vlmax = vlen * lmul // 32
            if lmul > 1 and cell.span <= vlmax // 2:
                continue
            strips = (cell.span + vlmax - 1) // vlmax
            extents = sizes if cell.horizontal else sizes + (strips,)
            limit = 32 // lmul - (2 if cell.horizontal else 1)
            feasible = {
                block for block in product(*(range(1, min(n, limit) + 1) for n in extents))
                if prod(block) <= limit
            }
            for block in sorted(feasible):
                if all(block[:i] + (f + 1,) + block[i + 1:] not in feasible for i, f in enumerate(block)):
                    blocks.setdefault((lmul, block), []).append(vlen)
    return sorted(blocks.items())


def line_start(source, marker, start=0):
    return source.rfind("\n", 0, source.index(marker, start)) + 1


def extract(cell, source):
    tile = line_start(source, cell.tile)
    point = line_start(source, cell.point, tile)
    reduction = line_start(source, cell.reduction, point)
    if cell.mode == "dw_reduce":
        end = line_start(source, "while (avl > 0)", reduction)
    else:
        end = line_start(source, 'asm volatile(', reduction)
    before = source[:tile].rstrip()
    tiles = source[tile:point].rstrip()
    point_level = (len(source[point:]) - len(source[point:].lstrip(" "))) // 4
    return before, tiles, point_level, dedent(source[reduction:end]).rstrip().splitlines()


def tap_interval(lines, name):
    tap = next(i for i, line in enumerate(lines) if line.lstrip().startswith(f"for (int {name} ="))
    lower = lines[tap].split(" = ", 1)[1].split(";", 1)[0]
    upper = lines[tap + 1].split(" <= ", 1)[1].split(";", 1)[0]
    return tap, lower, upper


class BackwardEmitter(Emitter):
    def __init__(self, cell, lmul, factors, source):
        self.cell = cell
        self.layout = cell.layout
        self.lmul = lmul
        self.axes = cell.axes
        self.vector, self.span = cell.vector, cell.span
        self.factors = factors
        self.strips = 1 if cell.horizontal else factors[-1]
        before, tiles, self.point_level, self.reduction = extract(cell, source)
        before = before.replace("e32, m4,", f"e32, m{lmul},").replace(clobbers(0, 4), clobbers(0, lmul))
        self.lines = [
            "/* Generated from simple.c by generate_backward_unrolls.py.",
            f" * LMUL={lmul}, factors={factors}, peak vector registers={register_count(cell, factors, lmul)}.",
            " */",
            before,
            "",
        ]
        if self.strips > 1:
            self.emit(1, "size_t vlmax;")
            self.emit(1, f'asm volatile("vsetvli %0, zero, {self.vtype}" : "=r"(vlmax));')
            self.lines.append("")
        self.lines.append(tiles)

    def output(self, point, strip):
        indices = self.coordinates(point)
        if not self.cell.horizontal:
            indices += (self.strip_origin(strip),)
        return "dW" + "".join(f"[{i}]" for i in indices)

    def macs(self, level, points, strips, lane_count, scratch):
        for line in self.reduction:
            self.emit(level, line)
        for strip in strips:
            origin = self.strip_origin(strip)
            if self.layout == "NHWC":
                self.load(level + 3, scratch, f"dO[n][h][w][{origin}]")
                for slot, point in enumerate(points):
                    r, s, c = self.coordinates(point)
                    self.fma(level + 3, self.accumulator(slot, strip, points),
                             f"I[n][h + {r}][w + {s}][{c}]", scratch)
            else:
                operands = {}
                for slot, point in enumerate(points):
                    k, c, r = self.coordinates(point)
                    operands.setdefault(f"I[n][{c}][h + {r}][w + {origin}]", []).append((slot, k))
                for address, slots in operands.items():
                    self.load(level + 3, scratch, address)
                    for slot, k in slots:
                        self.fma(level + 3, self.accumulator(slot, strip, points), f"dO[n][{k}][h][w]", scratch)
        self.emit(level + 2, "}")

    def vv_macs(self, level, points, operand, scratch):
        groups = {}
        for slot, point in enumerate(points):
            k, c, r, s = self.coordinates(point)
            if self.layout == "FLAT":
                left = f"dO[n][{k}][t]"
                right = f"I[n][{c}][t + 34 * ({r}) + {s}]"
            else:
                left = f"dO[n][{k}][h][w]"
                right = f"I[n][{c}][h + {r}][w + {s}]"
            groups.setdefault(left, []).append((slot, right))
        for left, slots in groups.items():
            self.load(level, operand, left)
            for slot, right in slots:
                self.load(level, scratch, right)
                acc = slot * self.lmul
                self.emit(level, f'asm volatile("vfmacc.vv v{acc}, v{operand}, v{scratch}"'
                                 f' ::: {clobbers(acc, self.lmul)});')

    def strip_loop(self, level, shape):
        if not self.cell.horizontal:
            super().strip_loop(level, shape)
            return
        points = list(product(*(range(n) for n in shape)))
        operand = len(points) * self.lmul
        scratch = operand + self.lmul
        self.set_vl(level, "reduce_vl")
        for slot in range(len(points)):
            acc = slot * self.lmul
            self.emit(level, f'asm volatile("vmv.v.i v{acc}, 0" ::: {clobbers(acc, self.lmul)});')

        for line in self.reduction:
            self.emit(level, line)
        # The FLAT reduction has a batch loop alone. The other paths have
        # two point loops before the while strip-mining loop.
        depth = 1 if self.cell.directory == "dWeights_reduction_flat" else 2
        self.emit(level + depth, "while (avl > 0) {")
        self.emit(level + depth + 1, "size_t vl;")
        self.emit(level + depth + 1,
                  f'asm volatile("vsetvli %0, %1, e32, m{self.lmul}, tu, ma" : "=r"(vl) : "r"(avl));')
        self.vv_macs(level + depth + 1, points, operand, scratch)
        self.emit(level + depth + 1, f"{self.vector} += (int)vl;")
        self.emit(level + depth + 1, "avl -= vl;")
        self.emit(level + depth, "}")
        self.emit(level + depth - 1, "}")

        self.set_vl(level, "reduce_vl")
        self.emit(level, f'asm volatile("vmv.s.x v{operand}, zero" ::: "v{operand}");')
        for slot, point in enumerate(points):
            acc = slot * self.lmul
            self.emit(level, "{")
            self.emit(level + 1, "float partial;")
            self.emit(level + 1, f'asm volatile("vfredusum.vs v{scratch}, v{acc}, v{operand}\\n\\t"')
            self.emit(level + 1, f'             "vfmv.f.s %0, v{scratch}"'
                                 f' : "=f"(partial) :: "v{scratch}");')
            self.emit(level + 1, f"{self.output(point, 0)} += partial;")
            self.emit(level, "}")

    def generate(self):
        self.block_loops(self.point_level)
        self.emit(self.point_level - 1, "}")
        self.emit(0, "}")
        # Reduction sources use headers one directory above simple.c.
        output = "\n".join(self.lines) + "\n"
        return re.sub(r'^#include "\.\./', '#include "../../', output, flags=re.MULTILINE)


def update_table(path, cell, variants):
    columns = ["layer", "op", "layout", "batch", "variant", "lmul", "source", "fpga_status", "arch", "cycles"]
    if path.exists():
        with path.open(newline="") as stream:
            reader = csv.DictReader(stream)
            rows = list(reader)
            columns = list(reader.fieldnames)
    else:
        rows = [dict(layer="conv1_1", op=cell.operation, layout=cell.layout, batch=32, variant="simple",
                     lmul=4, source="simple.c", fpga_status="NOT_RUN")]
    metadata = ("un", "uk", "uc", "uh", "uw", "ur", "us", "uv", "vector_axis",
                "vector_registers", "maximal_vlens", "reduction")
    columns.extend(key for key in metadata if key not in columns)
    existing = {row["source"] for row in rows}
    for row in rows:
        variant = variants.get(row["source"])
        if variant:
            row.update({name: variant.get(name, "") for name in metadata})
    rows.extend(row for source, row in variants.items() if source not in existing)
    with path.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=columns, lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def generate_cell(cell):
    directory = ROOT / cell.directory
    source = (directory / "simple.c").read_text()
    output = directory / "rvv"
    output.mkdir(exist_ok=True)
    factor_names = tuple("u" + name for name, _, _ in cell.axes)
    if not cell.horizontal:
        factor_names += ("uv",)
    variants = {}
    for (lmul, factors), vlens in maximal_blocks(cell):
        named = dict(zip(factor_names, factors))
        name = f"m{lmul}_" + "_".join(f"{key}{value}" for key, value in named.items())
        path = output / f"{name}.c"
        path.write_text(BackwardEmitter(cell, lmul, factors, source).generate())
        relative = path.relative_to(directory).as_posix()
        variants[relative] = dict(
            layer="conv1_1", op=cell.operation, layout=cell.layout, batch=32, variant=name,
            lmul=lmul, source=relative, fpga_status="NOT_RUN", **named,
            vector_axis=cell.vector, vector_registers=register_count(cell, factors, lmul),
            maximal_vlens=" ".join(map(str, vlens)),
            reduction="unordered" if cell.horizontal else "output_stationary",
        )
    update_table(directory / "measurements.csv", cell, variants)
    print(f"{cell.directory}: generated {len(variants)} maximal register blocks")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cell", action="append", choices=[cell.directory for cell in CELLS],
                        help="generate one cell (repeatable)")
    args = parser.parse_args()
    for cell in CELLS:
        if not args.cell or cell.directory in args.cell:
            generate_cell(cell)


if __name__ == "__main__":
    main()

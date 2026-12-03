#!/usr/bin/env python3
"""Generate maximal pool register blocks while preserving Pluto's tile bounds."""

import argparse
import csv
from dataclasses import dataclass
from itertools import product
from math import prod
from pathlib import Path


ROOT = Path(__file__).resolve().parent
VLENS = (512, 1024, 2048, 4096)
LMULS = (1, 2, 4, 8)


@dataclass(frozen=True)
class Cell:
    layer: str
    direction: str
    layout: str

    @property
    def backward(self):
        return self.direction == "bwd"

    @property
    def planar(self):
        return self.layout == "NCHW"

    @property
    def channel_tile(self):
        return self.planar and self.layer == "pool2"

    @property
    def channels(self):
        return 32 if self.layer == "pool1" else 64

    @property
    def width(self):
        return 16 if self.layer == "pool1" else 8

    @property
    def axes(self):
        if self.planar:
            c_base = "32 * c_tile" if self.channel_tile else "0"
            return (("n", "0", 32), ("c", c_base, 32), ("out_y", "0", self.width))
        return (("n", "0", 32), ("out_y", "0", self.width), ("out_x", "0", self.width))

    @property
    def vector(self):
        return ("out_x", self.width) if self.planar else ("c", self.channels)

    @property
    def path(self):
        return f"{self.layer}/{self.direction}/{self.layout}"

    @property
    def reserved_groups(self):
        # Exclude v0's aligned group. Reserve a scratch group and, for bwd,
        # one group that holds zero throughout the kernel.
        return 3 if self.backward else 2


def maximal_blocks(cell):
    blocks = {}
    span = cell.vector[1]
    for vlen in VLENS:
        for lmul in LMULS:
            vlmax = vlen * lmul // 32
            if lmul > 1 and span <= vlmax // 2:
                continue
            scratch = cell.reserved_groups
            limit = (32 // lmul - scratch) // 2
            if limit < 1:
                continue
            extents = tuple(axis[2] for axis in cell.axes) + (max(1, span // vlmax),)
            feasible = {b for b in product(*(range(1, min(n, limit) + 1) for n in extents))
                        if prod(b) <= limit}
            for block in sorted(feasible):
                if all(block[:i] + (size + 1,) + block[i + 1:] not in feasible
                       for i, size in enumerate(block)):
                    blocks.setdefault((lmul, block), []).append(vlen)
    return sorted(blocks.items())


def add(base, offset):
    return f"{base} + {offset}" if offset else base


class Emitter:
    def __init__(self, cell, lmul, factors, simple):
        self.cell = cell
        self.lmul = lmul
        self.factors = factors
        self.regs = (2 * prod(factors) + cell.reserved_groups) * lmul
        self.lines = [
            "/* Generated from the simple.c lowering and Pluto tile bounds.",
            f" * LMUL={lmul}, factors={factors}, reserved physical registers={self.regs}.",
            " */",
            simple[:simple.index("{")].rstrip(),
            "{",
        ]

    def emit(self, level, line):
        self.lines.append("    " * level + line if line else "")

    def group(self, start):
        return [f"v{r}" for r in range(start, start + self.lmul)]

    def asm(self, level, op, clobbers=(), address=None, stride=0):
        inputs = f' :: "r"({address})' if address is not None else " ::"
        if stride:
            inputs += f', "r"((ptrdiff_t){stride} * sizeof(float))'
        registers = list(clobbers)
        if address is not None:
            registers.append("memory")
        clobber = ", ".join(f'"{r}"' for r in registers)
        self.emit(level, f'asm volatile("{op}"{inputs} : {clobber});')

    def load(self, level, reg, address, stride=0):
        op = f"vlse32.v v{reg}, (%0), %1" if stride else f"vle32.v v{reg}, (%0)"
        self.asm(level, op, self.group(reg), address, stride)

    def store(self, level, reg, address, stride=0):
        op = f"vsse32.v v{reg}, (%0), %1" if stride else f"vse32.v v{reg}, (%0)"
        self.asm(level, op, (), address, stride)

    def offsets(self, coords):
        n, c, y, x = (f"({coords[key]})" for key in ("n", "c", "out_y", "out_x"))
        ch, width = self.cell.channels, self.cell.width
        in_size, out_size = 4 * ch * width**2, ch * width**2
        out_base = f"{n} * {out_size}"
        in_base = f"{n} * {in_size}"
        if self.cell.planar:
            out = f"{out_base} + {c} * {width**2} + {y} * {width} + {x}"
        else:
            out = f"{out_base} + ({y} * {width} + {x}) * {ch} + {c}"
        if self.cell.layout == "NHWC":
            inp = f"{in_base} + ({y} * {4 * width} + 2 * {x}) * {ch} + {c}"
            delta = (0, ch, 2 * width * ch, (2 * width + 1) * ch)
            stride = 0
        else:
            inp = f"{in_base} + {c} * {4 * width**2} + {y} * {4 * width} + 2 * {x}"
            delta = (0, 1, 2 * width, 2 * width + 1)
            stride = 2 if self.cell.planar else 4 * width**2
        return out, inp, delta, stride

    def emit_group(self, level, shape, strips):
        vector = self.cell.vector[0]
        names = [axis[0] for axis in self.cell.axes]
        upper = self.cell.vector[1]
        self.emit(level, f"const size_t {vector} = {upper} - avl;")
        points = []
        temp = self.lmul if not self.cell.backward else 2 * self.lmul
        for s in range(strips):
            for point in product(*(range(n) for n in shape)):
                coords = {axis: add(axis, i) for axis, i in zip(names, point)}
                coords[vector] = add(vector, f"{s} * vl" if s else 0)
                offset, inp, deltas, stride = self.offsets(coords)
                slot = len(points)
                value = (self.cell.reserved_groups + 2 * slot) * self.lmul
                index = value + self.lmul
                addr = f"window_{slot}"
                out = f"output_{slot}"
                kind = "" if self.cell.backward else "const "
                src = "d_input" if self.cell.backward else "input"
                self.emit(level, f"const size_t {out} = {offset};")
                self.emit(level, f"{kind}float *{addr} = {src} + {inp};")
                points.append((addr, out, deltas, stride, value, index))
                if self.cell.backward:
                    self.load(level, value, f"d_output + {out}")
                    self.load(level, index, f"indices + {out}")
                else:
                    self.load(level, value, addr, stride)
                    self.asm(level, f"vmv.v.i v{index}, 0", self.group(index))
        if self.cell.backward:
            zero = self.lmul
            for tap in range(4):
                for addr, _, deltas, stride, value, index in points:
                    self.asm(level, f"vmseq.vi v0, v{index}, {tap}", ["v0"])
                    self.asm(level, f"vmerge.vvm v{temp}, v{zero}, v{value}, v0", self.group(temp))
                    self.store(level, temp, add(addr, deltas[tap]), stride)
        else:
            for tap in (1, 2, 3):
                for addr, _, deltas, stride, value, index in points:
                    self.load(level, temp, add(addr, deltas[tap]), stride)
                    self.asm(level, f"vmflt.vv v0, v{value}, v{temp}", ["v0"])
                    self.asm(level, f"vmerge.vim v{index}, v{index}, {tap}, v0", self.group(index))
                    self.asm(level, f"vmerge.vvm v{value}, v{value}, v{temp}, v0", self.group(value))
            for _, out, _, _, value, index in points:
                self.store(level, value, f"output + {out}")
                self.store(level, index, f"indices + {out}")
        step = f"{strips} * vl" if strips > 1 else "vl"
        self.emit(level, f"avl -= {step};")

    def strip_loop(self, level, shape):
        strips = self.factors[-1]
        self.emit(level, f"size_t avl = {self.cell.vector[1]};")
        self.emit(level, "while (avl > 0) {")
        if strips > 1:
            self.emit(level + 1, f"if (avl >= {strips} * vl) {{")
            self.emit_group(level + 2, shape, strips)
            self.emit(level + 2, "continue;")
            self.emit(level + 1, "}")
        self.emit_group(level + 1, shape, 1)
        self.emit(level, "}")

    def block_loops(self, level, shape=()):
        axis = len(shape)
        if axis == len(self.cell.axes):
            self.strip_loop(level, shape)
            return
        name, base, size = self.cell.axes[axis]
        step = self.factors[axis]
        tail = size % step
        end = str(size - tail) if base == "0" else add(base, size - tail)
        self.emit(level, f"for (int {name} = {base}; {name} < {end}; {name} += {step}) {{")
        self.block_loops(level + 1, shape + (step,))
        self.emit(level, "}")
        if tail:
            self.emit(level, "{")
            self.emit(level + 1, f"const int {name} = {end};")
            self.block_loops(level + 1, shape + (tail,))
            self.emit(level, "}")

    def source(self):
        span = self.cell.vector[1]
        self.emit(1, "size_t vl;")
        # A power-of-two extent gives a uniform VL for all strips.
        self.emit(1, f'asm volatile("vsetvli %0, %1, e32, m{self.lmul}, ta, ma"')
        self.emit(1, f'             : "=r"(vl) : "r"((size_t){span}) : "memory");')
        if self.cell.backward:
            self.asm(1, f"vmv.v.i v{self.lmul}, 0", self.group(self.lmul))
        level = 1
        if self.cell.channel_tile:
            self.emit(level, "for (int c_tile = 0; c_tile < 2; ++c_tile) {")
            level += 1
        self.block_loops(level)
        if self.cell.channel_tile:
            self.emit(1, "}")
        self.emit(0, "}")
        return "\n".join(self.lines) + "\n"


def generate(cell):
    directory = ROOT / cell.path
    table = directory / "measurements.csv"
    simple = (directory / "simple.c").read_text()
    keys = [axis[0] for axis in cell.axes] + ["uv"]
    common = dict(layer=cell.layer, op=cell.direction, layout=cell.layout, batch=32,
                  vector_axis=cell.vector[0])
    rows = [dict(common, variant="simple", lmul=1, source="simple.c", fpga_status="NOT_RUN")]
    for (lmul, block), vlens in maximal_blocks(cell):
        factors = dict(zip(keys, block))
        name = f"m{lmul}_" + "_".join(f"{key}{value}" for key, value in factors.items())
        relative = f"rvv/{name}.c"
        emitter = Emitter(cell, lmul, block, simple)
        (directory / relative).write_text(emitter.source())
        rows.append(dict(common, variant=name, lmul=lmul, source=relative, fpga_status="NOT_RUN",
                         **factors, vector_registers=emitter.regs, maximal_vlens=" ".join(map(str, vlens))))
    if table.exists():
        with table.open(newline="") as stream:
            previous = {row["source"]: row for row in csv.DictReader(stream)}
        for row in rows:
            old = previous.get(row["source"], {})
            row.update({name: old[name] for name in ("fpga_status", "arch", "cycles") if old.get(name)})
    with table.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=[
            "layer", "op", "layout", "batch", "variant", "lmul", "source", "fpga_status",
            "arch", "cycles", "n", "c", "out_y", "out_x", "uv", "vector_axis",
            "vector_registers", "maximal_vlens",
        ], lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)
    print(f"{cell.path}: {len(rows) - 1} variants")


def main():
    choices = {}
    for layer in ("pool1", "pool2"):
        for op, mixed in (("fwd", "NCHW_to_NHWC"), ("bwd", "NHWC_to_NCHW")):
            for layout in ("NCHW", "NHWC", mixed):
                cell = Cell(layer, op, layout)
                choices[cell.path] = cell
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cell", action="append", choices=choices, help="generate one cell (repeatable)")
    args = parser.parse_args()
    for path in dict.fromkeys(args.cell or choices):
        generate(choices[path])


if __name__ == "__main__":
    main()

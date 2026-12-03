#!/usr/bin/env python3
"""Generate VLEN-agnostic register blocks for the FLAT and NHWC forward cells."""

import argparse
import csv
from itertools import product
from math import prod
from pathlib import Path
from textwrap import dedent


ROOT = Path(__file__).resolve().parent
VLENS = (512, 1024, 2048, 4096)
LMULS = (1, 2, 4, 8)
AXES = {
    "FLAT": (("n", "0", 32), ("k", "16 * k_tile", 16)),
    "NHWC": (("n", "0", 32), ("h", "8 * h_tile", 8), ("w", "8 * w_tile", 8)),
}
VECTOR = {"FLAT": ("t", 512), "NHWC": ("k", 32)}
MAC_TILE = {
    "FLAT": "    for (int k_tile = 0; k_tile < 2; ++k_tile)",
    "NHWC": "    for (int h_tile = 0; h_tile < 4; ++h_tile)",
}


def register_count(factors, lmul):
    return (prod(factors) + 1) * lmul


def maximal_blocks(layout):
    _, span = VECTOR[layout]
    extents = tuple(axis[2] for axis in AXES[layout])
    blocks = {}
    for vlen in VLENS:
        for lmul in LMULS:
            vlmax = vlen * lmul // 32
            if lmul > 1 and span <= vlmax // 2:
                continue
            strips = (span + vlmax - 1) // vlmax
            feasible = {
                factors for factors in product(*(range(1, n + 1) for n in extents + (strips,)))
                if register_count(factors, lmul) <= 32
            }
            for factors in sorted(feasible):
                increments = (
                    factors[:i] + (factor + 1,) + factors[i + 1:]
                    for i, factor in enumerate(factors)
                )
                if all(t not in feasible for t in increments):
                    blocks.setdefault((lmul, factors), []).append(vlen)
    return sorted(blocks.items())


def schedule(source, layout, lmul):
    tile_start = source.index(MAC_TILE[layout])
    point_start = source.index("for (int n = 0;", tile_start)
    reduction_start = source.index("for (int " + ("c = c_lo;" if layout == "FLAT" else "t12 = t12_lo;"), point_start)
    reduction_start = source.rfind("\n", 0, reduction_start) + 1
    reduction_end = source.rfind("\n", 0, source.index("asm volatile(", reduction_start)) + 1
    bias = source[:tile_start].rstrip().replace("e32, m4,", f"e32, m{lmul},")
    bias = bias.replace(clobbers(0, 4), clobbers(0, lmul))
    tiles = source[tile_start:point_start].rstrip()
    reduction = dedent(source[reduction_start:reduction_end]).rstrip().splitlines()
    if layout == "NHWC":
        reduction.pop()  # The scalar input is specific to each output point.
    else:
        # Keep c and the skewed r loop. Expose the corresponding physical s interval.
        tap_loop = next(i for i, line in enumerate(reduction) if line.lstrip().startswith("for (int t12"))
        lower = reduction[tap_loop].split("t12 = ", 1)[1].split(";", 1)[0]
        upper = reduction[tap_loop + 1].split("t12 <= ", 1)[1].split(";", 1)[0]
        reduction = reduction[:tap_loop - 1] + [
            reduction[tap_loop - 1] + " {",
            "        const int r = t11 - 2 * c;",
            f"        const int s_lo = {lower} - 2 * c - 2 * t11;",
            f"        const int s_hi = {upper} - 2 * c - 2 * t11;",
        ]
    return bias, tiles, reduction


def clobbers(base, lmul):
    return ", ".join(f'"v{reg}"' for reg in range(base, base + lmul))


def index(base, offset):
    return f"{base} + {offset}" if offset else base


class Emitter:
    def __init__(self, layout, lmul, factors, source):
        self.layout = layout
        self.lmul = lmul
        self.axes = AXES[layout]
        self.vector, self.span = VECTOR[layout]
        self.factors = factors
        self.strips = factors[-1]
        bias, tiles, self.reduction = schedule(source, layout, lmul)
        self.lines = [
            "/* Generated from simple.c by ../generate_unrolls.py.",
            f" * LMUL={lmul}, factors={factors}, peak vector registers={register_count(factors, lmul)}.",
            " * The last factor counts output strips with independent vector accumulators.",
            " */",
            bias,
            "",
        ]
        if self.strips > 1:
            self.emit(1, "size_t vlmax;")
            self.emit(1, f'asm volatile("vsetvli %0, zero, {self.vtype}" : "=r"(vlmax));')
            self.lines.append("")
        self.lines.append(tiles)

    @property
    def vtype(self):
        return f"e32, m{self.lmul}, ta, ma"

    def emit(self, level, line):
        self.lines.append("    " * level + line)

    def set_vl(self, level, avl, result=None):
        if result is None:
            self.emit(level, f'asm volatile("vsetvli zero, %0, {self.vtype}" :: "r"({avl}));')
        else:
            self.emit(level, f'asm volatile("vsetvli %0, %1, {self.vtype}" : "=r"({result}) : "r"({avl}));')

    def load(self, level, reg, address):
        self.emit(level, f'asm volatile("vle32.v v{reg}, (%0)"')
        self.emit(level, f'             :: "r"(&{address}) : {clobbers(reg, self.lmul)}, "memory");')

    def store(self, level, reg, address):
        self.emit(level, f'asm volatile("vse32.v v{reg}, (%0)" :: "r"(&{address}) : "memory");')

    def fma(self, level, reg, operand, scratch):
        self.emit(level, f'asm volatile("vfmacc.vf v{reg}, %0, v{scratch}"')
        self.emit(level, f'             :: "f"({operand}) : {clobbers(reg, self.lmul)});')

    def coordinates(self, point):
        return tuple(index(axis[0], offset) for axis, offset in zip(self.axes, point))

    def strip_origin(self, strip):
        return f"{self.vector} + {strip} * vl" if strip else self.vector

    def output(self, point, strip):
        indices = (*self.coordinates(point), self.strip_origin(strip))
        return "O" + "".join(f"[{i}]" for i in indices)

    def accumulator(self, point_index, strip, points):
        return (strip * len(points) + point_index) * self.lmul

    def transfer(self, level, points, strips, transfer):
        for strip in strips:
            for slot, point in enumerate(points):
                transfer(level, self.accumulator(slot, strip, points), self.output(point, strip))

    def flat_macs(self, level, points, strips, lane_count, scratch):
        lanes_by_batch = {}
        for slot, point in enumerate(points):
            batch, channel = self.coordinates(point)
            lanes_by_batch.setdefault(batch, []).append((slot, channel))
        for strip in strips:
            origin = self.strip_origin(strip)
            for batch, accumulators in lanes_by_batch.items():
                row = f"I[{batch}][c]"
                self.emit(level, "for (int s = s_lo; s <= s_hi; s += 2) {")
                self.load(level + 1, scratch, f"{row}[{origin} + 34 * r + s]")
                for slot, channel in accumulators:
                    self.fma(level + 1, self.accumulator(slot, strip, points), f"W[{channel}][c][r][s]", scratch)
                self.emit(level + 1, "if (s < s_hi) {")
                self.emit(level + 2, f'asm volatile("vfslide1down.vf v{scratch}, v{scratch}, %0"')
                self.emit(level + 2, f'             :: "f"({row}[{origin} + 34 * r + s + {lane_count}])'
                                      f' : {clobbers(scratch, self.lmul)});')
                for slot, channel in accumulators:
                    self.fma(level + 2, self.accumulator(slot, strip, points), f"W[{channel}][c][r][s + 1]", scratch)
                self.emit(level + 1, "}")
                self.emit(level, "}")

    def macs(self, level, points, strips, lane_count, scratch):
        for line in self.reduction:
            self.emit(level, line)
        if self.layout == "FLAT":
            self.flat_macs(level + 2, points, strips, lane_count, scratch)
            self.emit(level + 1, "}")
        else:
            for strip in strips:
                self.load(level + 3, scratch, f"W[r][s][c][{self.strip_origin(strip)}]")
                for slot, point in enumerate(points):
                    n, h, w = self.coordinates(point)
                    self.fma(level + 3, self.accumulator(slot, strip, points), f"I[{n}][{h} + r][{w} + s][c]", scratch)
            self.emit(level + 2, "}")

    def single_strip(self, level, points):
        self.emit(level, "size_t vl;")
        self.set_vl(level, "avl", "vl")
        self.transfer(level, points, (0,), self.load)
        self.macs(level, points, (0,), "vl", len(points) * self.lmul)
        self.transfer(level, points, (0,), self.store)
        self.emit(level, "avl -= vl;")

    def grouped_strips(self, level, points):
        # Keep the entire group live. The mixed-width path runs the last strip
        # and the full strips in separate VL phases, outside the MAC loops.
        full = range(self.strips - 1)
        last = (self.strips - 1,)
        scratch = self.strips * len(points) * self.lmul
        self.emit(level, "size_t vl;")
        self.set_vl(level, "vlmax", "vl")
        self.emit(level, f"const size_t tail_vl = min(vl, avl - {self.strips - 1} * vl);")
        self.transfer(level, points, full, self.load)
        self.emit(level, "if (tail_vl != vl) {")
        self.set_vl(level + 1, "tail_vl")
        self.emit(level, "}")
        self.transfer(level, points, last, self.load)

        self.emit(level, "if (tail_vl == vl) {")
        self.macs(level + 1, points, range(self.strips), "vl", scratch)
        self.emit(level, "} else {")
        self.macs(level + 1, points, last, "tail_vl", scratch)
        self.set_vl(level + 1, "vl")
        self.macs(level + 1, points, full, "vl", scratch)
        self.emit(level, "}")

        self.transfer(level, points, full, self.store)
        self.emit(level, "if (tail_vl != vl) {")
        self.set_vl(level + 1, "tail_vl")
        self.emit(level, "}")
        self.transfer(level, points, last, self.store)
        self.emit(level, f"avl -= {self.strips - 1} * vl + tail_vl;")

    @property
    def output_span(self):
        return "tile_span" if self.layout == "FLAT" else str(self.span)

    @property
    def strip_base(self):
        return "512 * (size_t)t_tile + " if self.layout == "FLAT" else ""

    def strip_loop(self, level, shape):
        points = list(product(*(range(n) for n in shape)))
        self.emit(level, f"size_t avl = {self.output_span};")
        self.emit(level, "while (avl > 0) {")
        self.emit(level + 1, f"const size_t {self.vector} = {self.strip_base}{self.output_span} - avl;")
        if self.strips == 1:
            self.single_strip(level + 1, points)
        else:
            self.emit(level + 1, f"if (avl > {self.strips - 1} * vlmax) {{")
            self.grouped_strips(level + 2, points)
            self.emit(level + 1, "} else {")
            self.single_strip(level + 2, points)
            self.emit(level + 1, "}")
        self.emit(level, "}")

    def block_loops(self, level, shape=()):
        axis = len(shape)
        if axis == len(self.axes):
            self.strip_loop(level, shape)
            return
        variable, base, extent = self.axes[axis]
        factor = self.factors[axis]
        tail = extent % factor
        end = str(extent - tail) if base == "0" else index(base, extent - tail)
        self.emit(level, f"for (int {variable} = {base}; {variable} < {end}; {variable} += {factor}) {{")
        self.block_loops(level + 1, shape + (factor,))
        self.emit(level, "}")
        if tail:
            self.emit(level, "{")
            self.emit(level + 1, f"const int {variable} = {end};")
            self.block_loops(level + 1, shape + (tail,))
            self.emit(level, "}")

    def generate(self):
        tile_level = 4 if self.layout == "FLAT" else 3
        self.block_loops(tile_level + 1)
        self.emit(tile_level, "}")
        self.emit(0, "}")
        return "\n".join(self.lines) + "\n"


def update_measurements(path, variants):
    with path.open(newline="") as stream:
        reader = csv.DictReader(stream)
        rows = list(reader)
        columns = list(reader.fieldnames)

    metadata = ("un", "uk", "uh", "uw", "uv", "vector_axis", "vector_registers", "maximal_vlens")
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


def generate_cell(layout):
    cell = ROOT / layout
    output = cell / "rvv"
    output.mkdir(exist_ok=True)
    source = (cell / "simple.c").read_text()
    factor_names = tuple("u" + axis[0] for axis in AXES[layout]) + ("uv",)
    variants = {}
    for (lmul, factors), vlens in maximal_blocks(layout):
        named_factors = dict(zip(factor_names, factors))
        name = f"m{lmul}_" + "_".join(f"{key}{value}" for key, value in named_factors.items())
        path = output / f"{name}.c"
        path.write_text(Emitter(layout, lmul, factors, source).generate())
        relative = path.relative_to(cell).as_posix()
        variants[relative] = dict(
            layer="conv1_2", op="fwd", layout=layout, batch=32, variant=name,
            lmul=lmul, source=relative, fpga_status="NOT_RUN", **named_factors,
            vector_axis=VECTOR[layout][0], vector_registers=register_count(factors, lmul),
            maximal_vlens=" ".join(map(str, vlens)),
        )
    update_measurements(cell / "measurements.csv", variants)
    print(f"{layout}: generated {len(variants)} maximal register blocks")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--layout", action="append", choices=tuple(AXES), help="generate one layout (repeatable)")
    args = parser.parse_args()
    for layout in dict.fromkeys(args.layout or AXES):
        generate_cell(layout)


if __name__ == "__main__":
    main()

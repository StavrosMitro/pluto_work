#!/usr/bin/env python3
"""Emit batchnorm RVV register blocks for the Pluto channel and sample tiles."""

from dataclasses import dataclass
from pathlib import Path
import argparse
import csv


ROOT = Path(__file__).resolve().parent
VLENS = (512, 1024, 2048, 4096)
LMULS = (1, 2, 4, 8)


@dataclass(frozen=True)
class Cell:
    layer: str
    direction: str
    layout: str
    spatial: int

    @property
    def backward(self):
        return self.direction == "bwd"

    @property
    def planar(self):
        return self.layout == "NCHW"

    @property
    def sample_tile(self):
        return 32 if self.layout == "NC" else 8

    @property
    def width(self):
        return self.spatial if self.planar else 32

    @property
    def banks_per_point(self):
        return 4 if self.backward else 1

    @property
    def operands(self):
        if self.backward:
            return 2 if self.planar else 3
        return 1 if self.planar else 2

    @property
    def post_groups(self):
        return (3 if self.backward else 2) if self.planar else 5

    @property
    def path(self):
        return f"{self.layer}/{self.direction}/{self.layout}"

    def tensor(self, name, p):
        p = f"({p})"
        if self.layout == "NC":
            return f"&{name}[{p}][c]"
        if self.planar:
            return f"&{name}[{p} / S][c][{p} % S]"
        return f"&{name}[{p} / S][{p} % S][c]"


def variants(cell):
    chosen = {}
    for vl in VLENS:
        for lmul in LMULS:
            capacity = vl * lmul // 32
            if lmul > 1 and cell.width <= capacity // 2:
                continue
            groups = 32 // lmul
            if groups < cell.post_groups:
                continue
            step = min(capacity, cell.width) if cell.planar else 1
            points = cell.sample_tile * cell.spatial // step
            banks = min(points, (groups - cell.operands) // cell.banks_per_point)
            if banks:
                chosen.setdefault((lmul, banks), []).append(vl)
    return sorted(chosen.items())


class Emitter:
    def __init__(self, cell, lmul, banks, source):
        self.cell = cell
        self.lmul = lmul
        self.banks = banks
        self.vtype = f"e32, m{lmul}, ta, ma"
        self.lines = source[:source.index("#pragma scop")].rstrip().splitlines()
        self.lines.insert(0, "#include <stddef.h>")

    def emit(self, level, line):
        self.lines.append("    " * level + line if line else "")

    def reg(self, group):
        return f"v{group * self.lmul}"

    def clobber(self, group):
        return [f'"v{i}"' for i in range(group * self.lmul, (group + 1) * self.lmul)]

    def asm(self, level, instr, write=None, operands=(), memory=False):
        args = ", ".join(operands)
        writes = [] if write is None else self.clobber(write)
        if memory:
            writes.append('"memory"')
        self.emit(level, f'asm volatile("{instr}" :: {args} : {", ".join(writes)});')

    def vec(self, level, op, dst, left, right=None):
        regs = [self.reg(dst), self.reg(left)]
        if right is not None:
            regs.append(self.reg(right))
        self.asm(level, f"{op} {', '.join(regs)}", dst)

    def scalar(self, level, op, dst, value, src=None):
        operands = f"{self.reg(dst)}, %0"
        if src is not None:
            operands += f", {self.reg(src)}"
        self.asm(level, f"{op} {operands}", dst, [f'"f"({value})'])

    def vector_scalar(self, level, op, dst, src, value):
        self.asm(level, f"{op} {self.reg(dst)}, {self.reg(src)}, %0", dst, [f'"f"({value})'])

    def read(self, level, dst, addr):
        self.asm(level, f"vle32.v {self.reg(dst)}, (%0)", dst, [f'"r"({addr})'], True)

    def write(self, level, src, addr):
        self.asm(level, f"vse32.v {self.reg(src)}, (%0)", None, [f'"r"({addr})'], True)

    def zero(self, level, group):
        self.asm(level, f"vmv.v.i {self.reg(group)}, 0", group)

    def setup_vl(self, level):
        self.emit(level, "size_t vl;")
        self.emit(level, f'asm volatile("vsetvli %0, %1, {self.vtype}"')
        self.emit(level, f'             : "=r"(vl) : "r"((size_t){self.cell.width}) : "memory");')

    def element(self, level, bank, point, phase):
        a = bank * self.cell.banks_per_point
        x = self.banks * self.cell.banks_per_point
        y = x + 1
        if not self.cell.backward:
            self.read(level, x, self.cell.tensor("input", point))
            if phase == "sum":
                self.vec(level, "vfadd.vv", a, a, x)
            else:
                if self.cell.planar:
                    self.vector_scalar(level, "vfsub.vf", x, x, "mean[c]")
                else:
                    self.vec(level, "vfsub.vv", x, x, y)
                self.vec(level, "vfmacc.vv", a, x, x)
            return
        self.read(level, x, self.cell.tensor("d_output", point))
        self.read(level, y, self.cell.tensor("x_norm", point))
        self.vec(level, "vfmacc.vv", a, x, y)
        self.vec(level, "vfadd.vv", a + 1, a + 1, x)
        if self.cell.planar:
            self.vector_scalar(level, "vfmul.vf", x, x, "gamma[c]")
        else:
            self.vec(level, "vfmul.vv", x, x, x + 2)
        self.write(level, x, self.cell.tensor("dxnorm", point))
        self.vec(level, "vfadd.vv", a + 2, a + 2, x)
        self.vec(level, "vfmacc.vv", a + 3, x, y)

    def reduce(self, level, phase, outputs):
        step = "vl" if self.cell.planar else "1"
        for a in range(self.banks * self.cell.banks_per_point):
            self.zero(level, a)
        if not self.cell.planar:
            if phase == "sq":
                self.read(level, self.banks + 1, "&mean[c]")
            elif self.cell.backward:
                self.read(level, self.banks * self.cell.banks_per_point + 2, "&gamma[c]")
        tile = self.cell.sample_tile
        self.emit(level, f"for (size_t tile = 0; tile < M; tile += {tile} * S) {{")
        self.emit(level + 1, f"const size_t end = tile + {tile} * S;")
        self.emit(level + 1, "size_t p = tile;")
        if self.banks > 1:
            self.emit(level + 1, f"for (; p + {self.banks} * {step} <= end; p += {self.banks} * {step}) {{")
            for bank in range(self.banks):
                self.element(level + 2, bank, f"p + {bank} * {step}" if bank else "p", phase)
            self.emit(level + 1, "}")
        self.emit(level + 1, f"for (; p < end; p += {step}) {{")
        self.element(level + 2, 0, "p", phase)
        self.emit(level + 1, "}")
        self.emit(level, "}")

        for i, out in enumerate(outputs):
            groups = range(i, self.banks * self.cell.banks_per_point, self.cell.banks_per_point)
            if self.cell.planar:
                scratch = self.banks * self.cell.banks_per_point
                self.asm(level, f"vmv.s.x {self.reg(scratch)}, zero", scratch)
                for reg in groups:
                    self.vec(level, "vfredusum.vs", scratch, reg, scratch)
                self.emit(level, f'asm volatile("vfmv.f.s %0, {self.reg(scratch)}" : "=f"({out}[c]));')
            else:
                first, *rest = groups
                for other in rest:
                    self.vec(level, "vfadd.vv", first, first, other)
                self.write(level, first, f"&{out}[c]")

    def inverse(self, level, dest, value):
        self.emit(level, f"float {dest} = {value} + 1.0e-5f;")
        self.emit(level, f'asm volatile("fsqrt.s %0, %0" : "+f"({dest}));')
        self.emit(level, f"{dest} = 1.0f / {dest};")

    def forward(self, level):
        self.reduce(level, "sum", ["sum"])
        self.emit(level, "for (size_t k = c; k < c + channels; ++k) {")
        self.emit(level + 1, "mean[k] = sum[k] * (1.0f / M);")
        self.emit(level + 1, "running_mean[k] = 0.9f * running_mean[k] + 0.1f * mean[k];")
        self.emit(level, "}")
        self.emit(level, "")
        self.reduce(level, "sq", ["sq"])
        self.emit(level, "for (size_t k = c; k < c + channels; ++k) {")
        self.emit(level + 1, "variance[k] = sq[k] * (1.0f / M);")
        self.emit(level + 1, "running_var[k] = 0.9f * running_var[k] + 0.1f * (variance[k] * ((float)M / (M - 1)));")
        self.inverse(level + 1, "scale", "variance[k]")
        self.emit(level + 1, "inv[k] = scale;")
        self.emit(level, "}")
        self.emit(level, "")

        if not self.cell.planar:
            for i, name in enumerate(("mean", "inv", "gamma", "beta")):
                self.read(level, i, f"&{name}[c]")
        self.emit(level, f"for (size_t p = 0; p < M; p += {'vl' if self.cell.planar else '1'}) {{")
        inner = level + 1
        x = 0 if self.cell.planar else 4
        self.read(inner, x, self.cell.tensor("input", "p"))
        if self.cell.planar:
            self.vector_scalar(inner, "vfsub.vf", x, x, "mean[c]")
            self.vector_scalar(inner, "vfmul.vf", x, x, "inv[c]")
            self.write(inner, x, self.cell.tensor("x_norm", "p"))
            self.scalar(inner, "vfmv.v.f", 1, "beta[c]")
            self.scalar(inner, "vfmacc.vf", 1, "gamma[c]", x)
            self.write(inner, 1, self.cell.tensor("output", "p"))
        else:
            self.vec(inner, "vfsub.vv", x, x, 0)
            self.vec(inner, "vfmul.vv", x, x, 1)
            self.write(inner, x, self.cell.tensor("x_norm", "p"))
            self.vec(inner, "vfmadd.vv", x, 2, 3)
            self.write(inner, x, self.cell.tensor("output", "p"))
        self.emit(level, "}")

    def backward(self, level):
        self.reduce(level, "grad", ["d_gamma", "d_beta", "S1", "S2"])
        self.emit(level, "for (size_t k = c; k < c + channels; ++k) {")
        self.inverse(level + 1, "scale", "variance[k]")
        self.emit(level + 1, "inv[k] = scale;")
        self.emit(level, "}")
        self.emit(level, "")
        if not self.cell.planar:
            for i, name in enumerate(("S1", "S2", "inv")):
                self.read(level, i, f"&{name}[c]")
        self.emit(level, f"for (size_t p = 0; p < M; p += {'vl' if self.cell.planar else '1'}) {{")
        inner = level + 1
        x, dx = (0, 1) if self.cell.planar else (3, 4)
        self.read(inner, x, self.cell.tensor("x_norm", "p"))
        self.read(inner, dx, self.cell.tensor("dxnorm", "p"))
        if self.cell.planar:
            self.scalar(inner, "vfmv.v.f", 2, "S1[c]")
            self.scalar(inner, "vfmacc.vf", 2, "S2[c]", x)
            self.scalar(inner, "vfnmsac.vf", dx, "(1.0f / M)", 2)
            self.vector_scalar(inner, "vfmul.vf", dx, dx, "inv[c]")
        else:
            self.vec(inner, "vfmadd.vv", x, 1, 0)
            self.scalar(inner, "vfnmsac.vf", dx, "(1.0f / M)", x)
            self.vec(inner, "vfmul.vv", dx, dx, 2)
        self.write(inner, dx, self.cell.tensor("d_input", "p"))
        self.emit(level, "}")

    def source(self):
        self.setup_vl(1)
        self.emit(1, f"const size_t channels = {'1' if self.cell.planar else 'vl'};")
        self.emit(1, "for (size_t ct = 0; ct < C; ct += 32) {")
        self.emit(2, "for (size_t c = ct; c < ct + 32; c += channels) {")
        self.emit(3, "/* Keep the producer and consumer phases in the same Pluto channel tile. */")
        if self.cell.backward:
            self.backward(3)
        else:
            self.forward(3)
        self.emit(2, "}")
        self.emit(1, "}")
        self.emit(0, "}")
        return "\n".join(self.lines) + "\n"


def cells():
    for layer, s in (("bn1_bn2", 1024), ("bn3_bn4", 256), ("bn5", 1)):
        for op in ("fwd", "bwd"):
            for layout in ("NCHW", "NHWC") if s > 1 else ("NC",):
                yield Cell(layer, op, layout, s)


def generate(cell):
    d = ROOT / cell.path
    table = d / "measurements.csv"
    source = (d / "scalar.c").read_text()
    common = dict(layer=cell.layer, op=cell.direction, layout=cell.layout, batch=32,
                  vector_axis="spatial" if cell.planar else "c",
                  reduction="unordered" if cell.planar else "per_channel")
    rows = [dict(common, variant="simple", lmul=1, source="simple.c", fpga_status="NOT_RUN")]
    for (lmul, banks), vlens in variants(cell):
        name = f"m{lmul}_banks{banks}"
        rel = f"rvv/{name}.c"
        (d / rel).write_text(Emitter(cell, lmul, banks, source).source())
        groups = max(cell.banks_per_point * banks + cell.operands, cell.post_groups)
        rows.append(dict(common, variant=name, lmul=lmul, source=rel, fpga_status="NOT_RUN",
                         banks=banks, vector_registers=groups * lmul,
                         maximal_vlens=" ".join(map(str, vlens))))
    if table.exists():
        with table.open(newline="") as stream:
            previous = {row["source"]: row for row in csv.DictReader(stream)}
        for row in rows:
            old = previous.get(row["source"], {})
            row.update({name: old[name] for name in ("fpga_status", "arch", "cycles") if old.get(name)})
    with table.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=[
            "layer", "op", "layout", "batch", "variant", "lmul", "source", "fpga_status",
            "arch", "cycles", "vector_axis", "reduction", "banks", "vector_registers", "maximal_vlens",
        ], lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)
    print(f"{cell.path}: {len(rows) - 1} variants")


def main():
    choices = {cell.path: cell for cell in cells()}
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cell", action="append", choices=choices, help="generate one cell (repeatable)")
    args = parser.parse_args()
    for path in dict.fromkeys(args.cell or choices):
        generate(choices[path])


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Lower the selected non-convolution Pluto schedules using existing RVV emitters."""

import argparse
import csv
from dataclasses import dataclass, replace
import importlib.util
import hashlib
import json
from pathlib import Path
import shutil
import sys

from study import digest, fc_metrics, flow, original, parse_schedule, pool_cases, pool_metrics


VLENS = (512, 1024, 2048, 4096)
LMULS = (1, 2, 4, 8)


def load_legacy(family, filename):
    name = f"legacy_{family}_{filename}"
    spec = importlib.util.spec_from_file_location(name, original(family) / f"{filename}.py")
    module = importlib.util.module_from_spec(spec)
    sys.modules[name] = module
    spec.loader.exec_module(module)
    return module


def emit_variants(directory, base, candidates):
    (directory / "rvv").mkdir(exist_ok=True)
    table = directory / "measurements.csv"
    previous = {}
    if table.exists():
        with table.open() as stream:
            for row in csv.DictReader(stream):
                previous.setdefault((row["source"], row.get("source_sha256")), []).append(row)
    rows = []
    for variant, lmul, factors, registers, vlens, code in candidates:
        if registers > 32:
            raise ValueError(f"{directory}/{variant}: {registers} physical vector registers")
        filename = "simple.c" if variant == "simple" else f"rvv/{variant}.c"
        sha = hashlib.sha256(code.encode()).hexdigest()
        (directory / filename).write_text(code)
        common = dict(base, variant=variant, source=filename, source_sha256=sha, lmul=lmul,
                      vector_registers=registers, maximal_vlens=" ".join(map(str, vlens)), **factors)
        rows.extend(dict(row, **common) for row in previous.get((filename, sha), [{"fpga_status": "NOT_RUN"}]))
    fields = list(dict.fromkeys(key for row in rows for key in row))
    with table.open("w") as stream:
        writer = csv.DictWriter(stream, fieldnames=fields, lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def fc_sources(module, path, chosen, phases, scalar, fuse_init):
    cell = next(cell for cell in module.cells() if cell.path == path)
    metrics = fc_metrics(path, phases, chosen.get("k_block", 0))
    if metrics["active_tile"] != [tuple(part) for part in chosen["active_tile"]]:
        raise ValueError(f"{path}: selected FC tile dimensions changed")
    row_width, cols, reduction = (size for _, size in metrics["active_tile"])
    init_band = phases["After tiling"]["S1"]
    if (row_width != 32 or cell.rows % row_width or cell.cols % cols or
            not all(f"{axis}/" in ",".join(init_band) for axis, _ in metrics["active_tile"][:2])):
        raise ValueError(f"{path}: incompatible output or init tile")
    cell = replace(cell, tile_cols=cols, tile_reduction=reduction)
    prefix = "#include <stddef.h>\n\n#define min(a, b) ((a) < (b) ? (a) : (b))\n\n"
    if path.endswith("/W_packed"):
        declarations = scalar.split("void prepare_weights", 1)[0].rstrip()
        prefix += declarations + f"""

void prepare_weights(void)
{{
    const ptrdiff_t stride = {cell.cols} * sizeof(float);
    for (int c = 0; c < {cell.cols}; ++c)
        for (size_t k = 0, vl; k < {cell.reduction}; k += vl) {{
            const size_t avl = {cell.reduction} - k;
            asm volatile("vsetvli %0, %1, e32, m4, ta, ma"
                         : "=r"(vl) : "r"(avl));
            asm volatile("vle32.v v4, (%0)" :: "r"(&W[c][k])
                         : "v4", "v5", "v6", "v7", "memory");
            asm volatile("vsse32.v v4, (%0), %1" :: "r"(&WT[k][c]), "r"(stride) : "memory");
        }}
}}

void kernel(void)
"""
    else:
        prefix += scalar.split("void kernel", 1)[0].rstrip() + "\n\nvoid kernel(void)\n"

    class FCEmitter(module.Emitter):
        def accumulator_transfer(self, level, col, row, reg, init):
            if init and not fuse_init:
                address = f"&{self.cell.output}[{row}][{col}]"
                self.transfer(level, f"vle32.v v{reg}, (%0)", address, reg, True)
            else:
                super().accumulator_transfer(level, col, row, reg, init)

        def pointwise(self, level, col_base, width, row_base, rows, relu=False):
            self.emit(level, f"for (int row = {row_base}; row < {row_base} + {rows}; ++row) {{")
            self.emit(level + 1, f"for (size_t off = 0; off < {width};) {{")
            level += 2
            self.set_vl(level, f"min(vlmax, {width} - off)")
            self.emit(level, f"const size_t col = {col_base} + off;")
            if relu:
                self.transfer(level, "vle32.v v0, (%0)", "&O[row][col]", 0, True)
                self.emit(level, 'asm volatile("vfmax.vf v0, v0, %0" :: "f"(0.0f) : '
                          f"{module.clobbers(0, self.lmul)});")
            elif cell.bias:
                self.transfer(level, "vle32.v v0, (%0)", "&bias[col]", 0, True)
            else:
                self.emit(level, f'asm volatile("vmv.v.i v0, 0" ::: {module.clobbers(0, self.lmul)});')
            self.transfer(level, "vse32.v v0, (%0)", f"&{'R' if relu else cell.output}[row][col]", 0, False)
            self.emit(level, "off += target_vl;")
            self.emit(level - 1, "}")
            self.emit(level - 2, "}")

        def mac_tile(self, level, row_base, col_base):
            start, end = "0", str(cell.reduction)
            if reduction < cell.reduction:
                self.emit(level, f"for (int red_base = 0; red_base < {cell.reduction}; red_base += {reduction}) {{")
                level += 1
                self.emit(level, f"const int red_end = min(red_base + {reduction}, {cell.reduction});")
                start, end = "red_base", "red_end"
            tail = row_width % self.rows
            full = row_width - tail
            self.emit(level, f"for (int row = {row_base}; row < {row_base} + {full}; row += {self.rows}) {{")
            self.row_block(level + 1, self.rows, col_base, start, end)
            self.emit(level, "}")
            if tail:
                self.emit(level, "{")
                self.emit(level + 1, f"const int row = {row_base} + {full};")
                self.row_block(level + 1, tail, col_base, start, end)
                self.emit(level, "}")
            if reduction < cell.reduction:
                self.emit(level - 1, "}")

        def output_tiles(self, level, action):
            self.emit(level, f"for (int row_base = 0; row_base < {cell.rows}; row_base += {row_width}) {{")
            self.emit(level + 1, f"for (int col_base = 0; col_base < {cell.cols}; col_base += {cols}) {{")
            action(level + 2, "row_base", "col_base")
            self.emit(level + 1, "}")
            self.emit(level, "}")

        def generate(self):
            self.emit(1, "size_t vlmax;")
            self.emit(1, f'asm volatile("vsetvli %0, zero, {self.vtype}" : "=r"(vlmax));')
            self.emit(1, "size_t active_vl = vlmax;")
            if chosen.get("k_block"):
                self.emit(1, f"for (int col_base = 0; col_base < {cell.cols}; col_base += {cols}) {{")
                if not fuse_init:
                    self.pointwise(2, "col_base", cols, "0", row_width)
                self.mac_tile(2, "0", "col_base")
                if cell.relu:
                    self.pointwise(2, "col_base", cols, "0", row_width, relu=True)
                self.emit(1, "}")
            else:
                if not fuse_init:
                    self.output_tiles(1, lambda level, row, col: self.pointwise(level, col, cols, row, row_width))
                self.output_tiles(1, self.mac_tile)
                if cell.relu:
                    self.output_tiles(1, lambda level, row, col: self.pointwise(level, col, cols, row, row_width, True))
            self.emit(0, "}")
            return "\n".join(self.lines) + "\n"

    if fuse_init and not cell.bias and reduction != cell.reduction:
        raise ValueError(f"{path}: zero-init fusion requires a full reduction tile")
    candidates = [("simple", 4, 1, 1, 1, ())]
    for temps, name in ((1, "reuse"), (2, "db")):
        for (lmul, rows, strips), vlens in module.maximal_blocks(cols, temps):
            candidates.append((f"m{lmul}_ur{rows}_uv{strips}_{name}", lmul, rows, strips, temps, vlens))
    for name, lmul, rows, strips, temps, vlens in candidates:
        factors = dict(ur=rows, uv=strips, schedule="db" if temps == 2 else "reuse")
        yield name, lmul, factors, (rows * strips + temps) * lmul, vlens, FCEmitter(
            cell, lmul, rows, strips, temps, prefix).generate()


def pool_sources(module, layer, direction, layout, chosen, phases, simple):
    cell = module.Cell(layer, direction, layout)
    axes, _ = pool_cases(cell.width, cell.channels, layout)
    active = chosen.get("axes", axes)
    metrics = pool_metrics(active, phases)
    if metrics["active_tile"] != [tuple(part) for part in chosen["active_tile"]]:
        raise ValueError(f"{cell.path}: selected MaxPool tile dimensions changed")
    tile = dict(metrics["active_tile"])
    variant = chosen["variant"]
    if variant == "baseline":
        if not (cell.channel_tile and metrics["active_tile"] == [
                ("n", 32), ("c", 32), ("out_y", cell.width), ("out_x", cell.width)]):
            raise ValueError(f"{cell.path}: existing MaxPool emitter does not implement the chosen tiles")
        for i, ((lmul, block), vlens) in enumerate([((1, (1, 1, 1, 1)), ()), *module.maximal_blocks(cell)]):
            factors = dict(zip(("n", "c", "out_y", "uv"), block))
            name = "simple" if not i else f"m{lmul}_" + "_".join(f"{key}{value}" for key, value in factors.items())
            emitter = module.Emitter(cell, lmul, block, simple)
            yield name, lmul, factors, emitter.regs, vlens, simple if not i else emitter.source()
        return
    if (variant, cell.planar) not in (("nc", True), ("yx", False)):
        raise ValueError(f"{cell.path}: unsupported MaxPool lowering {variant}")
    extent = dict(active)["p"]
    span = tile["p"]
    if extent % span or tile[cell.vector[0]] != cell.vector[1]:
        raise ValueError(f"{cell.path}: incompatible p tail or output-axis split")

    @dataclass(frozen=True)
    class CoalescedPool(module.Cell):
        @property
        def axes(self):
            return tuple((name, "p_base" if name == "p" else "0", size)
                         for name, size in metrics["active_tile"][:-1])

    class PoolEmitter(module.Emitter):
        def offsets(self, coords):
            point = coords["p"]
            if self.cell.planar:
                coords.update(n=f"({point}) / {cell.channels}", c=f"({point}) % {cell.channels}")
            else:
                coords.update(out_y=f"({point}) / {cell.width}", out_x=f"({point}) % {cell.width}")
            return super().offsets(coords)

        def source(self):
            self.emit(1, "size_t vl;")
            self.emit(1, f'asm volatile("vsetvli %0, %1, e32, m{self.lmul}, ta, ma"')
            self.emit(1, f'             : "=r"(vl) : "r"((size_t){cell.vector[1]}) : "memory");')
            if cell.backward:
                self.asm(1, f"vmv.v.i v{self.lmul}, 0", self.group(self.lmul))
            self.emit(1, f"for (int p_base = 0; p_base < {extent}; p_base += {span}) {{")
            self.block_loops(2)
            self.emit(1, "}")
            self.emit(0, "}")
            return "\n".join(self.lines) + "\n"

    coalesced = CoalescedPool(layer, direction, layout)
    keys = [axis[0] for axis in coalesced.axes] + ["uv"]
    candidates = [(1, (1,) * len(keys), ())]
    candidates.extend((lmul, block, vlens) for (lmul, block), vlens in module.maximal_blocks(coalesced))
    for i, (lmul, block, vlens) in enumerate(candidates):
        factors = dict(zip(keys, block))
        name = "simple" if not i else f"m{lmul}_" + "_".join(f"{key}{value}" for key, value in factors.items())
        emitter = PoolEmitter(coalesced, lmul, block, simple)
        yield name, lmul, factors, emitter.regs, vlens, emitter.source()


def bn_sources(module, path, chosen, phases, scalar, baseline):
    cell = next(cell for cell in module.cells() if cell.path == path)
    width = chosen.get("sample_width")
    if width:
        visits = {int(axis[2:]) for band in phases["After tiling"].values() for axis in band
                  if axis.startswith("p/")}
        if visits != {width} or any(band[0] != "c/32" for band in phases["After tiling"].values()):
            raise ValueError(f"{path}: BatchNorm tile order changed")

    @dataclass(frozen=True)
    class CoalescedBN(module.Cell):
        @property
        def sample_tile(self):
            return width

        def tensor(self, name, p):
            return f"&{name}[{p}][c]"

    class BNEmitter(module.Emitter):
        def reduce(self, level, phase, outputs):
            first = len(self.lines)
            super().reduce(level, phase, outputs)
            for i in range(first, len(self.lines)):
                self.lines[i] = self.lines[i].replace(f"{width} * S", str(width)).replace(
                    f"const size_t end = tile + {width};",
                    f"const size_t end = tile + {width} < M ? tile + {width} : M;")

        def source(self):
            code = super().source()
            body = code.splitlines()
            point = "            for (size_t p = 0; p < M; p += 1) {"
            start = body.index(point)
            end = body.index("            }", start)
            body[start:end+1] = [
                f"            for (size_t tile = 0; tile < M; tile += {width}) {{",
                f"                const size_t end = tile + {width} < M ? tile + {width} : M;",
                "                for (size_t p = tile; p < end; ++p) {",
                *["    " + line for line in body[start+1:end+1]],
                "            }",
            ]
            return "\n".join(body) + "\n"

    if width:
        cell = CoalescedBN(cell.layer, cell.direction, cell.layout, cell.spatial)
        emitter_type = BNEmitter
        original_banks = {}
        for vlen in VLENS:
            for lmul in LMULS:
                capacity = vlen * lmul // 32
                groups = 32 // lmul
                if (lmul > 1 and cell.width <= capacity // 2) or groups < cell.post_groups:
                    continue
                banks = min(width, (groups - cell.operands) // cell.banks_per_point)
                if banks:
                    original_banks.setdefault((lmul, banks), []).append(vlen)
        variants = sorted(original_banks.items())
    else:
        emitter_type = module.Emitter
        variants = module.variants(cell)
    for i, ((lmul, banks), vlens) in enumerate([((1, 1), ()), *variants]):
        groups = max(cell.banks_per_point * banks + cell.operands, cell.post_groups)
        name = "simple" if not i else f"m{lmul}_banks{banks}"
        if not i and baseline:
            groups = max(groups, 3) if cell.planar and not cell.backward else groups
            code = baseline
        else:
            code = emitter_type(cell, lmul, banks, scalar).source()
        yield name, lmul, dict(banks=banks, reduction="unordered" if cell.planar else "per_channel"), (
            groups * lmul), vlens, code


def relu_sources(direction, chosen, phases, scalar):
    backward = direction == "bwd"
    width = chosen["width"]
    extent = chosen["elements"]
    if phases["After tiling"] != {"S1": [f"p/{width}", "p"]} or width & (width - 1) or extent % width:
        raise ValueError("ReLU schedule requires a power-of-two tile that divides the tensor")
    variants = {}
    for vlen in VLENS:
        for lmul in LMULS:
            capacity = vlen*lmul//32
            if lmul > 1 and min(width, extent) <= capacity//2:
                continue
            budget = (32//lmul - int(backward)) // (2 if backward else 1)
            strips = min(max(1, min(width, extent)//capacity), budget)
            variants.setdefault((lmul, strips), []).append(vlen)
    for i, ((lmul, strips), vlens) in enumerate([((4, 1), ()), *sorted(variants.items())]):
        name = "simple" if not i else f"m{lmul}_uv{strips}"
        code = "#include <stddef.h>\n" + scalar.split("#pragma scop", 1)[0]
        lines = [code.rstrip(), "    size_t vl;",
                 f'    asm volatile("vsetvli %0, %1, e32, m{lmul}, ta, ma" : "=r"(vl) : "r"((size_t){width}));',
                 f"    for (size_t tile = 0; tile < {extent}; tile += {width}) {{",
                 f"        const size_t end = tile + {width};",
                 "        size_t p = tile;"]

        def group(indent, count):
            pad = " " * indent
            registers = []
            regs = lambda reg: ", ".join(f'"v{j}"' for j in range(reg, reg+lmul))
            for slot in range(count):
                offset = f"p + {slot} * vl"
                dst = (int(backward) + (2 if backward else 1)*slot)*lmul
                mask_data = dst + lmul
                registers.append((offset, dst, mask_data))
                lines.append(pad + f'asm volatile("vle32.v v{dst}, (%0)" :: "r"(&x[{offset}]) : {regs(dst)}, "memory");')
                if backward:
                    lines.append(pad + f'asm volatile("vle32.v v{mask_data}, (%0)" :: "r"(&dy[{offset}]) : '
                                 f'{regs(mask_data)}, "memory");')
            for offset, dst, mask_data in registers:
                if backward:
                    lines.append(pad + f'asm volatile("vmfgt.vf v0, v{dst}, %0" :: "f"(0.0f) : "v0");')
                    lines.append(pad + f'asm volatile("vmv.v.i v{dst}, 0" ::: {regs(dst)});')
                    lines.append(pad + f'asm volatile("vmerge.vvm v{dst}, v{dst}, v{mask_data}, v0" ::: {regs(dst)});')
                else:
                    lines.append(pad + f'asm volatile("vfmax.vf v{dst}, v{dst}, %0" :: "f"(0.0f) : {regs(dst)});')
                lines.append(pad + f'asm volatile("vse32.v v{dst}, (%0)" :: "r"(&y[{offset}]) : "memory");')
            lines.append(pad + f"p += {count} * vl;")

        if strips > 1:
            lines.append(f"        while (end - p >= {strips} * vl) {{")
            group(12, strips)
            lines.append("        }")
        lines.append("        while (p < end) {")
        group(12, 1)
        lines.extend(["        }", "    }", "}", ""])
        yield name, lmul, dict(uv=strips), (int(backward) + strips*(2 if backward else 1))*lmul, vlens, "\n".join(lines)


def install(family, selected, fuse_init=False):
    old = original(family)
    target = flow(family) / "minivggnet"
    target.mkdir(exist_ok=True)
    for header in old.glob("*.h"):
        shutil.copy2(header, target)
    if family == "operators":
        shutil.copy2(Path(__file__).with_name("relu_check.h"), target)
    module = load_legacy(family, "generate_unrolls")
    bn = load_legacy(family, "generate_batchnorm_unrolls") if family == "operators" else None
    for path, chosen in selected.items():
        layer, direction, layout = path.split("/")
        directory = target / path
        directory.mkdir(parents=True, exist_ok=True)
        trial = flow(family) / chosen["trial"]
        for name, expected in chosen["hashes"].items():
            if digest(trial / name) != expected:
                raise ValueError(f"{path}: {name} differs from the selected Pluto run")
        phases = json.loads((trial / "schedule.json").read_text())
        if parse_schedule((trial / "pluto.log").read_text()) != phases:
            raise ValueError(f"{path}: schedule.json disagrees with Pluto log")
        for name in ("scalar.c", "tiled.c", "schedule.json", "pluto.log", "pluto_command.txt", "tiled.pluto.cloog"):
            shutil.copy2(trial / name, directory)
        scalar = (directory / "scalar.c").read_text()
        base = dict(layer=layer, op=direction, layout=layout, batch=32)
        if (old / path / "harness").is_dir():
            shutil.copytree(old / path / "harness", directory / "harness", dirs_exist_ok=True)
        if family == "fc":
            base["vector_axis"] = next(c.axis for c in module.cells() if c.path == path)
            variants = fc_sources(module, path, chosen, phases, scalar, fuse_init)
        elif layer.startswith("pool"):
            base["vector_axis"] = "out_x" if layout == "NCHW" else "c"
            variants = pool_sources(module, layer, direction, layout, chosen, phases, (old / path / "simple.c").read_text())
        elif layer.startswith("bn"):
            base["vector_axis"] = "s" if layout == "NCHW" else "c"
            simple = directory / "simple.c"
            baseline = simple.read_text() if simple.exists() else ""
            prefix = "/* Hand-tuned BatchNorm baseline. Schedule SHA-256: "
            if baseline.startswith(prefix):
                if baseline.splitlines()[0] != prefix + chosen["hashes"]["schedule.json"] + " */":
                    raise ValueError(f"{path}: hand-tuned baseline is tied to a different schedule")
            else:
                baseline = ""
            variants = bn_sources(bn, path, chosen, phases, scalar, baseline)
        else:
            base["vector_axis"] = "p"
            harness = directory / "harness"
            harness.mkdir(exist_ok=True)
            (harness / "check.c").write_text(f'#define ELEMENTS {chosen["elements"]}\n'
                                             f'#define BACKWARD {int(direction == "bwd")}\n'
                                             '#include "../../../../relu_check.h"\n')
            variants = relu_sources(direction, chosen, phases, scalar)
        emit_variants(directory, base, variants)
        print(f"{family}/{path}: {chosen['variant']}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--family", choices=("fc", "operators"), action="append")
    parser.add_argument("--fuse-init", action="store_true", help="explicitly fuse FC init with MAC")
    args = parser.parse_args()
    for family in args.family or ("fc", "operators"):
        selected = json.loads((flow(family) / "investigation/selected.json").read_text())
        install(family, selected, args.fuse_init)


if __name__ == "__main__":
    main()

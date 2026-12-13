#!/usr/bin/env python3
"""Generate pipelined RVV unrolls for the existing conv1_2 Pluto tiles."""

import argparse
from collections import Counter
import csv
from itertools import product
from math import prod
from pathlib import Path
import re
from textwrap import dedent

from fwd.generate_unrolls import Emitter, LMULS, VLENS, AXES, VECTOR, clobbers, schedule
from fwd.NCHW.generate_unrolls import AXES as FORWARD_NCHW_AXES
from fwd.NCHW.generate_unrolls import schedule as nchw_schedule
from generate_backward_unrolls import CELLS, extract, prepare_dinput_weights, tap_interval


ROOT = Path(__file__).resolve().parent
FUSED = "fwd_fused_conv_relu/NHWC"
FORWARD = ("fwd/NCHW", "fwd/FLAT", "fwd/NHWC", FUSED)
BACKWARD = {cell.directory: cell for cell in CELLS}
SCALAR_CACHE_LIMIT = 8


def kernel_shape(path):
    if path == "fwd/NCHW":
        return FORWARD_NCHW_AXES, ("w", 32)
    if path in FORWARD:
        layout = path.split("/")[1]
        return AXES[layout], VECTOR[layout]
    cell = BACKWARD[path]
    return cell.axes, (cell.vector, cell.span)


def modes(path):
    cell = BACKWARD.get(path)
    if cell and cell.horizontal:
        return ("grouped", "grouped_sp")
    if path in ("fwd/NCHW", "fwd/FLAT") or (cell and cell.mode == "di_slide"):
        return ("sc", "sp")
    return ("db",)


def operand_groups(mode, factors):
    if mode.startswith("grouped"):
        return (2 if mode == "grouped_sp" else 1), factors[0]
    return (2 if mode in ("sp", "db") else 1), 0


def group_count(mode, factors):
    inputs, gradients = operand_groups(mode, factors)
    return prod(factors) + inputs + gradients


def maximal_blocks(path, mode, *, shape=None, stream_count=None):
    axes, (_, span) = shape if shape is not None else kernel_shape(path)
    sizes = tuple(axis[2] for axis in axes)
    horizontal = mode.startswith("grouped")
    blocks = {}
    for vlen in VLENS:
        for lmul in LMULS:
            vlmax = vlen * lmul // 32
            if lmul > 1 and span <= vlmax // 2:
                continue
            # Output tails have their own VL phase. Reduction banks can also
            # hold a shorter strip because tu preserves their unused lanes.
            strips = (span + vlmax - 1) // vlmax if horizontal else max(1, span // vlmax)
            cap = 32 // lmul
            extents = sizes + (strips,)
            feasible = set()
            for block in product(*(range(1, min(n, cap - 1) + 1) for n in extents)):
                if group_count(mode, block) > cap:
                    continue
                if mode == "sp":
                    streams = (stream_count(block) if stream_count is not None else
                               prod(b for (axis, _, _), b in zip(axes, block)
                                    if axis not in ("c", "k")) * block[-1])
                    if streams < 2:
                        continue
                if mode == "grouped_sp" and block[1] * block[2] < 2:
                    continue
                feasible.add(block)
            for block in sorted(feasible):
                if all(block[:i] + (factor + 1,) + block[i + 1:] not in feasible
                       for i, factor in enumerate(block)):
                    blocks.setdefault((lmul, block), []).append(vlen)
    return sorted(blocks.items())


def source_parts(path, source, lmul):
    if path == "fwd/NCHW":
        prefix, tiles, _, reduction = nchw_schedule(source)
        level = 5
    elif path == FUSED:
        tile = source.index("    for (int h_tile")
        point = source.index("                for (int n", tile)
        start = source.index("                                for (int t11", point)
        end = source.index("                                            const float input", start)
        prefix, tiles = source[:tile].rstrip(), source[tile:point].rstrip()
        reduction = dedent(source[start:end]).strip("\n").splitlines()
        level = 4
    elif path in FORWARD:
        layout = path.split("/")[1]
        prefix, tiles, reduction = schedule(source, layout, lmul)
        level = 5 if layout == "FLAT" else 4
    else:
        cell = BACKWARD[path]
        prefix, tiles, level, reduction = extract(cell, source)
        if cell.operation == "dInput":
            prefix = prepare_dinput_weights(prefix, cell.layout)
        if cell.mode == "di_slide":
            row, tap = ("t13", "t14") if cell.layout == "NCHW" else ("t11", "t12")
            i, lower, upper = tap_interval(reduction, tap)
            reduction = reduction[:i - 1] + [
                reduction[i - 1] + " {",
                f"        const int r = {row} - 2 * k;",
                f"        const int s_lo = {lower} - 2 * k - 2 * {row};",
                f"        const int s_hi = {upper} - 2 * k - 2 * {row};",
            ]
    prefix = prefix.replace("e32, m4,", f"e32, m{lmul},").replace(clobbers(0, 4), clobbers(0, lmul))
    return prefix, tiles, level, reduction


class ScheduledEmitter(Emitter):
    def __init__(self, path, mode, lmul, factors, source):
        self.path = path
        self.mode = mode
        self.lmul = lmul
        self.factors = factors
        self.strips = factors[-1]
        self.cell = BACKWARD.get(path)
        self.layout = self.cell.layout if self.cell else path.split("/")[1]
        self.horizontal = bool(self.cell and self.cell.horizontal)
        self.axes, (self.vector, self.span) = kernel_shape(path)
        prefix, tiles, self.point_level, self.reduction = source_parts(path, source, lmul)
        self.lines = [
            "/* Generated from simple.c by generate_scheduled_unrolls.py.",
            f" * Schedule={mode}, LMUL={lmul}, factors={factors}.",
            f" * Peak physical vector registers={group_count(mode, factors) * lmul}.",
            " */",
            self.configure_prefix(prefix),
            "",
            tiles,
        ]
        if mode == "db":
            inner = dict.fromkeys(("fwd/NHWC", "dWeights_pluto_order/NCHW", "dWeights_pluto_order/NHWC"), "t14")
            inner["dInput/NHWC"] = "t15"
            inner[FUSED] = "t13"
            iterator = inner[path]
            i, _, upper = tap_interval(self.reduction, iterator)
            self.reduction[i + 1] = self.reduction[i + 1].replace(f"++{iterator}", f"{iterator} += 2")
            self.reduction.append(f"            const int paired = {iterator} < {upper};")

    @property
    def vtype(self):
        tail = "tu" if self.horizontal else "ta"
        return f"e32, m{self.lmul}, {tail}, ma"

    @property
    def uniform_vl(self):
        return self.layout != "FLAT" and not self.horizontal and (self.span & (self.span - 1)) == 0

    def configure_prefix(self, prefix):
        setup = (
            "    size_t vlmax;\n"
            f'    asm volatile("vsetvli %0, zero, {self.vtype}" : "=r"(vlmax));\n'
            "    size_t active_vl = vlmax;\n"
        )
        if self.horizontal:
            prefix = prefix[:prefix.index("\n    size_t vlmax;")]
            return prefix.rstrip() + "\n\n" + setup + f"    const size_t reduce_vl = min(vlmax, {self.span}u);"

        if self.uniform_vl:
            # A power-of-two AVL and VLMAX give a stable min(AVL, VLMAX).
            setup = (
                "    size_t full_vl;\n"
                f'    asm volatile("vsetvli %0, %1, {self.vtype}"'
                f' : "=r"(full_vl) : "r"((size_t){self.span}));\n'
            )
        else:
            setup += f"    const size_t full_vl = min(vlmax, {self.span}u);\n"

        if self.path == FUSED:
            return prefix + "\n" + setup.rstrip()

        entry = prefix.index("\n{", prefix.index(f"void {self.entry}(void)")) + 2
        prefix = prefix[:entry] + "\n" + setup + prefix[entry:]
        init_vl = re.compile(r"^( +)size_t vl;\n", re.MULTILINE)

        def cached(match):
            pad = match[1]
            if self.uniform_vl:
                return f"{pad}const size_t vl = full_vl;\n"
            return (
                f"{pad}const size_t vl = min(full_vl, avl);\n"
                f"{pad}if (active_vl != vl) {{\n"
                f'{pad}    asm volatile("vsetvli zero, %0, {self.vtype}" :: "r"(vl));\n'
                f"{pad}    active_vl = vl;\n"
                f"{pad}}}\n"
            )

        prefix, count = init_vl.subn(cached, prefix)
        assert count == 1
        prefix, count = re.subn(r'^ +"vsetvli %\[vl\], %\[avl\], .*"\n', "", prefix, flags=re.MULTILINE)
        assert count == 1
        return prefix.replace(': [vl] "=&r"(vl)', ':').replace('[avl] "r"(avl), ', '')

    @property
    def entry(self):
        if self.path == FUSED:
            return "forward_relu"
        return (self.cell.operation if self.cell else "fwd") + "_" + self.layout

    def select_vl(self, level, span):
        if self.uniform_vl:
            return
        self.emit(level, f"if (active_vl != {span}) {{")
        self.set_vl(level + 1, span)
        self.emit(level + 1, f"active_vl = {span};")
        self.emit(level, "}")

    def output(self, point, strip):
        if not self.cell:
            return super().output(point, strip)
        name = "dI" if self.cell.operation == "dInput" else "dW"
        axes = self.coordinates(point)
        if not self.horizontal:
            axes += (self.strip_origin(strip),)
        return name + "".join(f"[{i}]" for i in axes)

    def slide(self, level, dest, src, tail):
        self.emit(level, f'asm volatile("vfslide1down.vf v{dest}, v{src}, %0"')
        self.emit(level, f'             :: "f"({tail}) : {clobbers(dest, self.lmul)});')

    def cache_scalars(self, level, items):
        """Name a bounded set of operands that are actually reused."""
        names = {}
        for (expr, guard), count in Counter(items).items():
            if count > 1:
                name = f"scalar_{len(names)}"
                value = f"{guard} ? {expr} : 0.0f" if guard else expr
                self.emit(level, f"const float {name} = {value};")
                names[expr, guard] = name
                if len(names) == SCALAR_CACHE_LIMIT:
                    break
        return names

    def planar_events(self, points, strips):
        streams = {}
        for strip in strips:
            origin = self.strip_origin(strip)
            for slot, point in enumerate(points):
                n, channel, *height = self.coordinates(point)
                if self.cell:
                    row = f"dO[{n}][k]"
                    weight = f"W_KRSC[k][r][{{tap}}][{channel}]"
                else:
                    row = f"I[{n}][c]"
                    weight = f"W[{channel}][c][r][{{tap}}]"
                if height:
                    row += f"[{height[0]} + r]"
                    start = origin
                else:
                    start = f"{origin} + 34 * r"
                streams.setdefault((row, start), []).append((self.accumulator(slot, strip, points), weight))
        return list(streams.items())

    def planar_macs(self, level, points, strips, scratch):
        events = self.planar_events(points, strips)
        ping_pong = self.mode == "sp" and len(events) > 1
        self.emit(level, "if (s_lo <= s_hi) {")
        level += 1
        taps = ("s_lo", "s_lo + 1", "s_lo + 2")
        guards = ("", "s_lo < s_hi", "s_lo + 1 < s_hi")
        names = self.cache_scalars(level, ((w.format(tap=tap), guard) for _, items in events
                                          for _, w in items for tap, guard in zip(taps, guards)))
        for i, ((row, start), items) in enumerate(events):
            reg = scratch + self.lmul * (i % 2) if ping_pong else scratch
            if i == 0 or not ping_pong:
                self.load(level, reg, f"{row}[{start} + s_lo]")
            for j, (acc, weight) in enumerate(items):
                expr = weight.format(tap=taps[0])
                self.fma(level, acc, names.get((expr, ""), expr), reg)
                if j == 0 and ping_pong and i + 1 < len(events):
                    next_row, next_start = events[i + 1][0]
                    self.load(level, scratch + self.lmul * ((i + 1) % 2), f"{next_row}[{next_start} + s_lo]")
            for j in (1, 2):
                self.emit(level, f"if ({guards[j]}) {{")
                self.slide(level + 1, reg, reg, f"{row}[{start} + {taps[j]} + vl - 1]")
                for acc, weight in items:
                    expr = weight.format(tap=taps[j])
                    self.fma(level + 1, acc, names.get((expr, guards[j]), expr), reg)
                self.emit(level, "}")
        self.emit(level - 1, "}")

    def pair_events(self, points, strips):
        streams = {}
        for strip in strips:
            origin = self.strip_origin(strip)
            for slot, point in enumerate(points):
                p = self.coordinates(point)
                if self.path in ("fwd/NHWC", FUSED):
                    n, h, w = p
                    vector = f"W[r][s][{{term}}][{origin}]"
                    scalar = f"I[{n}][{h} + r][{w} + s][{{term}}]"
                    term = "c"
                elif self.path == "dInput/NHWC":
                    n, h, w = p
                    vector = f"W_RSKC[r][s][{{term}}][{origin}]"
                    scalar = f"dO[{n}][{h} + r][{w} + s][{{term}}]"
                    term = "k"
                elif self.layout == "NHWC":
                    r, s, c = p
                    vector = f"dO[n][h][{{term}}][{origin}]"
                    scalar = f"I[n][h + {r}][{{term}} + {s}][{c}]"
                    term = "w"
                else:
                    k, c, r = p
                    vector = f"I[n][{c}][h + {r}][{{term}} + {origin}]"
                    scalar = f"dO[n][{k}][h][{{term}}]"
                    term = "w"
                streams.setdefault(vector, []).append((self.accumulator(slot, strip, points), scalar))
        return term, streams

    def paired_macs(self, level, points, strips, scratch):
        term, events = self.pair_events(points, strips)
        terms = term, f"{term} + 1"
        guards = "", "paired"
        names = self.cache_scalars(level, ((s.format(term=t), guard) for items in events.values()
                                          for _, s in items for t, guard in zip(terms, guards)))
        other = scratch + self.lmul
        for vector, items in events.items():
            self.load(level, scratch, vector.format(term=term))
            for j, (acc, scalar) in enumerate(items):
                expr = scalar.format(term=term)
                self.fma(level, acc, names.get((expr, ""), expr), scratch)
                if j == 0:
                    self.emit(level, "if (paired) {")
                    if self.path == "dWeights_pluto_order/NCHW":
                        self.slide(level + 1, other, scratch, vector.format(term="w + vl"))
                    else:
                        self.load(level + 1, other, vector.format(term=terms[1]))
                    self.emit(level, "}")
            self.emit(level, "if (paired) {")
            for acc, scalar in items:
                expr = scalar.format(term=terms[1])
                self.fma(level + 1, acc, names.get((expr, "paired"), expr), other)
            self.emit(level, "}")

    def output_group(self, level, points, length):
        strips = range(length)
        scratch = length * len(points) * self.lmul
        self.select_vl(level, "vl")
        if self.path == FUSED:
            for strip in strips:
                for slot, point in enumerate(points):
                    address = self.output(point, strip)
                    origin = self.strip_origin(strip)
                    acc = self.accumulator(slot, strip, points)
                    self.emit(level, f'asm volatile("vle32.v v{acc}, (%0)"'
                                     f' :: "r"(t7 == 0 ? &bias[{origin}] : &{address})'
                                     f' : {clobbers(acc, self.lmul)}, "memory");')
        else:
            self.transfer(level, points, strips, self.load)
        for line in self.reduction:
            self.emit(level, line)
        if self.mode == "db":
            self.paired_macs(level + 3, points, strips, scratch)
            self.emit(level + 2, "}")
        else:
            self.planar_macs(level + 2, points, strips, scratch)
            self.emit(level + 1, "}")
        self.transfer(level, points, strips, self.store)

    def output_strips(self, level, points):
        self.emit(level, f"size_t avl = {self.output_span};")
        self.emit(level, "const size_t vl = full_vl;")
        self.emit(level, f"while (avl >= {self.strips} * vl) {{")
        self.emit(level + 1, f"const size_t {self.vector} = {self.strip_base}{self.output_span} - avl;")
        self.output_group(level + 1, points, self.strips)
        self.emit(level + 1, f"avl -= {self.strips} * vl;")
        self.emit(level, "}")
        # Cover full strips left after the main block, then configure the
        # final partial strip once. Powers of two bound emitted cleanup code.
        for count in (1 << bit for bit in reversed(range((self.strips - 1).bit_length()))):
            self.emit(level, f"if (avl >= {count} * vl) {{")
            self.emit(level + 1, f"const size_t {self.vector} = {self.strip_base}{self.output_span} - avl;")
            self.output_group(level + 1, points, count)
            self.emit(level + 1, f"avl -= {count} * vl;")
            self.emit(level, "}")
        if not self.uniform_vl:
            self.emit(level, "if (avl > 0) {")
            self.emit(level + 1, "const size_t vl = avl;")
            self.emit(level + 1, f"const size_t {self.vector} = {self.strip_base}{self.output_span} - avl;")
            self.output_group(level + 1, points, 1)
            self.emit(level, "}")

    def reduction_events(self, points):
        gradients = {}
        rows = {}
        for slot, point in enumerate(points):
            k, c, r, s = self.coordinates(point)
            if self.layout == "FLAT":
                grad, row, offset = f"dO[n][{k}][t]", f"I[n][{c}]", f"t + 34 * ({r})"
            else:
                grad, row, offset = f"dO[n][{k}][h][w]", f"I[n][{c}][h + {r}]", "w"
            g = gradients.setdefault(grad, len(gradients))
            taps = rows.setdefault((row, offset), {})
            taps.setdefault(s, []).append((slot, g))
        return gradients, list(rows.items())

    def horizontal_segment(self, level, points, bank):
        gradients, rows = self.reduction_events(points)
        first_grad = len(points) * self.strips * self.lmul
        first_input = first_grad + len(gradients) * self.lmul
        for address, slot in gradients.items():
            self.load(level, first_grad + slot * self.lmul, address)
        ping_pong = self.mode == "grouped_sp" and len(rows) > 1
        for i, ((row, offset), taps) in enumerate(rows):
            reg = first_input + (i % 2) * self.lmul if ping_pong else first_input
            for j, (tap, items) in enumerate(taps.items()):
                address = f"{row}[{offset} + {tap}]"
                if j:
                    self.slide(level, reg, reg, f"{row}[{offset} + {tap} + vl - 1]")
                elif i == 0 or not ping_pong:
                    self.load(level, reg, address)
                for k, (slot, grad) in enumerate(items):
                    acc = self.accumulator(slot, bank, points)
                    g = first_grad + grad * self.lmul
                    self.emit(level, f'asm volatile("vfmacc.vv v{acc}, v{reg}, v{g}" ::: {clobbers(acc, self.lmul)});')
                    if j == 0 and k == 0 and ping_pong and i + 1 < len(rows):
                        (next_row, next_offset), next_taps = rows[i + 1]
                        self.load(level, first_input + ((i + 1) % 2) * self.lmul,
                                  f"{next_row}[{next_offset} + {next(iter(next_taps))}]")

    def reduction_strips(self, level, points):
        count = len(points) * self.strips
        self.select_vl(level, "reduce_vl")
        for slot in range(count):
            acc = slot * self.lmul
            self.emit(level, f'asm volatile("vmv.v.i v{acc}, 0" ::: {clobbers(acc, self.lmul)});')
        for line in self.reduction:
            self.emit(level, line)
        depth = 1 if self.layout == "FLAT" else 2
        self.emit(level + depth, "while (avl > 0) {")
        inner = level + depth + 1
        for bank in range(self.strips):
            self.emit(inner, "{" if bank == 0 else "if (avl > 0) {")
            self.emit(inner + 1, "const size_t vl = min(reduce_vl, avl);")
            self.select_vl(inner + 1, "vl")
            self.horizontal_segment(inner + 1, points, bank)
            self.emit(inner + 1, f"{self.vector} += (int)vl;")
            self.emit(inner + 1, "avl -= vl;")
            self.emit(inner, "}")
        self.emit(level + depth, "}")
        self.emit(level + depth - 1, "}")

        self.select_vl(level, "reduce_vl")
        seed, dest = count * self.lmul, (count + 1) * self.lmul
        self.emit(level, f'asm volatile("vmv.s.x v{seed}, zero" ::: "v{seed}");')
        for slot, point in enumerate(points):
            self.emit(level, "{")
            self.emit(level + 1, "float sum;")
            self.emit(level + 1, "float partial;")
            for bank in range(self.strips):
                acc = self.accumulator(slot, bank, points)
                self.emit(level + 1, f'asm volatile("vfredusum.vs v{dest}, v{acc}, v{seed}\\n\\t"')
                self.emit(level + 1, f'             "vfmv.f.s %0, v{dest}" : "=f"(partial) :: "v{dest}");')
                self.emit(level + 1, "sum += partial;" if bank else "sum = partial;")
            self.emit(level + 1, f"{self.output(point, 0)} += sum;")
            self.emit(level, "}")

    def strip_loop(self, level, shape):
        points = list(product(*(range(n) for n in shape)))
        if self.horizontal:
            self.reduction_strips(level, points)
        else:
            self.output_strips(level, points)

    def generate(self):
        level = self.point_level
        self.block_loops(level)
        if self.path != "dInput/NHWC":
            self.emit(level - 1, "}")
        if self.path == FUSED:
            self.emit_relu()
        self.emit(0, "}")
        output = "\n".join(self.lines) + "\n"
        return re.sub(r'^#include "\.\./', '#include "../../', output, flags=re.MULTILINE)


    def emit_relu(self):
        self.emit(3, "for (int n = 0; n < 32; ++n)")
        self.emit(4, "for (int h = 8 * h_tile; h < 8 * h_tile + 8; ++h)")
        self.emit(5, "for (size_t t = 0; t < 256; t += full_vl) {")
        self.emit(6, "const size_t w = 8 * w_tile + t / 32;")
        self.emit(6, "const size_t k = t % 32;")
        self.load(6, 0, "O[n][h][w][k]")
        self.emit(6, f'asm volatile("vfmax.vf v0, v0, %0" :: "f"(0.0f) : {clobbers(0, self.lmul)});')
        self.store(6, 0, "R[n][h][w][k]")
        self.emit(5, "}")
        self.emit(2, "}")
        self.emit(1, "}")


def update_table(path, variants):
    with path.open(newline="") as stream:
        reader = csv.DictReader(stream)
        columns = list(reader.fieldnames)
        rows = list(reader)
    metadata = ("un", "uk", "uc", "uh", "uw", "ur", "us", "uv", "vector_axis", "vector_registers",
                "maximal_vlens", "reduction", "schedule", "input_groups", "gradient_groups")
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


def generate_cell(path):
    cell = ROOT / path
    (cell / "rvv").mkdir(exist_ok=True)
    source = (cell / "simple.c").read_text()
    axes, (vector, _) = kernel_shape(path)
    names = tuple("u" + name for name, _, _ in axes) + ("uv",)
    variants = {}
    for mode in modes(path):
        for (lmul, factors), vlens in maximal_blocks(path, mode):
            named = dict(zip(names, factors))
            name = f"m{lmul}_" + "_".join(f"{key}{value}" for key, value in named.items()) + "_" + mode
            relative = f"rvv/{name}.c"
            emitter = ScheduledEmitter(path, mode, lmul, factors, source)
            (cell / relative).write_text(emitter.generate())
            inputs, grads = operand_groups(mode, factors)
            variants[relative] = dict(
                layer="conv1_2", op=emitter.cell.operation if emitter.cell else ("fwd_fused_conv_relu" if path == FUSED else "fwd"),
                layout=emitter.layout, batch=32, variant=name, lmul=lmul, source=relative,
                fpga_status="NOT_RUN", **named, vector_axis=vector,
                vector_registers=group_count(mode, factors) * lmul,
                maximal_vlens=" ".join(map(str, vlens)),
                reduction="unordered" if emitter.horizontal else "output_stationary",
                schedule=mode, input_groups=inputs, gradient_groups=grads,
            )
    update_table(cell / "measurements.csv", variants)
    print(f"{path}: generated {len(variants)} scheduled blocks")


def main():
    paths = (*FORWARD, *BACKWARD)
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cell", action="append", choices=paths, help="generate one cell (repeatable)")
    args = parser.parse_args()
    for path in dict.fromkeys(args.cell or paths):
        generate_cell(path)


if __name__ == "__main__":
    main()

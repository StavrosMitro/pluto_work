#!/usr/bin/env python3
"""Generate maximal output-register blocks for the conv2_2 NCHW Pluto schedule."""

import argparse
import csv
from itertools import product
from math import prod
from pathlib import Path
from textwrap import dedent


CELL = Path(__file__).resolve().parent
LMULS = (1, 2, 4, 8)
BOARD_VLENS = (512, 1024, 2048, 4096)
WIDTH = 16
# These are the n, k and h point-loop extents inside a single Pluto MAC tile.
AXES = (("n", "0", 32), ("k", "16 * k_tile", 16), ("h", "0", 16))


def register_count(factors, lmul):
    return (prod(factors) + 1) * lmul


def maximal_blocks(lmul):
    extents = tuple(extent for _, _, extent in AXES)
    feasible = {
        factors for factors in product(*(range(1, extent + 1) for extent in extents))
        if register_count(factors, lmul) <= 32
    }
    for factors in sorted(feasible):
        increments = (
            factors[:i] + (factor + 1,) + factors[i + 1:]
            for i, factor in enumerate(factors)
        )
        if all(increment not in feasible for increment in increments):
            yield factors


def useful_lmul(lmul):
    return lmul == 1 or any(WIDTH > vlen // 32 * (lmul // 2) for vlen in BOARD_VLENS)


def clobbers(base, lmul):
    return ", ".join(f'"v{reg}"' for reg in range(base, base + lmul))


def index(base, offset):
    return f"{base} + {offset}" if offset else base


def emit_strip(lines, indent, shape, lmul, reduction_lines, loads_only):
    def emit(line, levels=0):
        lines.append("    " * (indent + levels) + line)

    un, uk, uh = shape
    points = list(product(range(un), range(uk), range(uh)))
    registers = {point: slot * lmul for slot, point in enumerate(points)}
    input_reg = len(points) * lmul

    def emit_input_macs(ni, hi, tap, level, slide=False):
        row = f"I[{index('n', ni)}][c][{index('h', hi)} + r]"
        if slide:
            emit(f'asm volatile("vfslide1down.vf v{input_reg}, v{input_reg}, %0"', level)
            emit(f'             :: "f"({row}[w + s + vl]) : {clobbers(input_reg, lmul)});', level)
        else:
            emit(f'asm volatile("vle32.v v{input_reg}, (%0)"', level)
            emit(f'             :: "r"(&{row}[w + {tap}]) : {clobbers(input_reg, lmul)}, "memory");', level)
        for ki in range(uk):
            reg = registers[ni, ki, hi]
            weight = f"W[{index('k', ki)}][c][r][{tap}]"
            emit(f'asm volatile("vfmacc.vf v{reg}, %0, v{input_reg}"', level)
            emit(f'             :: "f"({weight}) : {clobbers(reg, lmul)});', level)

    emit(f"size_t avl = {WIDTH};")
    emit("while (avl > 0) {")
    emit(f"const size_t w = {WIDTH} - avl;", 1)
    emit("size_t vl;", 1)
    emit(f'asm volatile("vsetvli %0, %1, e32, m{lmul}, ta, ma"', 1)
    emit('             : "=r"(vl) : "r"(avl));', 1)

    for (ni, ki, hi), reg in registers.items():
        output = f"O[{index('n', ni)}][{index('k', ki)}][{index('h', hi)}][w]"
        emit(f'asm volatile("vle32.v v{reg}, (%0)"', 1)
        emit(f'             :: "r"(&{output}) : {clobbers(reg, lmul)}, "memory");', 1)

    lines.append("")
    for line in reduction_lines:
        emit(line, 1)
    if loads_only:
        for ni, hi in product(range(un), range(uh)):
            emit_input_macs(ni, hi, "s", 4)
        emit("        }", 1)
    else:
        for ni, hi in product(range(un), range(uh)):
            emit("for (int s = s_lo; s <= s_hi; s += 2) {", 3)
            emit_input_macs(ni, hi, "s", 4)
            emit("if (s < s_hi) {", 4)
            # The next tap shifts the loaded strip by one and appends its new last element.
            emit_input_macs(ni, hi, "s + 1", 5, slide=True)
            emit("}", 4)
            emit("}", 3)
        emit("    }", 1)
    lines.append("")

    for (ni, ki, hi), reg in registers.items():
        output = f"O[{index('n', ni)}][{index('k', ki)}][{index('h', hi)}][w]"
        emit(f'asm volatile("vse32.v v{reg}, (%0)" :: "r"(&{output}) : "memory");', 1)

    emit("avl -= vl;", 1)
    emit("}")


def emit_blocks(lines, indent, factors, lmul, reduction_lines, loads_only, shape=()):
    axis = len(shape)
    if axis == len(AXES):
        emit_strip(lines, indent, shape, lmul, reduction_lines, loads_only)
        return

    variable, base, extent = AXES[axis]
    factor = factors[axis]
    tail = extent % factor
    end = str(extent - tail) if base == "0" else index(base, extent - tail)
    pad = "    " * indent

    lines.append(f"{pad}for (int {variable} = {base}; {variable} < {end}; {variable} += {factor}) {{")
    emit_blocks(lines, indent + 1, factors, lmul, reduction_lines, loads_only, shape + (factor,))
    lines.append(f"{pad}}}")
    if tail:
        lines.extend(("", f"{pad}{{", f"{pad}    const int {variable} = {end};"))
        emit_blocks(lines, indent + 1, factors, lmul, reduction_lines, loads_only, shape + (tail,))
        lines.append(f"{pad}}}")


def schedule(source):
    """Keep the original bias pass and the skewed tile and reduction bounds."""
    bias_end = source.index("    for (int k_tile = 0; k_tile < 4; ++k_tile)")
    tiles_end = source.index("                    for (int n = 0;", bias_end)
    reduction_start = source.index("                                    for (int c = c_lo;", tiles_end)
    reduction_end = source.index("                                                asm volatile(", reduction_start)
    bias = source[:bias_end].rstrip()
    tiles = source[bias_end:tiles_end].rstrip()
    reduction_lines = dedent(source[reduction_start:reduction_end]).rstrip().splitlines()
    tap_loop = next(i for i, line in enumerate(reduction_lines) if line.lstrip().startswith("for (int t14"))
    lower = reduction_lines[tap_loop].split("t14 = ", 1)[1].split(";", 1)[0]
    upper = reduction_lines[tap_loop + 1].split("t14 <= ", 1)[1].split(";", 1)[0]
    slide_lines = reduction_lines[:tap_loop - 1] + [
        reduction_lines[tap_loop - 1] + " {",
        "        const int r = t13 - 2 * c;",
        f"        const int s_lo = {lower} - 2 * c - 2 * t13;",
        f"        const int s_hi = {upper} - 2 * c - 2 * t13;",
    ]
    return bias, tiles, reduction_lines, slide_lines


def generate(parts, factors, lmul, loads_only=False):
    bias, tiles, load_lines, slide_lines = parts
    un, uk, uh = factors
    registers = register_count(factors, lmul)
    lines = [
        "/* Generated from simple.c by generate_unrolls.py.",
        f" * LMUL={lmul}, un={un}, uk={uk}, uh={uh}, peak vector registers={registers}.",
        " * Input schedule: " + ("loads only." if loads_only else "alternating loads and in-place slides."),
        " * Each strip keeps the output block live across a Pluto reduction tile.",
        " */",
        bias.replace("e32, m4,", f"e32, m{lmul},").replace(clobbers(0, 4), clobbers(0, lmul)),
        "",
        tiles,
    ]
    emit_blocks(lines, 5, factors, lmul, load_lines if loads_only else slide_lines, loads_only)
    return "\n".join(lines + ["                }", "}", ""])


def update_measurements(path, variants):
    with path.open(newline="") as stream:
        reader = csv.DictReader(stream)
        rows = list(reader)
        columns = list(reader.fieldnames)

    metadata = ("un", "uk", "uh", "vector_registers", "input_schedule")
    for name in metadata:
        if name not in columns:
            columns.append(name)

    existing = {row["source"] for row in rows}
    for row in rows:
        variant = variants.get(row["source"])
        if variant:
            row.update({name: variant[name] for name in metadata})
    rows.extend(variant for source, variant in variants.items() if source not in existing)

    with path.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=columns, lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--loads-only", action="store_true", help="generate separately named comparison kernels")
    args = parser.parse_args()
    parts = schedule((CELL / "simple.c").read_text())
    output = CELL / "rvv"
    output.mkdir(exist_ok=True)
    variants = {}
    for lmul in LMULS:
        if not useful_lmul(lmul):
            continue
        for factors in maximal_blocks(lmul):
            un, uk, uh = factors
            name = f"m{lmul}_un{un}_uk{uk}_uh{uh}"
            if args.loads_only:
                name += "_loads_only"
            path = output / f"{name}.c"
            path.write_text(generate(parts, factors, lmul, args.loads_only))
            source = path.relative_to(CELL).as_posix()
            variants[source] = dict(
                layer="conv2_2", op="fwd", layout="NCHW", batch=32,
                variant=name, lmul=lmul, source=source, fpga_status="NOT_RUN",
                un=un, uk=uk, uh=uh, vector_registers=register_count(factors, lmul),
                input_schedule="loads_only" if args.loads_only else "load_slide",
            )
    update_measurements(CELL / "measurements.csv", variants)
    print(f"Generated {len(variants)} maximal register blocks")


if __name__ == "__main__":
    main()

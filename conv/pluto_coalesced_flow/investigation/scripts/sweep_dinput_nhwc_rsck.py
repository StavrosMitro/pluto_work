#!/usr/bin/env python3
"""Compare adjacent coalescings of the rotated RSCK dInput with pluto_flow flags."""

from concurrent.futures import ThreadPoolExecutor
import csv
from itertools import product
from math import prod
from pathlib import Path
import re
import shlex
import shutil
import subprocess

ARCHIVE = Path(__file__).resolve().parents[1]
LAYER = ARCHIVE.parent / "minivggnet/conv2_2"
CELL = Path("dInput/NHWC")
OLD_CELL = ARCHIVE.parents[1] / "pluto_flow/minivggnet/conv2_2" / CELL
DOMAIN = dict(n=32, h=16, w=16, c=64, r=3, s=3, k=64)


def partitions(axes):
    for boundaries in product((False, True), repeat=len(axes) - 1):
        groups = [axes[0]]
        for cut, axis in zip(boundaries, axes[1:]):
            if cut:
                groups.append(axis)
            else:
                groups[-1] += axis
        yield groups


def loop_axes(groups, merged):
    names = iter(merged)
    loops, indices = {}, {}
    for group in groups:
        loop = group if len(group) == 1 else next(names)
        loops[loop] = prod(DOMAIN[axis] for axis in group)
        for i, axis in enumerate(group):
            stride = prod(DOMAIN[a] for a in group[i + 1:])
            expr = f"{loop} / {stride}" if stride > 1 else loop
            if i:
                expr += f" % {DOMAIN[axis]}"
            indices[axis] = expr
    return loops, indices


def body(loops, statement):
    text = ""
    for i, (axis, extent) in enumerate(loops.items(), 1):
        text += "    " * i + f"for (int {axis} = 0; {axis} < {extent}; ++{axis})\n"
    indent = "    " * (1 + len(loops))
    return text + "".join(indent + line + "\n" for line in statement)


def source(out, red):
    output_loops, output = loop_axes(out, "px")
    reduction_loops, reduction = loop_axes(red, "qu")
    n, h, w, c = (output[axis] for axis in "nhwc")
    r, s, k = (reduction[axis] for axis in "rsk")
    shape = "".join(f"[{size}]" for size in output_loops.values())
    dest = "dI" + "".join(f"[{axis}]" for axis in output_loops)
    prefix = (LAYER / CELL / "scalar.c").read_text().split("#pragma scop", 1)[0]
    prefix = re.sub(r"^float dI.*;$", f"float dI{shape};", prefix, flags=re.MULTILINE)
    init = body(output_loops, (f"{dest} = 0;",))
    conv = body({**output_loops, **reduction_loops},
                (f"{dest} += dO[{n}][{h} + {r}][{w} + {s}][{k}]",
                 f"           * W_rot[{r}][{s}][{c}][{k}];"))
    return prefix + "#pragma scop\n" + init + "\n" + conv + "#pragma endscop\n}\n"


def mac_has_pragma(text):
    lines = text.splitlines()
    for i, line in enumerate(lines):
        if line.lstrip().startswith("dI[") and "+=" in line:
            loop = next(j for j in reversed(range(i)) if lines[j].lstrip().startswith("for "))
            return "#pragma vector always" in lines[loop - 1]
    return False


def run(case):
    out, red = case
    name = "_".join(out) + "__" + "_".join(red)
    group = ARCHIVE / "trials/dinput_nhwc_rsck_coalescings" / name
    work = group / CELL
    work.mkdir(parents=True, exist_ok=True)
    for header in LAYER.glob("*.h"):
        shutil.copyfile(header, group / header.name)
    (work / "scalar.c").write_text(source(out, red))
    flags = shlex.split((OLD_CELL / "pluto_command.txt").read_text().replace("\\\n", " "))
    proc = subprocess.run(flags, cwd=work, stdout=subprocess.PIPE,
                          stderr=subprocess.STDOUT, text=True, timeout=120)
    output = proc.stdout
    (work / "pluto.log.txt").write_text(output)
    emitted = (work / "tiled.c").is_file()
    code = (work / "tiled.c").read_text() if emitted else ""
    schedules = [line.partition(": ")[2] for line in output.splitlines() if line.startswith("T(S2):")]
    tiled = schedules[1] if len(schedules) >= 2 else ""
    final = schedules[-1] if schedules else ""
    archive_path = work.relative_to(ARCHIVE).as_posix()
    row = (name, proc.returncode, mac_has_pragma(code), tiled, final, archive_path)
    command_row = ("dinput_nhwc_rsck_coalescings", archive_path, str(work),
                   "tiled.c" if emitted else "", proc.returncode, "", "recorded", shlex.join(flags))
    print(*row[:5], flush=True)
    return row, command_row


if __name__ == "__main__":
    with ThreadPoolExecutor(max_workers=4) as pool:
        results = list(pool.map(run, product(partitions("nhwc"), partitions("rsk"))))
    with (ARCHIVE / "dinput_nhwc_rsck_coalescings.tsv").open("w") as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow(("coalescing", "pluto_exit", "mac_vector_pragma", "tiled_schedule",
                         "final_schedule", "archive_cwd"))
        writer.writerows(row for row, _ in results)
    with (ARCHIVE / "commands.tsv").open("a") as stream:
        csv.writer(stream, delimiter="\t", lineterminator="\n").writerows(command for _, command in results)

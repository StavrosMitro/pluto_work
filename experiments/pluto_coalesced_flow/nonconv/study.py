#!/usr/bin/env python3
"""Reproduce the MiniVGGNet non-convolution Pluto coalescing study."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import csv
import hashlib
import json
import math
from pathlib import Path
import re
import resource
import shlex
import shutil
import subprocess


ROOT = Path(__file__).resolve().parents[3]
LIMIT = 2 << 20
FLAGS = ("--pet --tile --determine-tile-size --cache-size=2097152 --data-element-size=4 "
         "--coeff-bound=2048 --maxfuse --intratileopt --prevector --noparallel "
         "--nodiamond-tile --nounrolljam").split()


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def original(family):
    return ROOT / family / "pluto_flow/minivggnet"


def flow(family):
    return ROOT / family / "pluto_coalesced_flow"


def pool_cases(width, channels, layout):
    if layout == "NCHW":
        axes = (("n", 32), ("c", channels), ("out_y", width), ("out_x", width))
        groups = {"nc": ("n", "c"), "ncy": ("n", "c", "out_y")}
    else:
        axes = (("n", 32), ("out_y", width), ("out_x", width), ("c", channels))
        groups = {"ny": ("n", "out_y"), "yx": ("out_y", "out_x"), "nyx": ("n", "out_y", "out_x")}
    return axes, groups


def pool_coalescing(source, axes, members):
    prefix, body = source.split("#pragma scop\n")
    body, suffix = body.split("#pragma endscop")
    prefix = prefix.replace("    int n, c, out_y, out_x;\n", "")
    lines = body.splitlines()
    loops = [i for i, line in enumerate(lines) if re.search(r"\bfor\s*\(", line)]
    if len(loops) != len(axes) or any(line.strip() != "}" for line in lines[-len(axes):]):
        raise ValueError("unexpected MaxPool loop nest")
    statements = "\n".join(lines[loops[-1] + 1:-len(axes)])
    names = [name for name, _ in axes]
    start = names.index(members[0])
    stop = start + len(members)
    if tuple(names[start:stop]) != members:
        raise ValueError(f"group must be adjacent: {members}")
    extents = [extent for _, extent in axes[start:stop]]
    for i, (name, extent) in enumerate(axes[start:stop]):
        stride = math.prod(extents[i + 1:])
        index = f"p / {stride}" if stride > 1 else "p"
        if i:
            index += f" % {extent}"
        statements = re.sub(rf"\b{name}\b", f"({index})", statements)
    tiled_axes = (*axes[:start], ("p", math.prod(extents)), *axes[stop:])
    loop = "".join(f"    for (int {name} = 0; {name} < {extent}; ++{name}) {{\n" for name, extent in tiled_axes)
    return (prefix + "#pragma scop\n" + loop + statements + "\n" +
            "    }\n" * len(tiled_axes) + "#pragma endscop" + suffix), tiled_axes


def bn_coalescing(source, layout):
    if layout == "NHWC":
        source = source.replace("[restrict N][S][C]", "[restrict M][C]").replace("[n][s][c]", "[p][c]")
    else:
        source = source.replace("[n][c][s]", "[p / S][c][p % S]")
    source, loops = re.subn(r"for \(int n = 0; n < N; \+\+n\)\s*for \(int s = 0; s < S; \+\+s\)",
                            "for (int p = 0; p < M; ++p)", source)
    if loops not in (2, 3):
        raise ValueError("unexpected BatchNorm loop nest")
    return source.replace("n == 0 && s == 0", "p == 0").replace("n == N - 1 && s == S - 1", "p == M - 1")


def fc_block(source, width, outputs):
    prefix, body = source.split("#pragma scop")
    body, suffix = body.split("#pragma endscop")
    body, count = re.subn(rf"int k = 0; k < {outputs};",
                         f"int k = {width} * kb; k < {width} * kb + {width};", body)
    if count not in (2, 3) or outputs % width:
        raise ValueError("unexpected FC output loops")
    return (prefix + f"    for (int kb = 0; kb < {outputs // width}; ++kb) {{\n#pragma scop" +
            body + "#pragma endscop\n    }" + suffix)


def fc_join(source, outputs):
    init = rf"for \(int n = 0; n < 32; \+\+n\)\s*for \(int k = 0; k < {outputs}; \+\+k\)"
    mac = rf"for \(int n = 0; n < 32; \+\+n\)\s*for \(int c = 0; c < \d+; \+\+c\)\s*for \(int k = 0; k < {outputs}; \+\+k\)"
    column = f"for (int p = 0; p < {32 * outputs}; ++p)"
    source = re.sub(init, column, source)
    source = re.sub(mac, lambda match: column + "\n        " + match[0].splitlines()[1].strip(), source)
    return source.replace("[n]", f"[p / {outputs}]").replace("[k]", f"[p % {outputs}]")


def parse_schedule(log):
    phases = {}
    headers = list(re.finditer(r"^\[Pluto\] (After tiling:|After intra-tile optimize|After pre-vectorization)\s*$",
                               log, re.M))
    for i, match in enumerate(headers):
        end = headers[i + 1].start() if i + 1 < len(headers) else len(log)
        name = match[1].removesuffix(":")
        statements = dict(re.findall(r"^T\((S\d+)\): \(([^\n]+)\)$", log[match.end():end], re.M))
        if statements:
            phases[name] = {statement: band.split(", ") for statement, band in statements.items()}
    return phases


def run_trial(pluto, family, cell, name, source, flags):
    trial = flow(family) / "investigation/trials" / name / cell
    trial.mkdir(parents=True, exist_ok=True)
    for filename in ("tiled.c", "tiled.pluto.cloog", "schedule.json"):
        (trial / filename).unlink(missing_ok=True)
    (trial / "scalar.c").write_text(source)
    command = [str(pluto), "scalar.c", *flags, "-o", "tiled.c"]
    (trial / "pluto_command.txt").write_text(shlex.join(command) + "\n")
    result = subprocess.run(command, cwd=trial, text=True, stdout=subprocess.PIPE,
                            stderr=subprocess.STDOUT, timeout=90)
    (trial / "pluto.log").write_text(result.stdout)
    phases = parse_schedule(result.stdout)
    if result.returncode == 0 and not phases.get("After tiling"):
        raise ValueError(f"no tiled schedule in {trial}")
    if phases:
        (trial / "schedule.json").write_text(json.dumps(phases, indent=2) + "\n")
    return result.returncode, trial, phases


def fc_metrics(cell, phases, block=0):
    layer, op, layout = cell.split("/")
    channels, outputs = (4096, 512) if layer == "fc1" else (512, 100)
    row, col, red, nr, nc, terms = {
        "fwd": ("n", "k", "c", 32, outputs, channels),
        "fwd_fused_fc_relu": ("n", "k", "c", 32, outputs, channels),
        "dWeights": ("c", "k", "n", channels, outputs, 32),
        "dInput": ("c", "n", "k", channels, 32, outputs) if layout == "NC_transposed"
                  else ("n", "c", "k", 32, channels, outputs),
    }[op]
    band = phases["After tiling"]["S2"]
    widths = [term.split("/") for term in band if re.fullmatch(r"[a-z]/\d+", term)]
    nominal = {axis: int(width) for axis, width in widths}
    if list(nominal) != [row, col, red]:
        raise ValueError(f"{cell}: unexpected FC band {band}")
    tile = (min(nr, nominal[row]), min(block or nc, nominal[col]), min(terms, nominal[red]))
    a, b, q = tile
    footprint = 4 * (a*q + b*q + a*b)
    return dict(passes=math.ceil(terms/q), footprint_bytes=footprint,
                output_tiles=math.ceil(nr/a)*math.ceil(nc/b), active_tile=list(zip((row, col, red), tile)))


def pool_metrics(axes, phases):
    statements = phases["After tiling"]
    depth = len(axes)
    bands = {tuple(band[:2*depth]) for band in statements.values()}
    if len(bands) != 1:
        raise ValueError("MaxPool split the window statements into separate bands")
    band = next(iter(bands))
    if list(band[depth:]) != [name for name, _ in axes]:
        raise ValueError(f"unexpected MaxPool point order: {band}")
    widths = []
    for (axis, extent), token in zip(axes, band[:depth]):
        numerator, width = token.split("/")
        if numerator != axis[:4]:
            raise ValueError(f"unexpected MaxPool tile {token} for {axis}")
        widths.append(min(extent, int(width)))
    return dict(passes=1, footprint_bytes=24*math.prod(widths),
                output_tiles=math.prod(math.ceil(extent/width) for (_, extent), width in zip(axes, widths)),
                active_tile=list(zip((name for name, _ in axes), widths)))


def relu_source(layer, direction, layout, coalesced):
    shape = {"relu1_relu2": (32, 1024), "relu3_relu4": (64, 256), "relu5": (512, 1)}
    channels, spatial = shape[layer]
    count = 32 * channels * spatial
    params = f"const float x[restrict {count}], float y[restrict {count}]"
    if direction == "bwd":
        params += f", const float dy[restrict {count}]"
    if coalesced:
        axes, offset = (("p", count),), "p"
    elif layout == "NCHW":
        axes, offset = (("n", 32), ("c", channels), ("s", spatial)), f"(n * {channels} + c) * {spatial} + s"
    elif layout == "NHWC":
        axes, offset = (("n", 32), ("s", spatial), ("c", channels)), f"(n * {spatial} + s) * {channels} + c"
    else:
        axes, offset = (("n", 32), ("c", channels)), f"n * {channels} + c"
    address = f"y[{offset}]"
    value = f"{'x' if direction == 'fwd' else 'dy'}[{offset}]"
    lines = [f"void kernel({params})", "{", "#pragma scop"]
    for i, (name, extent) in enumerate(axes, 1):
        lines.append("    " * i + f"for (int {name} = 0; {name} < {extent}; ++{name})")
    lines.append("    " * (1 + len(axes)) + f"{address} = x[{offset}] > 0.0f ? {value} : 0.0f;")
    return "\n".join([*lines, "#pragma endscop", "}", ""]), count


def cases():
    for family in ("fc", "operators"):
        for path in sorted(original(family).glob("*/*/*/scalar.c")):
            cell = str(path.parent.relative_to(original(family)))
            layer, op, layout = cell.split("/")
            if layer == "pool2" and "_to_" in layout:
                continue
            flags = shlex.split((path.parent / "pluto_command.txt").read_text())[2:-2]
            source = path.read_text()
            if family == "fc":
                yield family, cell, "baseline", source, flags, {}
                if op.startswith("fwd"):
                    outputs = 512 if layer == "fc1" else 100
                    yield family, cell, "nk", fc_join(source, outputs), flags, {}
                    if layer == "fc1":
                        for width in (32, 64, 128):
                            for mib in (2, 9):
                                trial_flags = [f"--cache-size={mib << 20}" if flag.startswith("--cache-size=")
                                               else flag for flag in flags]
                                yield family, cell, f"k{width}_cache{mib}", fc_block(source, width, outputs), trial_flags, {
                                    "k_block": width, "model_mib": mib}
            elif layer.startswith("pool"):
                width, channels = (16, 32) if layer == "pool1" else (8, 64)
                axes, groups = pool_cases(width, channels, layout)
                yield family, cell, "baseline", source, flags, {"axes": axes}
                for name, members in groups.items():
                    scalar, active = pool_coalescing(source, axes, members)
                    yield family, cell, name, scalar, flags, {"axes": active}
            else:
                yield family, cell, "baseline", source, flags, {}
                if layout != "NC":
                    yield family, cell, "ns", bn_coalescing(source, layout), flags, {}
    for layer in ("relu1_relu2", "relu3_relu4", "relu5"):
        for op in ("fwd", "bwd"):
            for layout in ("NC",) if layer == "relu5" else ("NCHW", "NHWC"):
                for name in ("baseline", "flat"):
                    scalar, count = relu_source(layer, op, layout, name == "flat")
                    yield "operators", f"{layer}/{op}/{layout}", name, scalar, FLAGS, {"elements": count}


def study_case(pluto, args):
    family, cell, variant, source, flags, meta = args
    status, trial, phases = run_trial(pluto, family, cell, variant, source, flags)
    row = dict(cell=cell, variant=variant, status=status, trial=str(trial.relative_to(flow(family))), **meta)
    if not status:
        if family == "fc" and variant != "nk":
            row.update(fc_metrics(cell, phases, meta.get("k_block", 0)))
        elif cell.startswith("pool"):
            row.update(pool_metrics(meta["axes"], phases))
        elif cell.startswith("bn") and variant == "ns":
            bands = phases["After tiling"].values()
            p_width, = {int(axis[2:]) for band in bands for axis in band if axis.startswith("p/")}
            if any(not band[0] == "c/32" for band in bands):
                raise ValueError(f"{cell}: missing outer channel tile")
            row["sample_width"] = p_width
        elif cell.startswith("relu") and variant == "flat":
            band = phases["After tiling"]["S1"]
            if not (len(band) == 2 and band[0].startswith("p/") and band[1] == "p"):
                raise ValueError(f"{cell}: unsupported pointwise band {band}")
            row["width"] = int(band[0][2:])
    return family, row


def eligible(family, row):
    cell, variant = row["cell"], row["variant"]
    if row["status"]:
        return False
    if family == "fc":
        return (variant != "nk" and not cell.endswith("/W_strided") and row["footprint_bytes"] <= LIMIT)
    if cell.startswith("pool"):
        return row["footprint_bytes"] <= LIMIT
    if cell.startswith("relu"):
        return variant == "flat"
    return variant == ("ns" if cell.endswith("/NHWC") else "baseline")


def write_selection(family, rows):
    order = {"yx": 0, "ny": 1, "nc": 2, "baseline": 3}
    selections = {}
    for cell in sorted({row["cell"] for row in rows}):
        choices = [row for row in rows if row["cell"] == cell and eligible(family, row)]
        if not choices:
            if cell.endswith("/W_strided"):
                continue
            raise ValueError(f"{cell}: no supported schedule")
        chosen = min(choices, key=lambda row: (row.get("passes", 1), row.get("output_tiles", 1),
                     order.get(row["variant"], 4) if family == "operators" else row.get("model_mib", 2),
                     row.get("footprint_bytes", 0), row["variant"]))
        trial = flow(family) / chosen["trial"]
        selections[cell] = dict(chosen, hashes={name: digest(trial / name)
                                                for name in ("scalar.c", "tiled.c", "schedule.json")})
    study = flow(family) / "investigation"
    (study / "selected.json").write_text(json.dumps(selections, indent=2) + "\n")
    fields = list(dict.fromkeys(key for row in rows for key in row))
    with (study / "trials.tsv").open("w") as stream:
        writer = csv.DictWriter(stream, fieldnames=fields, delimiter="\t", lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)
    return selections


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pluto", type=Path, default=Path.home() / "pluto/polycc")
    parser.add_argument("--jobs", type=int, default=8)
    args = parser.parse_args()
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    groups = {"fc": [], "operators": []}
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        for family, row in pool.map(lambda case: study_case(args.pluto.resolve(), case), cases()):
            groups[family].append(row)
    for family, rows in groups.items():
        selected = write_selection(family, rows)
        print(f"{family}: {len(rows)} trials, {len(selected)} selected schedules")


if __name__ == "__main__":
    main()

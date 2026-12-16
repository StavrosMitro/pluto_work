#!/usr/bin/env python3
"""Change 4 of the v2 flow: horizontal dWeights with k as the fastest digit of the coalesced output index p.

    python3 -B kfast_dweights.py [--layer conv2_1] [--apply]

v1 coalesces p = C*k + c (conv1_2: p = 3*(C*k + c) + r), so a p tile of Pluto holds consecutive c of one k and every
register block has uk = 1. Here p = K*c + k (conv1_2: p = K*(3*c + r) + k): consecutive p are consecutive k of the
same input row, so the RVV blocks can reuse one input vector for uk gradients. The dW array and its memory order
(KCRS, as [K*C][9] or [3*K*C][3]) do not change: only the loop order of p and the index expressions change, so the
harness, the reference and the output check are the ones of v1.

Same stock Pluto command as the v1 cell (pluto_command.txt). A trial is accepted only if Pluto keeps one reduction
pass per output tile and the MAC tile footprint (distinct bytes of dW, I and dO of one p tile over the whole
reduction) is <= 2 MiB. --apply copies an accepted trial into the cell (scalar.c, pluto.log, tiled.c,
tiled.pluto.cloog, schedule.json) and records it in investigation/schedule_changes.tsv and selected_schedules.json.
"""

import argparse
import csv
import hashlib
import json
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory

FLOW = Path(__file__).resolve().parents[2]
INVESTIGATION = FLOW / "investigation"
LIMIT = 2 * 1024 * 1024
LAYERS = {"conv2_2": (64, 64, 16), "conv2_1": (32, 64, 16), "conv1_2": (32, 32, 32)}
CELLS = ("dWeights_reduction_NCHW", "dWeights_reduction_flat")


def kfast_source(text, layer, cell):
    """Rewrite the MAC of the v1 scalar.c for p = K*c + k (or K*(3c + r) + k)."""
    C, K, H = LAYERS[layer]
    lines = text.splitlines()
    index = next(i for i, line in enumerate(lines) if "dW[p][" in line and "+=" in line)
    mac = lines[index]
    if "dW[p][x]" in mac:                       # p = C*k + c, x = 3*r + s
        old = {f"(p % {C})": f"(p / {K})", f"(p / {C})": f"(p % {K})"}
        target = f"dW[(p % {K}) * {C} + p / {K}][x]"
        lhs = "dW[p][x]"
    elif "dW[p][s]" in mac:                     # p = 3*(C*k + c) + r, x = s
        old = {f"(p / 3 % {C})": f"(p / {3 * K})", f"(p % 3)": f"(p / {K} % 3)", f"(p / {3 * C})": f"(p % {K})"}
        target = f"dW[3 * ((p % {K}) * {C} + p / {3 * K}) + p / {K} % 3][s]"
        lhs = "dW[p][s]"
    else:
        raise ValueError(f"{layer} {cell}: unknown coalesced dW access")
    head, rhs = mac.split(" += ", 1)
    for before, after in old.items():
        if rhs.count(before) != 1:
            raise ValueError(f"{layer} {cell}: expected one {before} in {rhs}")
    # replace simultaneously (the new expressions contain p / K, which must not be rewritten again)
    pattern = re.compile("|".join(re.escape(key) for key in old))
    rhs = pattern.sub(lambda match: old[match[0]], rhs)
    lines[index] = head.replace(lhs, target) + " += " + rhs
    source = "\n".join(lines) + "\n"
    note = (f"/* v2 change 4: p = {K} * c + k (k fastest); dW keeps the KCRS memory order of v1. */\n"
            if lhs == "dW[p][x]" else
            f"/* v2 change 4: p = {K} * (3 * c + r) + k (k fastest); dW keeps the KCRS memory order of v1. */\n")
    return source.replace("void dWeights_", note + "void dWeights_", 1)


def phases(log):
    out, phase = {}, "affine"
    for line in log.splitlines():
        if line.startswith("[Pluto] After "):
            phase = line.removeprefix("[Pluto] ").removesuffix(":")
        match = re.fullmatch(r"T\((S\d+)\): \((.*)\)", line)
        if match:
            out.setdefault(phase, {})[match[1]] = match[2].split(", ")
    if "After tiling" not in out:
        raise ValueError("no After tiling schedule in pluto.log")
    return out


def term_tiles(term, extents):
    """Number of tiles of one tile coordinate expr/width over the box of extents (non-negative coefficients)."""
    expr, width = term.rsplit("/", 1)
    expr = expr.strip("()")
    top = 0
    for part in re.findall(r"[+-]?[^+-]+", expr):
        match = re.fullmatch(r"([+-]?)([0-9]*)([a-z])", part)
        if not match or match[1] == "-":
            raise ValueError(f"unsupported tile term {term}")
        top += int(match[2] or 1) * (extents[match[3]] - 1)
    return top // int(width) + 1


def analyse(layer, cell, band):
    C, K, H = LAYERS[layer]
    pad = H + 2
    flat = cell.endswith("flat")
    grouped_r = band[1].startswith("s/")       # p = K*(3c + r) + k, x = s
    P = K * C * (3 if grouped_r else 1)
    extents = {"p": P, "x": 9, "s": 3, "n": 32, "h": H, "w": H, "t": pad * H}
    tiles = [term for term in band if "/" in term]
    p_width = int(re.fullmatch(r"p/(\d+)", tiles[0])[1])
    reduction_tiles = 1
    for term in tiles[2:]:
        reduction_tiles *= term_tiles(term, extents)
    worst = 0
    for start in range(0, P, p_width):
        ps = range(start, min(start + p_width, P))
        ks = {p % K for p in ps}
        cs = {p // (3 * K) if grouped_r else p // K for p in ps}
        plane = 32 * (pad * pad + 2 if flat else pad * pad)
        gradient = 32 * (pad * H if flat else H * H)
        taps = 3 if grouped_r else 9
        worst = max(worst, 4 * (len(ps) * taps + len(cs) * plane + len(ks) * gradient))
    return p_width, reduction_tiles, worst


def run_trial(layer, cell, directory):
    source_cell = FLOW / "minivggnet" / layer / cell
    directory.mkdir(parents=True, exist_ok=True)
    scalar = kfast_source((source_cell / "scalar.c").read_text(), layer, cell)
    (directory / "scalar.c").write_text(scalar)
    shutil.copyfile(source_cell / "pluto_command.txt", directory / "pluto_command.txt")
    command = shlex.split((source_cell / "pluto_command.txt").read_text())
    with TemporaryDirectory(prefix=f"kfast-{layer}-") as work:
        root = Path(work)
        for header in (FLOW / "minivggnet" / layer).glob("*.h"):
            (root / header.name).symlink_to(header)
        target = root / "cell"
        target.mkdir()
        shutil.copyfile(directory / "scalar.c", target / "scalar.c")
        process = subprocess.run(command, cwd=target, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                 text=True, timeout=600)
        (directory / "pluto.log").write_text(process.stdout)
        if process.returncode:
            raise RuntimeError(f"{layer} {cell}: Pluto exit {process.returncode}")
        for name in ("tiled.c", "tiled.pluto.cloog"):
            shutil.copyfile(target / name, directory / name)
    schedule = phases((directory / "pluto.log").read_text())
    (directory / "schedule.json").write_text(json.dumps(schedule, indent=2) + "\n")
    band = schedule["After tiling"]["S1"]
    p_width, passes, footprint = analyse(layer, cell, band)
    return dict(layer=layer, cell=cell, schedule=", ".join(band), p_tile=p_width, reduction_passes=passes,
                footprint_bytes=footprint, fits_2MiB=footprint <= LIMIT,
                accepted=passes == 1 and footprint <= LIMIT)


def apply(result, directory):
    layer, cell = result["layer"], result["cell"]
    target = FLOW / "minivggnet" / layer / cell
    for name in ("scalar.c", "pluto.log", "tiled.c", "tiled.pluto.cloog", "schedule.json"):
        shutil.copyfile(directory / name, target / name)
    selected = INVESTIGATION / "selected_schedules.json"
    data = json.loads(selected.read_text())
    entry = data[layer][cell]
    entry["source"] = str((directory / "pluto.log").relative_to(FLOW))
    entry["tiled_c"] = str((directory / "tiled.c").relative_to(FLOW))
    entry["phases"] = json.loads((directory / "schedule.json").read_text())
    entry["tiled_sha256"] = hashlib.sha256((directory / "tiled.c").read_bytes()).hexdigest()
    entry["v2_change"] = "change 4: k fastest in p (kfast_dweights.py)"
    selected.write_text(json.dumps(data, indent=2) + "\n")
    changes = INVESTIGATION / "schedule_changes.tsv"
    rows = list(csv.reader(changes.open(), delimiter="\t")) if changes.exists() else []
    header = rows[0] if rows else ["layer", "cell", "reason"]
    rows = [header] + [row for row in rows[1:] if row[:2] != [layer, cell]]
    rows.append([layer, cell, f"change 4: p with k fastest (uk>1); Pluto {result['schedule']}; "
                              f"1 reduction pass, MAC tile {result['footprint_bytes']} B"])
    with changes.open("w", newline="") as stream:
        csv.writer(stream, delimiter="\t", lineterminator="\n").writerows(rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--layer", action="append", choices=LAYERS)
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()
    results = []
    for layer in args.layer or LAYERS:
        for cell in CELLS:
            directory = INVESTIGATION / "trials" / f"{layer}_kfast" / cell
            result = run_trial(layer, cell, directory)
            results.append(result)
            print("\t".join(str(result[key]) for key in result), flush=True)
            if args.apply and result["accepted"]:
                apply(result, directory)
    out = INVESTIGATION / "kfast_dweights.tsv"
    with out.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=list(results[0]), delimiter="\t", lineterminator="\n")
        writer.writeheader()
        writer.writerows(results)


if __name__ == "__main__":
    sys.exit(main())

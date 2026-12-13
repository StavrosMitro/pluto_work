#!/usr/bin/env python3
"""Freeze the Pluto schedules of the 41 active selections as the reference of generate_unrolls.py.

    python3 investigation/scripts/freeze_schedules.py [--check]

For every cell of investigation/selected_<layer>.tsv the reference is the schedule that Pluto printed in the archived
selection trial (pluto.log.txt next to the archived tiled.c). Four conv2_2 cells come from older studies that kept no
Pluto log (fwd/NCHW, fwd/NHWC, dInput/NCHW, fwd_fused_conv_relu/NHWC). For them the reference is the log of the
recorded command rerun in the cell (generate_tiled.py), accepted only when that rerun wrote a tiled.c byte-identical
to the archived one. Writes investigation/selected_schedules.json. --check only compares it with the active
schedule.json files.
"""

import argparse
import csv
import hashlib
import json
from pathlib import Path
import re
import sys

INVESTIGATION = Path(__file__).resolve().parents[1]
FLOW = INVESTIGATION.parent
LAYERS = ("conv2_2", "conv2_1", "conv1_2", "conv1_1")
OUTPUT = INVESTIGATION / "selected_schedules.json"


def schedule(log):
    """Same parser as minivggnet/<layer>/generate_tiled.py."""
    phases = {}
    phase = "affine"
    for line in log.splitlines():
        if line.startswith("[Pluto] After "):
            phase = line.removeprefix("[Pluto] ").removesuffix(":")
        match = re.fullmatch(r"T\((S\d+)\): \((.*)\)", line)
        if match:
            phases.setdefault(phase, {})[match[1]] = match[2].split(", ")
    return phases


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def selections(layer):
    with (INVESTIGATION / f"selected_{layer}.tsv").open(newline="") as stream:
        for row in csv.DictReader(stream, delimiter="\t"):
            archived = row.get("archived_tiled_c") or row["selected_tiled_c"]
            yield row["cell"], INVESTIGATION / archived


def freeze():
    reference = {}
    for layer in LAYERS:
        for cell, archived in selections(layer):
            active = FLOW / "minivggnet" / layer / cell
            log = archived.parent / "pluto.log.txt"
            if log.exists():
                source = log
            else:
                if archived.read_bytes() != (active / "tiled.c").read_bytes():
                    raise SystemExit(f"{layer} {cell}: no archived Pluto log and the rerun tiled.c differs")
                source = active / "pluto.log"
            phases = schedule(source.read_text())
            if not phases.get("After tiling"):
                raise SystemExit(f"{layer} {cell}: {source} has no 'After tiling' schedule")
            reference.setdefault(layer, {})[cell] = {
                "source": str(source.relative_to(FLOW)),
                "tiled_c": str(archived.relative_to(FLOW)),
                "tiled_sha256": sha(archived),
                "phases": phases,
            }
    OUTPUT.write_text(json.dumps(reference, indent=1) + "\n")
    print(f"wrote {OUTPUT.relative_to(FLOW)}: " + ", ".join(f"{l} {len(c)}" for l, c in reference.items()))
    return reference


def check(reference):
    bad = 0
    for layer, cells in reference.items():
        for cell, entry in cells.items():
            active = FLOW / "minivggnet" / layer / cell
            phases = json.loads((active / "schedule.json").read_text())
            same_schedule = phases == entry["phases"]
            same_tiled = sha(active / "tiled.c") == entry["tiled_sha256"]
            if not (same_schedule and same_tiled):
                bad += 1
                print(f"DIFF {layer} {cell}: schedule {'ok' if same_schedule else 'differs'}, "
                      f"tiled.c {'ok' if same_tiled else 'differs'}")
    total = sum(len(c) for c in reference.values())
    print(f"{total - bad}/{total} active cells match the frozen schedule and tiled.c")
    return bad


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    options = parser.parse_args()
    reference = json.loads(OUTPUT.read_text()) if options.check else freeze()
    sys.exit(1 if check(reference) else 0)


if __name__ == "__main__":
    main()

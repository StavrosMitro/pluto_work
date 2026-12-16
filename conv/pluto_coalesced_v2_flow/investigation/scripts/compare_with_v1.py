#!/usr/bin/env python3
"""Compare pluto_coalesced_v2_flow with pluto_coalesced_flow (v1), file by file (sha256).

    python3 -B conv/pluto_coalesced_v2_flow/investigation/scripts/compare_with_v1.py [--layer conv2_1] [--list]

Two groups per cell:
- Pluto files (scalar.c, pluto_command.txt, pluto.log, schedule.json, tiled.c, tiled.pluto.cloog): the tiling of v2 is
  the tiling of v1, so they must stay byte-identical. A cell whose schedule changes on purpose is listed in
  investigation/schedule_changes.tsv (layer, cell, reason); everything else that differs is an error (exit 1).
- generated files (simple.c, rvv/*.c): reported as identical / changed / only in v1 / only in v2. Before a board run
  this says which kernels are new; a kernel whose sha256 is the same as in v1 is the code that v1 measured.
measurements.csv is not compared (v1 holds board results, v2 starts NOT_RUN). update/ stays in v1 only.
"""
import argparse
import csv
import hashlib
import sys
from collections import Counter
from pathlib import Path

V2 = Path(__file__).resolve().parents[2]
V1 = V2.parent / "pluto_coalesced_flow"
PLUTO_FILES = ("scalar.c", "pluto_command.txt", "pluto.log", "schedule.json", "tiled.c", "tiled.pluto.cloog")
LAYERS = ("conv2_2", "conv2_1", "conv1_2", "conv1_1")


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def cells(layer_dir):
    return sorted(str(p.parent.relative_to(layer_dir)) for p in layer_dir.glob("**/pluto_command.txt")
                  if "update" not in p.parent.relative_to(layer_dir).parts)


def generated(cell_dir):
    files = [cell_dir / "simple.c"] if (cell_dir / "simple.c").exists() else []
    return {str(p.relative_to(cell_dir)) for p in files + sorted((cell_dir / "rvv").glob("*.c"))}


def allowed_changes():
    path = V2 / "investigation/schedule_changes.tsv"
    if not path.exists():
        return set()
    with path.open(newline="") as stream:
        return {(row["layer"], row["cell"]) for row in csv.DictReader(stream, delimiter="\t")}


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--layer", action="append", choices=LAYERS)
    parser.add_argument("--list", action="store_true", help="print every changed or new generated file")
    options = parser.parse_args()
    allowed = allowed_changes()
    errors = []
    print(f"{'layer':8} {'cell':28} {'pluto':10} {'same':>5} {'changed':>7} {'v1 only':>7} {'v2 only':>7}")
    for layer in options.layer or LAYERS:
        one, two = V1 / "minivggnet" / layer, V2 / "minivggnet" / layer
        for cell in sorted(set(cells(one)) | set(cells(two))):
            a, b = one / cell, two / cell
            if not a.is_dir() or not b.is_dir():
                errors.append(f"{layer} {cell}: cell only in {'v2' if b.is_dir() else 'v1'}")
                continue
            pluto = [name for name in PLUTO_FILES
                     if (a / name).exists() != (b / name).exists()
                     or ((a / name).exists() and sha(a / name) != sha(b / name))]
            if pluto and (layer, cell) not in allowed:
                errors.append(f"{layer} {cell}: Pluto files differ from v1 without an entry in "
                              f"schedule_changes.tsv: {', '.join(pluto)}")
            g1, g2 = generated(a), generated(b)
            state = Counter()
            changed = []
            for name in sorted(g1 | g2):
                if name not in g2:
                    state["v1 only"] += 1
                elif name not in g1:
                    state["v2 only"] += 1
                    changed.append(("new", name))
                elif sha(a / name) == sha(b / name):
                    state["same"] += 1
                else:
                    state["changed"] += 1
                    changed.append(("changed", name))
            label = "same" if not pluto else "changed*" if (layer, cell) in allowed else "DIFFERENT"
            print(f"{layer:8} {cell:28} {label:10} {state['same']:5} {state['changed']:7} {state['v1 only']:7} "
                  f"{state['v2 only']:7}")
            if options.list:
                for kind, name in changed:
                    print(f"    {kind:8} {name}")
    for error in errors:
        print("ERROR", error, file=sys.stderr)
    sys.exit(1 if errors else 0)


if __name__ == "__main__":
    main()

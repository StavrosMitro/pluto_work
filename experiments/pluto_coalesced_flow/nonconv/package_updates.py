#!/usr/bin/env python3
"""Stage the update sources and checksums for the existing coroni worker."""

import argparse
import csv
import json
from pathlib import Path
import shutil

from generate_updates import LAYERS
from study import digest, flow


FILES = ("simple.c", "scalar.c", "tiled.c", "schedule.json", "pluto_command.txt", "harness/check.c")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    plan = []
    for family, layers in LAYERS.items():
        src = flow(family) / "minivggnet"
        dst = args.out / family
        dst.mkdir(exist_ok=True)
        shutil.copy2(src / "update_check.h", dst)
        for layer in layers:
            path = f"{layer}/update/{'NC' if family == 'fc' else 'FLAT'}"
            with (src / path / "measurements.csv").open() as stream:
                row = next(csv.DictReader(stream))
            if row["variant"] != "simple" or row["uv"] != "1":
                raise ValueError(f"{path}: expected the baseline update")
            (dst / path / "harness").mkdir(parents=True, exist_ok=True)
            for name in FILES:
                shutil.copy2(src / path / name, dst / path / name)
            source_paths = [f"{family}/{path}/{name}" for name in FILES] + [f"{family}/update_check.h"]
            hashes = {name: digest(args.out / name) for name in source_paths}
            plan.append(dict(cell=path, family=family, layer=layer, variant="simple", lmul=int(row["lmul"]),
                             source=f"{family}/{path}/simple.c", hashes=hashes))
    (args.out / "sources.json").write_text(json.dumps(plan, indent=2) + "\n")
    print(f"Staged {len(plan)} update kernels")


if __name__ == "__main__":
    main()

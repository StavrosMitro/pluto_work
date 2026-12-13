#!/usr/bin/env python3
"""Stage the selected FC and operator sources and manifests for coroni."""

import argparse
import csv
import json
from pathlib import Path
import shutil

from study import digest, flow


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    records = []
    for family in ("fc", "operators"):
        root = flow(family)
        source = root / "minivggnet"
        selected = json.loads((root / "investigation/selected.json").read_text())
        common = [*sorted(source.glob("*.h"))]
        for cell in selected:
            path = source / cell
            with (path / "measurements.csv").open() as stream:
                variants = list(csv.DictReader(stream))
            metadata = [path / name for name in ("scalar.c", "tiled.c", "schedule.json", "pluto_command.txt", "harness/check.c")]
            loop = [path / row["source"] for row in variants]
            hashes = {}
            for file in (*common, *metadata, *loop):
                relative = Path(family) / file.relative_to(source)
                target = args.out / relative
                target.parent.mkdir(parents=True, exist_ok=True)
                shutil.copy2(file, target)
                hashes[str(relative)] = digest(file)
            for row, file in zip(variants, loop):
                kernel = f"{family}/{file.relative_to(source)}"
                if row["source_sha256"] != hashes[kernel]:
                    raise ValueError(f"{cell}: stale source hash for {row['variant']}")
                names = [str(Path(family) / file.relative_to(source)) for file in (*common, *metadata)]
                records.append(dict(cell=cell, family=family, layer=path.parts[-3], variant=row["variant"],
                                    lmul=int(row["lmul"]), source=kernel, harness=f"{family}/{cell}/harness/check.c",
                                    hashes={name: hashes[name] for name in (*names, kernel)},
                                    maximal_vlens=list(map(int, row["maximal_vlens"].split()))))
    (args.out / "sources.json").write_text(json.dumps(records, indent=2) + "\n")
    print(f"Staged {sum(row['variant'] == 'simple' for row in records)} baselines and "
          f"{sum(row['variant'] != 'simple' for row in records)} unrolls")


if __name__ == "__main__":
    main()

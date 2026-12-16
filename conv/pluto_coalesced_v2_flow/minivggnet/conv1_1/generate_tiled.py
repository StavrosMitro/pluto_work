#!/usr/bin/env python3
"""Run the recorded stock Pluto command in an isolated directory for each cell."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import re
import shlex
import shutil
import subprocess
from tempfile import TemporaryDirectory


ROOT = Path(__file__).resolve().parent
CELLS = tuple(sorted(str(path.parent.relative_to(ROOT)) for path in ROOT.glob("**/pluto_command.txt")))


def schedule(log):
    phases = {}
    phase = "affine"
    for line in log.splitlines():
        if line.startswith("[Pluto] After "):
            phase = line.removeprefix("[Pluto] ").removesuffix(":")
        match = re.fullmatch(r"T\((S\d+)\): \((.*)\)", line)
        if match:
            phases.setdefault(phase, {})[match[1]] = match[2].split(", ")
    if "After tiling" not in phases:
        raise ValueError("the Pluto command must emit the tiled schedule")
    return phases


def generate(cell):
    directory = ROOT / cell
    with TemporaryDirectory(prefix=f"pluto-coalesced-{ROOT.name}-") as work:
        root = Path(work)
        for header in ROOT.glob("*.h"):
            (root / header.name).symlink_to(header)
        target = root / cell
        target.mkdir(parents=True)
        shutil.copyfile(directory / "scalar.c", target / "scalar.c")
        command = shlex.split((directory / "pluto_command.txt").read_text())
        process = subprocess.run(command, cwd=target, stdout=subprocess.PIPE,
                                 stderr=subprocess.STDOUT, text=True, timeout=120)
        (directory / "pluto.log").write_text(process.stdout)
        process.check_returncode()
        phases = schedule(process.stdout)
        for name in ("tiled.c", "tiled.pluto.cloog"):
            shutil.copyfile(target / name, directory / name)
        (directory / "schedule.json").write_text(json.dumps(phases, indent=2) + "\n")
    print(f"{cell}: generated tiled.c", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cell", action="append", choices=CELLS)
    args = parser.parse_args()
    with ThreadPoolExecutor(max_workers=4) as workers:
        list(workers.map(generate, dict.fromkeys(args.cell or CELLS)))


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Spike check + dynamic instruction count of every db variant of fwd/NHWC and dInput/NHWC (rolled and full taps)
at the VLENs of the board bitstreams (1024, 2048). No board.

    python3 -B nhwc_instret.py [--layer conv2_1] [--jobs 8] [--out DIR]

Uses the layer's verify.py (same Spike harness: bitwise for rolled taps, rounding bound for full taps). Spike's
counter is instret, so `total` (padding + kernel) is the number of instructions the kernel retires. The NHWC
kernels are bound by scalar instructions per FMA (memory nhwc-dinput-scalar-bound), so this count chooses the tap
mode of each block shape and the shapes of the board run (make_tasks.py). Output: investigation/nhwc_instret.tsv.
"""

import argparse
from concurrent.futures import ThreadPoolExecutor
import csv
import importlib
from pathlib import Path
import re
import sys
from types import SimpleNamespace

FLOW = Path(__file__).resolve().parents[2]
CELLS = ("fwd/NHWC", "dInput/NHWC")
VLENS = (1024, 2048)


def jobs_for(layer):
    root = FLOW / "minivggnet" / layer
    out = []
    for cell in CELLS:
        path = root / cell / "measurements.csv"
        if not path.exists():
            continue
        for row in csv.DictReader(path.open()):
            if row["variant"] == "simple" or row["schedule"] != "db":
                continue
            vlens = [v for v in VLENS if str(v) in row["maximal_vlens"].split()]
            if vlens:
                out.append((cell, row["source"], row["variant"], vlens))
    return out


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--layer", action="append", choices=("conv2_2", "conv2_1", "conv1_2", "conv1_1"))
    parser.add_argument("--jobs", type=int, default=8)
    parser.add_argument("--out", type=Path, default=Path("/tmp/nhwc_instret"))
    parser.add_argument("--ara", type=Path, default=Path.home() / "ara")
    args = parser.parse_args()
    rows = []
    for layer in args.layer or ("conv2_2", "conv2_1", "conv1_2", "conv1_1"):
        root = FLOW / "minivggnet" / layer
        sys.path.insert(0, str(root))
        for name in [m for m in list(sys.modules) if m in ("verify", "generate_unrolls", "fwd", "fwd.generate_unrolls",
                                                           "generate_scheduled_unrolls", "generate_backward_unrolls")]:
            del sys.modules[name]
        verify = importlib.import_module("verify")
        opts = SimpleNamespace(out=args.out / layer, ara=args.ara, datasets=1, jobs=args.jobs)
        checks = verify.Checks(opts)
        cells = {cell.path: cell for cell in verify.CELLS if cell.path in CELLS}
        checks.build_runtime()
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            list(pool.map(checks.spike_prepare, cells.values()))
            work = [(cells[cell], source, vlens) for cell, source, _, vlens in jobs_for(layer)]

            def done(job):
                cell, source, vlens = job
                logs = [opts.out / cell.path / f"{Path(source).stem}.{vlen}.run.log" for vlen in vlens]
                mtime = (root / cell.path / source).stat().st_mtime
                return all(log.exists() and log.stat().st_mtime > mtime and "CHECK PASS" in log.read_text()
                           for log in logs)

            list(pool.map(checks.spike_check, [job for job in work if not done(job)]))
        for cell, source, vlens in work:
            name = Path(source).stem
            for vlen in vlens:
                log = (opts.out / cell.path / f"{name}.{vlen}.run.log").read_text()
                total = int(re.search(r"\btotal=(\d+)", log)[1])
                kernel = int(re.search(r"\bkernel=(\d+)", log)[1])
                rows.append(dict(layer=layer, cell=cell.path, variant=name, vlen=vlen, check="PASS",
                                 taps="full" if verify.FULL_TAPS in name else "rolled",
                                 instret_total=total, instret_kernel=kernel))
        print(f"{layer}: {len(work)} variants checked on Spike", flush=True)
        sys.path.pop(0)
    target = FLOW / "investigation/nhwc_instret.tsv"
    with target.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=list(rows[0]), delimiter="\t", lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)
    print(f"{len(rows)} rows -> {target}")


if __name__ == "__main__":
    main()

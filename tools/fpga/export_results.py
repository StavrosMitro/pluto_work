#!/usr/bin/env python3
"""Export one completed verified FPGA batch to CSV (all kernel rows).

    python3 fpga/export_results.py fpga/logs/batches/<timestamp>.json

Rejects incomplete batches and result files whose MD5 differs from the batch
record. PASS ranks are separate per bitstream, family and layer, for each of
the two datasets; identical machine code is not merged. Timed-out runs have
their diagnostic file MD5 checked but contribute no kernel rows.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/fpga'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import csv
from collections import defaultdict
import hashlib
import json
from pathlib import Path

from rank import read_result


HERE = _ws.resource(_workspace_root / 'tools/fpga')


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("batch", type=Path)
    ap.add_argument("--output", type=Path, default=_ws.resource(_workspace_root / 'experiments/fpga/results/fpga_cycles.csv'))
    args = ap.parse_args()
    state = json.loads(args.batch.read_text())
    if state.get("error") or not state.get("finished"):
        raise SystemExit("Batch is incomplete or stopped with an error")
    if len(state["runs"]) != len(state["tags"]) * len(state["names"]):
        raise SystemExit("Batch run count is incomplete")
    rows, groups = [], defaultdict(list)
    seen = set()
    for run in state["runs"]:
        if run["binary"] == "nchwc_diag":
            continue
        identity = run["tag"], run["binary"]
        if identity in seen:
            raise SystemExit("Duplicate batch run")
        seen.add(identity)
        path = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results') / ("_".join(identity) + ".txt"))
        if hashlib.md5(path.read_bytes()).hexdigest() != run["result_md5"]:
            raise SystemExit(f"{path.name}: MD5 differs from the batch record")
        if run.get("status") == "timeout":
            print(f"Excluded timed-out run: {path.name}")
            continue
        result = read_result(path)
        for kernel in result["rows"]:
            row = dict(bitstream=result["tag"], family=result["family"], layer=result["layer"],
                       binary=run["binary"], binary_md5=run["binary_md5"], sew=result["sew"],
                       block=kernel["block"] or "", kernel=kernel["name"], result=kernel["result"],
                       reference_ok=result["reference_ok"], cycles_data0=kernel["cycles0"],
                       cycles_data1=kernel["cycles1"], rank_data0="", rank_data1="")
            rows.append(row)
            if (result["reference_ok"] and kernel["result"] == "PASS"
                    and kernel["cycles0"] > 0 and kernel["cycles1"] > 0):
                groups[(result["tag"], result["family"], result["layer"], result["sew"])].append(row)
    for group in groups.values():
        for dataset in (0, 1):
            ordered = sorted(group, key=lambda r: (r[f"cycles_data{dataset}"], r["kernel"]))
            for position, row in enumerate(ordered, 1):
                row[f"rank_data{dataset}"] = position
    if not rows:
        raise SystemExit("No convolution results to export")
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)
    print(f"Exported {len(rows)} rows to {args.output}")


if __name__ == "__main__":
    main()

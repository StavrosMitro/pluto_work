#!/usr/bin/env python3
"""Rank measured FPGA cycles, separately per bitstream, family and layer.

    python3 fpga/rank.py --bitstream L4_V2048 --top 5

Only PASS kernels from complete logs with a valid reference are ranked.
The default ordering uses cycles_data0, like the existing Spike rankers;
both datasets are displayed. No machine-code deduplication is performed.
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
from collections import Counter, defaultdict
from pathlib import Path
import re


HERE = _ws.resource(_workspace_root / 'tools/fpga')
FILE = re.compile(r"(L\d+_V\d+)_(flat|nchw|nchwc)_(conv\d+_\d+)(?:_B(\d+))?(?:_(\d+))?\.txt$")
SUMMARY = re.compile(r"^== (\d+) kernels, (\d+) PASS, (\d+) FAIL(?:, (\d+) SKIP)?, reference (ok|WRONG) ==$", re.M)
ROW = re.compile(r"^(\w+) (PASS|FAIL|SKIP) (-?\d+) (-?\d+)(?: -?\d+)?$", re.M)


def read_result(path):
    path = _ws.resource(Path(path))
    name = FILE.fullmatch(path.name)
    if not name:
        raise ValueError("unrecognized result filename")
    text = path.read_text()
    summary = SUMMARY.search(text)
    if not summary:
        raise ValueError("no complete correctness summary")
    total, passed, failed = map(int, summary.groups()[:3])
    selection_size = int(name[5]) if name[5] else None
    if selection_size is not None and (name[2] == "nchwc" or selection_size != total):
        raise ValueError("selection size in filename differs from kernel count")
    skipped = int(summary[4] or 0)
    dataset_match = re.search(r'\bDATASETS=([12])\b', text)
    datasets = int(dataset_match[1]) if dataset_match else 2
    rows = [dict(name=n, result=r, cycles0=int(c0), cycles1=int(c1), datasets=datasets, binary=path.stem,
                 block=int(name[4]) if name[4] else None)
            for n, r, c0, c1 in ROW.findall(text)]
    if any(r['result'] != 'SKIP' and ((datasets == 1 and r['cycles1'] != -1) or (datasets == 2 and r['cycles1'] < 0)) for r in rows):
        raise ValueError('Dataset count differs from recorded cycle columns')
    counts = Counter(r["result"] for r in rows)
    if (total, passed, failed, skipped) != (len(rows), counts["PASS"], counts["FAIL"], counts["SKIP"]):
        raise ValueError("rows do not match correctness summary")
    if len({r["name"] for r in rows}) != len(rows):
        raise ValueError("duplicate kernel rows")
    sentinel = re.search(r"^sentinel 0x([0-9a-fA-F]+)$", text, re.M)
    expected_exit = 255 if summary[5] != "ok" else min(failed, 254)
    if not sentinel or int(sentinel[1], 16) != expected_exit:
        raise ValueError("sentinel does not match correctness summary")
    if re.search(r"^trap_flag 0x7[Aa]7[Aa]7[Aa]7[Aa]$", text, re.M):
        raise ValueError("hardware trap")
    sew_vlen = re.search(r"^SEW=(\d+) VLEN=(\d+)\b", text, re.M)
    if not sew_vlen or int(sew_vlen[2]) != int(name[1].split("_V")[1]):
        raise ValueError("reported VLEN does not match filename")
    doses = re.search(r"^MEASUREMENT_MODE=doses DOSES=(\d+)$", text, re.M)
    return dict(path=path, tag=name[1], family=name[2], layer=name[3], sew=int(sew_vlen[1]),
                execution_mode="doses" if doses else "single", dose_count=int(doses[1]) if doses else 1,
                selection_size=selection_size, datasets=datasets,
                total=total, passed=passed, failed=failed, skipped=skipped,
                reference_ok=summary[5] == "ok", rows=rows)


def read_results(directory=_ws.resource(_workspace_root / 'experiments/fpga/results')):
    results, errors = [], []
    for path in sorted(_ws.glob_paths(_ws.resource(Path(directory)), "*.txt")):
        if not FILE.fullmatch(path.name):
            continue
        try:
            results.append(read_result(path))
        except ValueError as exc:
            errors.append((path, str(exc)))
    reduced = {(r["tag"], r["family"], r["layer"]) for r in results if r["selection_size"]}
    results = [r for r in results if r["selection_size"]
               or (r["tag"], r["family"], r["layer"]) not in reduced]
    return results, errors


def ranking(results, dataset="0"):
    rows = [row for result in results if result["reference_ok"] for row in result["rows"]
            if row["result"] == "PASS" and row["cycles0"] > 0 and (row["cycles1"] > 0 or (row.get("datasets") == 1 and row["cycles1"] == -1))
            and (dataset != "1" or row["cycles1"] > 0)]
    def score(row):
        if dataset == "mean":
            return (row["cycles0"] + row["cycles1"]) / 2 if row["cycles1"] > 0 else row["cycles0"]
        return row["cycles" + dataset]
    return sorted(rows, key=lambda row: (score(row), row["name"]))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--bitstream")
    ap.add_argument("--family", choices=("flat", "nchw", "nchwc"))
    ap.add_argument("--layer")
    ap.add_argument("--top", type=int, default=10)
    ap.add_argument("--dataset", choices=("0", "1", "mean"), default="0")
    args = ap.parse_args()
    results, errors = read_results()
    groups = defaultdict(list)
    for result in results:
        if ((args.bitstream and result["tag"] != args.bitstream)
                or (args.family and result["family"] != args.family)
                or (args.layer and result["layer"] != args.layer)):
            continue
        print(f"{result['path'].stem}: {result['passed']} PASS, {result['failed']} FAIL, "
              f"{result['skipped']} SKIP, reference {'ok' if result['reference_ok'] else 'WRONG'}")
        groups[(result["tag"], result["family"], result["layer"], result["sew"])].append(result)
    for key, group in sorted(groups.items()):
        print(f"\n{' / '.join(map(str, key))}: rank by dataset {args.dataset}")
        print(f"{'rank':>4} {'cycles_data0':>13} {'cycles_data1':>13} kernel")
        for i, row in enumerate(ranking(group, args.dataset)[:args.top], 1):
            print(f"{i:4} {row['cycles0']:13} {row['cycles1']:13} {row['name']}")
    for path, reason in errors:
        if not args.bitstream or path.name.startswith(args.bitstream + "_"):
            print(f"Excluded {path.name}: {reason}")


if __name__ == "__main__":
    main()

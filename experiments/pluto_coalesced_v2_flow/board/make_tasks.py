#!/usr/bin/env python3
"""Board task list of pluto_coalesced_v2_flow (rules: ~/pluto_work/todo/coalesced_v2/README.md, 2026-12-14).

    python3 -B make_tasks.py [--out tasks_v2.json]

Bitstreams L2_V1024 and L4_V2048. Per cell (variant names of the v2 measurements.csv, which keep the v1 names):
  fwd/NCHW, dInput/NCHW   v1 variants within 5 % of the v1 best (todo/coalesced_v2/runs/nchw_within5.tsv)
  fwd/NHWC, dInput/NHWC   db shapes valid at the VLEN: all if <= 15, else 15 (best of each LMUL x aspect x uv group,
                          the v1 top-3, then by instructions); per shape the tap mode with fewer Spike instructions
                          (investigation/nhwc_instret.tsv); the v1 winner shape with both tap modes
  fwd/FLAT                one reduction pass with Pluto's k tile: the top-5 of the kb=16 board test
                          (todo/coalesced_v2/runs/fwd_flat_top5.tsv; a name that does not exist: next of that test)
  dInput/FLAT, dW NHWC    v1 top-3 (todo/coalesced_v2/runs/top3_dinput_flat_dw_nhwc.tsv)
  horizontal dW           every grouped_alt variant (stage reduction); three of them first (stage slide_test)

--lean V2_STATUS_CSV (change 7, 2026-12-15): only the horizontal dW _lean variants (stage reduction), written as two
lists: <out>_top.json = the lean twins of the top-5 grouped_alt variants measured by v2 per (layer, cell, bitstream)
(V2_STATUS_CSV: layer,bitstream,cell,variant,result,kernel,total,packing,total_with_packing from the status.json
files), <out>_rest.json = every other lean variant valid at the bitstream.
"""

import argparse
import csv
from collections import defaultdict
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
V2 = ROOT / "conv/pluto_coalesced_v2_flow"
PLAN = ROOT / "todo/coalesced_v2"
ARCH = {"L2_V1024": "1024", "L4_V2048": "2048"}
LAYERS = ("conv2_2", "conv2_1", "conv1_2", "conv1_1")
NHWC_MAX = 15
SLIDE_TEST = (("conv2_1", "dWeights_reduction_NCHW", "m1_uk3_uc1_ur3_us3_uv1_grouped_alt", "L2_V1024"),
              ("conv2_1", "dWeights_reduction_flat", None, "L2_V1024"),
              ("conv1_2", "dWeights_reduction_NCHW", None, "L4_V2048"))


def measurements(layer, cell):
    path = V2 / "minivggnet" / layer / cell / "measurements.csv"
    return {row["variant"]: row for row in csv.DictReader(path.open())} if path.exists() else {}


def valid(row, arch):
    return ARCH[arch] in (row["maximal_vlens"] or "512 1024 2048 4096").split()


def tsv(name):
    return list(csv.DictReader((PLAN / "runs" / name).open(), delimiter="\t"))


def v1_ranks():
    out = defaultdict(list)
    for row in csv.DictReader((PLAN / "data/v1_board_results.csv").open()):
        if row["status"] in ("PASS", "NO_CHECK") and row["arch"] in ARCH:
            out[row["layer"], row["cell"], row["arch"]].append((int(row["total"]), row["variant"]))
    return {key: [v for _, v in sorted(values)] for key, values in out.items()}


def nhwc(tasks, ranks):
    instret = {}
    for row in csv.DictReader((V2 / "investigation/nhwc_instret.tsv").open(), delimiter="\t"):
        instret[row["layer"], row["cell"], row["variant"], row["vlen"]] = int(row["instret_total"])
    notes = []
    for layer in LAYERS:
        for cell in ("fwd/NHWC", "dInput/NHWC"):
            rows = measurements(layer, cell)
            if not rows:
                continue
            for arch, vlen in ARCH.items():
                shapes = {}
                for name, row in rows.items():
                    if row["schedule"] != "db" or "_ur3_us3_" in name or not valid(row, arch):
                        continue
                    full = name.replace("_uv", "_ur3_us3_uv", 1)
                    counts = {name: instret[layer, cell, name, vlen], full: instret[layer, cell, full, vlen]}
                    best = min(counts, key=counts.get)
                    up, uw, uv = (int(row[k]) for k in ("up", "uw", "uv"))
                    aspect = "up" if up >= 2 * uw else ("uw" if uw >= 2 * up else "square")
                    shapes[name] = dict(best=best, count=counts[best], other=full if best == name else name,
                                        group=(row["lmul"], aspect, uv > 1))
                v1 = [v for v in ranks.get((layer, cell, arch), []) if v in shapes]
                if len(shapes) <= NHWC_MAX:
                    chosen = list(shapes)
                else:
                    chosen = []
                    for group in sorted({s["group"] for s in shapes.values()}):
                        members = [n for n, s in shapes.items() if s["group"] == group]
                        chosen.append(min(members, key=lambda n: shapes[n]["count"]))
                    for name in v1[:3]:
                        if name not in chosen:
                            chosen.append(name)
                    for name in sorted(shapes, key=lambda n: shapes[n]["count"]):
                        if len(chosen) >= NHWC_MAX:
                            break
                        if name not in chosen:
                            chosen.append(name)
                for name in chosen:
                    tasks.append(dict(layer=layer, cell=cell, variant=shapes[name]["best"], bitstream=arch,
                                      stage="main", rule="nhwc shape, tap mode by Spike instructions"))
                if v1:
                    tasks.append(dict(layer=layer, cell=cell, variant=shapes[v1[0]]["other"], bitstream=arch,
                                      stage="main", rule="nhwc v1 winner shape, other tap mode"))
                full = sum(shapes[n]["best"] != n for n in chosen)
                notes.append(f"{layer} {cell} {arch}: {len(shapes)} shapes, {len(chosen)} run, full taps chosen "
                             f"for {full}")
    return notes


def flat(tasks):
    ranking = defaultdict(list)
    for row in csv.DictReader((PLAN / "data/flat_full_reduction_results.csv").open()):
        if row["status"] == "PASS" and row["arch"] in ARCH and row["variant"] != "simple":
            ranking[row["layer"], row["arch"]].append((int(row["total"]), row["variant"]))
    for (layer, arch), values in sorted(ranking.items()):
        rows = measurements(layer, "fwd/FLAT")
        picked = [v for _, v in sorted(values) if v in rows and valid(rows[v], arch)][:5]
        for name in picked:
            tasks.append(dict(layer=layer, cell="fwd/FLAT", variant=name, bitstream=arch, stage="flat",
                              rule="top-5 of the kb=16 test, Pluto k tile"))


def lean_tasks(status_csv, out, top=5):
    measured = defaultdict(list)
    for layer, arch, cell, variant, result, _, _, _, total in csv.reader(status_csv.open()):
        if cell.startswith("dWeights_reduction_") and variant.endswith("_grouped_alt") and result == "NO_CHECK":
            measured[layer, cell, arch].append((int(total), variant))
    first, rest = [], []
    for layer in LAYERS:
        for cell in ("dWeights_reduction_NCHW", "dWeights_reduction_flat"):
            rows = measurements(layer, cell)
            for arch in ARCH:
                best = [v + "_lean" for _, v in sorted(measured[layer, cell, arch])[:top]]
                for name in best:
                    if name not in rows or not valid(rows[name], arch):
                        raise SystemExit(f"no lean twin of a measured variant: {layer} {cell} {name} {arch}")
                    first.append(dict(layer=layer, cell=cell, variant=name, bitstream=arch, stage="reduction",
                                      rule=f"lean twin of a v2 grouped_alt top-{top}"))
                for name, row in sorted(rows.items()):
                    if name.endswith("_lean") and valid(row, arch) and name not in best:
                        rest.append(dict(layer=layer, cell=cell, variant=name, bitstream=arch, stage="reduction",
                                         rule="all grouped_alt_lean"))
    for suffix, tasks in (("_top", first), ("_rest", rest)):
        path = out.with_name(out.stem + suffix + out.suffix)
        path.write_text(json.dumps(tasks, indent=1) + "\n")
        counts = defaultdict(int)
        for task in tasks:
            counts[task["layer"], task["cell"], task["bitstream"]] += 1
        print(path.name, len(tasks), dict(counts) if suffix == "_top" else "")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", type=Path, default=Path(__file__).with_name("tasks_v2.json"))
    parser.add_argument("--lean", type=Path, metavar="V2_STATUS_CSV", help="horizontal dW _lean variants only")
    parser.add_argument("--part", choices=("all", "first", "second"), default="all",
                        help="first: slide test, NCHW, FLAT, dInput/FLAT, dW NHWC (no Spike counts needed); "
                             "second: NHWC and all horizontal dWeights")
    args = parser.parse_args()
    if args.lean:
        return lean_tasks(args.lean, args.out)
    tasks = []
    ranks = v1_ranks()
    for row in tsv("nchw_within5.tsv"):
        tasks.append(dict(layer=row["layer"], cell=row["cell"], variant=row["variant"], bitstream=row["arch"],
                          stage="main", rule="within 5 % of the v1 best"))
    for row in tsv("top3_dinput_flat_dw_nhwc.tsv"):
        tasks.append(dict(layer=row["layer"], cell=row["cell"], variant=row["variant"], bitstream=row["arch"],
                          stage="main", rule="v1 top-%s" % row["v1_rank"]))
    notes = nhwc(tasks, ranks) if args.part != "first" else []
    flat(tasks)
    test = []
    for layer, cell, name, arch in SLIDE_TEST:
        rows = measurements(layer, cell)
        if name is None:
            name = next(v for v, r in sorted(rows.items()) if r["schedule"] == "grouped_alt" and int(r["us"]) >= 2
                        and valid(r, arch))
        test.append((layer, cell, name, arch))
        tasks.append(dict(layer=layer, cell=cell, variant=name, bitstream=arch, stage="slide_test",
                          rule="grouped_alt with vfslide1down under tu, first"))
    for layer in LAYERS:
        for cell in ("dWeights_reduction_NCHW", "dWeights_reduction_flat"):
            for name, row in sorted(measurements(layer, cell).items()):
                for arch in ARCH:
                    if row["schedule"] == "grouped_alt" and valid(row, arch) and (layer, cell, name, arch) not in test:
                        tasks.append(dict(layer=layer, cell=cell, variant=name, bitstream=arch, stage="reduction",
                                          rule="all grouped_alt"))
    for task in tasks:
        rows = measurements(task["layer"], task["cell"])
        if task["variant"] not in rows or not valid(rows[task["variant"]], task["bitstream"]):
            raise SystemExit(f"not runnable: {task}")
    second = lambda t: t["stage"] == "reduction" or t["cell"] in ("fwd/NHWC", "dInput/NHWC")
    if args.part == "first":
        tasks = [t for t in tasks if not second(t)]
    elif args.part == "second":
        tasks = [t for t in tasks if second(t)]
    keys = [(t["layer"], t["cell"], t["variant"], t["bitstream"]) for t in tasks]
    if len(keys) != len(set(keys)):
        dup = sorted({k for k in keys if keys.count(k) > 1})
        raise SystemExit(f"duplicate tasks: {dup[:5]}")
    args.out.write_text(json.dumps(tasks, indent=1) + "\n")
    counts = defaultdict(int)
    for task in tasks:
        counts[task["stage"], task["cell"]] += 1
    for key in sorted(counts):
        print(*key, counts[key], sep="\t")
    for note in notes:
        print(note)
    print(f"{len(tasks)} tasks -> {args.out}")


if __name__ == "__main__":
    main()

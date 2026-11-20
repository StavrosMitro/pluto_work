#!/usr/bin/env python3
"""Write RESULTS.md from archived Spike logs and measured FPGA results.

    python3 make_results.py      -> RESULTS.md

Reads dse/build/ (stream) and nchw/build/ (classic NCHW): run_fp<SEW>_v<VLEN>.log,
the kernel dumps and the kernel tables. Every number in RESULTS.md comes from
those files. FPGA correctness and cycle rankings come from fpga/results/;
no simulator or board run is started by this script.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/conv'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import datetime
import csv
import json
import importlib.util
from workspace_paths import os
import re
from collections import defaultdict
from pathlib import Path
from zoneinfo import ZoneInfo

HERE = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared'))
VLENS = (128, 256, 512, 1024, 2048, 4096)
# Cost of the stream -> NCHW compaction, nchw/compare/compact_cost.c (Spike,
# fp32, the same at every VLEN).
COMPACT_SCALAR, COMPACT_VECTOR = 111777, 17676


def load(path, name):
    spec = importlib.util.spec_from_file_location(name, path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


stream = load(os.path.join(HERE, "dse", "rank.py"), "rank_stream")
nchw = load(os.path.join(HERE, "nchw", "rank.py"), "rank_nchw")
fpga = load(os.path.join(HERE, "fpga", "rank.py"), "rank_fpga")
NCHW_INFO = nchw.read_tables()


def stream_unroll(name):
    """(Uk, Uc, Ur, Us) of a stream kernel, from the header of its file."""
    if name.startswith("g_"):
        m = re.match(r"g_m\d_k(\d+)_c(\d+)_r(\d+)_s(\d+)_", name)
        return "Uk %s, Uc %s" % (m.group(1), m.group(2))
    path = os.path.join(HERE, "dse", "kernels_pluto", name + ".c")
    m = re.search(r"\(Uk, Uc, Ur, Us\) = \((\d+), (\d+), (\d+), (\d+)\)", open(path).read())
    return "Uk %s, Uc %s" % (m.group(1), m.group(2))


def nchw_unroll(name):
    x = NCHW_INFO[name]
    return "Uk %d, Up %d, Uc %d" % (x["uk"], x["up"], x["uc"])


def ranked(layout, sew, vlen):
    """Distinct machine codes, best first: [(cycles, [names])]."""
    d = os.path.join(HERE, "dse" if layout == "stream" else "nchw", "build")
    mod = stream if layout == "stream" else nchw
    log = os.path.join(d, "run_fp%d_v%d.log" % (sew, vlen))
    if not os.path.exists(log):
        return None
    rows = [r for r in mod.read_log(log) if r["result"] == "PASS"]
    hashes = mod.code_hashes(os.path.join(d, "dse_fp%d.kernels.dump" % sew))
    rows.sort(key=lambda r: (r["cycles"], r["name"]))
    groups, order = {}, []
    for r in rows:
        h = hashes.get(r["name"], r["name"])
        if h not in groups:
            groups[h] = []
            order.append(h)
        groups[h].append(r)
    return [(groups[h][0]["cycles"], [r["name"] for r in groups[h]]) for h in order]


def counts(layout, sew, vlen):
    d = os.path.join(HERE, "dse" if layout == "stream" else "nchw", "build")
    log = os.path.join(d, "run_fp%d_v%d.log" % (sew, vlen))
    if not os.path.exists(log):
        return None
    res = [l.split()[1] for l in open(log) if len(l.split()) >= 4 and l.split()[1] in ("PASS", "FAIL", "SKIP")]
    return res.count("PASS"), res.count("FAIL"), res.count("SKIP")


def lmul_mode(name, layout):
    if layout == "nchw":
        x = NCHW_INFO[name]
        return x["lmul"], "slides" if x["slides"] else "loads"
    m = re.search(r"_m(\d)_(ld|sl)$", name) or re.match(r"g_m(\d)_.*_(ld|sl)$", name)
    return int(m.group(1)), "slides" if m.group(2) == "sl" else "loads"


def origin(name):
    return "script" if name.startswith("g_") else "Pluto"


def top_table(layout, sew, n=5):
    unroll = stream_unroll if layout == "stream" else nchw_unroll
    out = ["| VLEN | # | Instructions | Origin | LMUL | Input | Unrolling | Kernel |",
           "|---|---|---|---|---|---|---|---|"]
    for v in VLENS:
        r = ranked(layout, sew, v)
        if r is None:
            continue
        for i, (cyc, names) in enumerate(r[:n]):
            lm, mode = lmul_mode(names[0], layout)
            same = " (same code: %s)" % ", ".join("`%s`" % x for x in names[1:3]) if len(names) > 1 else ""
            out.append("| %s | %d | %s | %s | m%d | %s | %s | `%s`%s |"
                       % (v if i == 0 else "", i + 1, "{:,}".format(cyc), origin(names[0]), lm, mode,
                          unroll(names[0]), names[0], same))
    return out


def best_per_lmul(layout, sew, vlen):
    unroll = stream_unroll if layout == "stream" else nchw_unroll
    r = ranked(layout, sew, vlen)
    out = ["| LMUL | Input | Pluto | Instructions | Script | Instructions |",
           "|---|---|---|---|---|---|"]
    for lm in (1, 2, 4, 8):
        for mode in ("loads", "slides"):
            cells = []
            for org in ("Pluto", "script"):
                hit = next(((c, ns) for c, ns in r if origin(ns[0]) == org
                            and lmul_mode(ns[0], layout) == (lm, mode)), None)
                cells += (["`%s` (%s)" % (hit[1][0], unroll(hit[1][0])), "{:,}".format(hit[0])]
                          if hit else ["-", "-"])
            if cells != ["-"] * 4:
                out.append("| m%d | %s | %s |" % (lm, mode, " | ".join(cells)))
    return out


def fpga_sections():
    results, errors = fpga.read_results()
    latest = _ws.resource(_workspace_root / 'results/conv/fpga/results/latest_kernel_measurements.csv')
    if latest.exists():
        grouped = defaultdict(list)
        for row in csv.DictReader(latest.open()):
            if row['measurement_kind'] in ('benchmark', 'dose_aggregate', 'dose_partial'):
                grouped[row['bitstream'], row['variant']].append(row)
        results = []
        for (tag, variant), rows in sorted(grouped.items()):
            partial = any(r['measurement_kind'] == 'dose_partial' for r in rows)
            meta = latest.parent / (tag + '_' + variant + '.json')
            metadata = json.loads(meta.read_text()) if meta.exists() and not partial else {}
            results.append(dict(tag=tag, family=rows[0]['family'], layer=rows[0]['layer'], sew=32,
                path=latest.parent/(tag+'_'+variant+'.txt'), passed=sum(r['result']=='PASS' for r in rows),
                failed=sum(r['result']=='FAIL' for r in rows), skipped=sum(r['result']=='SKIP' for r in rows),
                reference_ok=all(r['reference']=='ok' for r in rows), execution_mode='partial' if partial else metadata.get('execution_mode','single'),
                dose_count=metadata.get('dose_count',len({r['source_file'] for r in rows})),
                rows=[dict(name=r['kernel'],result=r['result'],cycles0=int(r['cycles_data0']),cycles1=int(r['cycles_data1']),datasets=int(r.get('datasets',2))) for r in rows]))
    out = ["", "## FPGA correctness and cycles, fp32", "",
           "Source: verified `fpga/results/latest_kernel_measurements.csv`. Archived runs in subfolders",
           "are excluded. These are measured hardware cycles; the Spike tables above",
           "are historical instruction counts. Each row describes the binary actually",
           "run. The latest export excludes stale binary versions when current MD5s are known. Details are in `PLAN.md`.", "",
           "Complete sets may combine disjoint doses; the execution column labels these explicitly.", "",
           "Verified rows from incomplete sets are kept in `fpga/results/latest_kernel_measurements.csv`",
           "as `dose_partial` and compared in `fpga/results/TOP5_AND_COMPARISONS.md`.",
           "Unmeasured single-kernel timeouts are listed separately in `fpga/results/kernel_timeouts.csv`.",
           "Future NCHWc measurements select db only. Intentionally omitted ld variants are recorded separately in dose coverage; older complete binary versions remain historical captures.", "",
           "| Bitstream | Binary | PASS | FAIL | SKIP | Reference | Execution |",
           "|---|---|---|---|---|---|---|"]
    groups = defaultdict(list)
    for result in results:
        out.append("| %s | `%s` | %d | %d | %d | %s | %s |"
                   % (result["tag"], result["path"].stem.removeprefix(result["tag"] + "_"),
                      result["passed"], result["failed"], result["skipped"],
                      "ok" if result["reference_ok"] else "WRONG",
                      "partial / selected doses" if result["execution_mode"] == "partial" else "%d doses" % result["dose_count"] if result["execution_mode"] == "doses" else "single run"))
        groups[(result["tag"], result["family"], result["layer"], result["sew"])].append(result)
    out += ["", "Only PASS kernels with a valid reference are ranked. Order: `cycles_data0`,",
            "then kernel name; dataset1 is shown only when measured (otherwise —). Kernels with identical machine",
            "code are not merged. Timing covers the kernel, excluding flat compaction",
            "and NCHWc pack/unpack. Use `python3 fpga/rank.py --bitstream L4_V2048 --top 20`."]
    for (tag, family, layer, sew), group in sorted(groups.items()):
        rows = fpga.ranking(group)
        out += ["", "### %s, %s, %s, fp%d" % (tag, family, layer, sew), ""]
        if not rows:
            out.append("No PASS kernel to rank.")
            continue
        out += ["| Rank | Cycles data0 | Cycles data1 | Kernel |", "|---|---|---|---|"]
        for i, row in enumerate(rows[:5], 1):
            out.append("| %d | %s | %s | `%s` |"
                       % (i, format(row["cycles0"], ","), format(row["cycles1"], ",") if row["cycles1"] >= 0 else "—", row["name"]))
    for path, reason in errors:
        out += ["", "Excluded `%s`: %s." % (path.name, reason)]
    for path in sorted(_ws.glob_paths(_ws.resource(_workspace_root / 'experiments/fpga/results'), "L*_V*_nchwc_diag.txt")):
        text = path.read_text()
        summary = re.search(r"^== diagnosis done, (\d+) wrong elements in total ==$", text, re.M)
        if summary:
            out += ["", "### NCHWc diagnosis: `%s`" % path.stem, "",
                    "Total wrong element comparisons: **%s** (not a convolution kernel count)." % summary[1]]
            failures = []
            lines = text.splitlines()
            for i, line in enumerate(lines):
                if re.match(r"T[1-6] .*: \d+ wrong,", line):
                    if line.startswith("T6 ") and i > 0 and lines[i - 1].startswith("T6 setup "):
                        failures.append(lines[i - 1])
                    failures.append(line)
            if failures:
                out += ["", "```text"] + failures + ["```"]
    return out


def main():
    # The old Spike source logs were removed/overwritten before the FPGA
    # handoff. Preserve the previously generated report instead of silently
    # rebuilding partial tables or starting a new simulator run.
    complete = all(counts(layout, 32, v) is not None
                   and sum(counts(layout, 32, v)) == total
                   for layout, total in (("stream", 468), ("nchw", 918)) for v in VLENS)
    if not complete:
        archive = _ws.resource(_workspace_root / 'results/conv/fpga/results/spike_archive/RESULTS_20261014.md')
        if not archive.exists():
            raise SystemExit("Spike source logs are incomplete and the historical report archive is absent")
        historical = archive.read_text().replace("# Results on Spike", "# Convolution results", 1)
        note = ("\nHistorical Spike tables below are preserved from "
                "`fpga/results/spike_archive/RESULTS_20261014.md`: their original source logs "
                "are no longer complete. They predate the current bias fixes. "
                "FPGA results at the end are regenerated from `fpga/results/`.\n")
        historical = historical.replace("\n\n", "\n" + note + "\n", 1)
        historical = historical.replace(
            "- The stream kernels still store the bias to memory and load it back\n"
            "  (removed from the classic kernels); the effect is small.",
            "- These historical Spike measurements predate the current FPGA bias fixes.")
        output = historical.rstrip() + "\n" + "\n".join(fpga_sections()) + "\n"
        (_ws.resource(_workspace_root / 'docs/conv/RESULTS.md')).write_text(output)
        print("wrote RESULTS.md from preserved historical Spike report and current FPGA logs")
        return
    L = ["# Convolution results",
         "",
         "Generated by `make_results.py` on %s from the Spike logs in `dse/build/` (stream)"
         % datetime.datetime.now(ZoneInfo("Europe/Athens")).date().isoformat(),
         "and `nchw/build/` (classic NCHW). Pilot layer: 3x3, stride 1, pad 1, C = K = 32,",
         "P = Q = 32.",
         "",
         "**These are instruction counts, not cycles.** Spike's cycle CSR counts retired",
         "instructions, and a vector instruction counts as one whatever its length. They",
         "show correctness and the amount of instructions; the ranking on Ara comes",
         "from the FPGA.",
         "The Spike results are from earlier builds; current FPGA measurements appear",
         "in the final section and do not require rerunning Spike.",
         "",
         "Kernel names: `p_` = vectorized from a Pluto output (the rest of the name is",
         "the Pluto run: `id` = `--identity`, `sk` = Pluto's own schedule, `k`/`p`/`c` =",
         "tile sizes of `k`/`oj`/`c`, `u` = unroll factor; `fix_t<T>` = the tile sweep",
         "with vl = tile), `g_` = written by `gen_kernels.py` (`k`/`p`/`c`/`r`/`s` =",
         "unroll factors Uk/Up/Uc/Ur/Us). `m<L>` = LMUL. `ld` = every tap is a vector",
         "load; `sl` = per kernel row one load and two slides, with the load of the",
         "next row issued between them (the user's rule).",
         "",
         "## Correctness",
         "",
         "| Layout | Kernels (Pluto + script) | Type | VLEN | PASS | FAIL | SKIP |",
         "|---|---|---|---|---|---|---|"]
    for layout, total in (("stream", "468 (397 + 71)"), ("nchw", "918 (695 + 223)")):
        for sew in (32, 16):
            for v in VLENS:
                c = counts(layout, sew, v)
                if c is None:
                    continue
                L.append("| %s | %s | fp%d | %d | %d | %d | %d |"
                         % (("stream (flat)" if layout == "stream" else "classic NCHW", total, sew, v) + c))
    L += ["",
          "SKIP: classic kernels with a fixed vl (`p_fix_t<T>`) where the tile T is",
          "above VLMAX at their LMUL. fp16 was not run for the classic NCHW (the user",
          "saw no point); the stream ran both.",
          "",
          "## Top 5 per VLEN, fp32",
          "",
          "Kernels that compiled to the same machine code count once.",
          "",
          "### Stream (flat)",
          ""]
    L += top_table("stream", 32)
    L += ["", "### Classic NCHW", ""]
    L += top_table("nchw", 32)
    for v in (512, 1024):
        L += ["", "## Best of each LMUL and input, fp32, VLEN %d" % v, "", "### Stream (flat)", ""]
        L += best_per_lmul("stream", 32, v)
        L += ["", "### Classic NCHW", ""]
        L += best_per_lmul("nchw", 32, v)
    L += ["",
          "## Flat (stream) against classic NCHW, fp32",
          "",
          "Best kernel of each. The stream writes rows of Q + 2 with 2 garbage",
          "positions, so it needs a compaction to NCHW on top: measured with",
          "`nchw/compare/compact_cost.c`, %s instructions as a scalar loop (as in"
          % "{:,}".format(COMPACT_SCALAR),
          "`~/ara/apps/pluto_conv_stream`), %s as one `vle`/`vse` per row." % "{:,}".format(COMPACT_VECTOR),
          "",
          "| VLEN | Stream | Stream + vector compact | Stream + scalar compact | Classic | Fewer instructions |",
          "|---|---|---|---|---|---|"]
    for v in VLENS:
        s, c = ranked("stream", 32, v), ranked("nchw", 32, v)
        sv = s[0][0] + COMPACT_VECTOR
        better = "classic" if c[0][0] < sv else "stream, %.1fx" % (c[0][0] / sv)
        L.append("| %d | %s | %s | %s | %s | %s |" % (v, "{:,}".format(s[0][0]), "{:,}".format(sv),
                                                      "{:,}".format(s[0][0] + COMPACT_SCALAR),
                                                      "{:,}".format(c[0][0]), better))
    L += ["",
          "- Where both fill their registers (VLMAX <= 32 at the LMUL they use), the",
          "  classic needs 5 to 10% fewer instructions: 1024 output positions per",
          "  channel instead of 1088, and one input row feeds several output rows.",
          "- Above that the classic is capped at vl = 32 (one row), so its count stops",
          "  falling from VLEN 1024 up, while the stream keeps lengthening its vectors.",
          "- On Ara a long vector instruction takes proportionally more cycles, so the",
          "  gap in cycles will be much smaller than the gap in instructions.",
          "- These Spike logs predate the current FPGA bias fixes; they are retained",
          "  as historical measurements rather than measurements of the latest binaries.",
          ""]
    L += fpga_sections()
    with open(os.path.join(HERE, "RESULTS.md"), "w") as f:
        f.write("\n".join(L))
    print("wrote RESULTS.md (%d lines)" % len(L))


if __name__ == "__main__":
    main()

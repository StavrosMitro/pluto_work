#!/usr/bin/env python3
"""Tables of the in-network forward measurements against the isolated ones.

Reads selection.json, results/code_compare.json, the fetched FPGA consoles
results/<tag>_vgg_<net>.txt and the Spike logs build/spike_logs/, and writes
results/network_fwd.csv and results/NETWORK_FWD.md.

  python3 vggnet_fwd/report.py
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'networks/pluto_unroll_flow/minivggnet'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import csv
import json
from pathlib import Path
import re
import statistics

HERE = _ws.resource(_workspace_root / 'networks/minivggnet')
RESULTS = _ws.resource(_workspace_root / 'networks/minivggnet/results')
LAYERS = ["conv1_2", "conv2_2"]
LAYOUT_NAMES = {"flat": "Flat", "nchw": "NCHW", "nhwc": "NHWC"}


def parse_console(path):
    """sentinel, trap flag, VERIFY, STAT and FWD lines of one console."""
    if not path.exists():
        return None
    text = path.read_text(errors="replace")
    out = dict(sentinel=None, trap=None, verify={}, stat={}, calls={l: [] for l in LAYERS},
               loss=None, vlen=None, failures=None)
    for line in text.splitlines():
        if m := re.match(r"^sentinel (0x[0-9A-Fa-f]+)", line):
            out["sentinel"] = m.group(1)
        elif m := re.match(r"^trap_flag (0x[0-9A-Fa-f]+)", line):
            out["trap"] = m.group(1)
        elif m := re.match(r"^VERIFY (\S+) images=(\d+) max_abs=(\S+) max_rel=(\S+) nonfinite=(\d+) (PASS|FAIL)", line):
            out["verify"][m.group(1)] = dict(images=int(m.group(2)), max_abs=float(m.group(3)),
                                             max_rel=float(m.group(4)), nonfinite=int(m.group(5)),
                                             result=m.group(6))
        elif line.startswith("STAT,"):
            f = line.split(",")
            out["stat"][(f[1], f[2])] = {k: int(v) for k, v in (x.split("=") for x in f[3:])}
        elif m := re.match(r"^FWD,(conv[12]_2),(\d+),(\d+),(\d+),(\d+),(\d+)$", line):
            out["calls"][m.group(1)].append(dict(img=int(m.group(2)), pad=int(m.group(3)),
                                                 kernel=int(m.group(4)), compact=int(m.group(5)),
                                                 total=int(m.group(6))))
        elif m := re.match(r"^epoch \d+/\d+ .*loss=(\S+)", line):
            out["loss"] = m.group(1)
        elif m := re.match(r"^== pluto fwd: SEW=32 VLEN=(\d+)", line):
            out["vlen"] = int(m.group(1))
        elif m := re.match(r"^== pluto fwd: (\d+) verification failure", line):
            out["failures"] = int(m.group(1))
    return out


def median_low(values):
    return sorted(values)[(len(values) - 1) // 2] if values else None


def fmt(v):
    return "—" if v is None else f"{v:,}"


def pct(a, b):
    return None if a is None or b is None else 100.0 * (a - b) / b


def fpct(v):
    return "—" if v is None else f"{v:+.2f}%"


def write_calls_csv(selection):
    """Every timed call of every run directory (results/round1, results/rerun*/), in cycles."""
    out = []
    runs = sorted((d for d in _ws.iterdir(RESULTS) if d.is_dir() and re.fullmatch(r"round\d+|rerun\d+", d.name)),
                  key=lambda d: (d.name.startswith("rerun"), int(re.sub(r"\D", "", d.name))))
    for run in runs:
        for e in selection:
            path = run / f"{e['tag']}_vgg_{e['net']}.txt"
            con = parse_console(path)
            if not con:
                continue
            for layer in LAYERS:
                m = e["layers"][layer]["measured"]
                v = con["verify"].get(layer, {})
                for c in con["calls"][layer]:
                    out.append(dict(
                        run=run.name, bitstream=e["tag"], layout=e["layout"], layer=layer,
                        kernel=e["layers"][layer]["kernel"], image=c["img"],
                        pad_cycles=c["pad"], kernel_cycles=c["kernel"],
                        compaction_cycles=c["compact"] if e["layout"] == "flat" else "",
                        total_cycles=c["total"],
                        isolated_kernel_cycles_data0=m["cycles_data0"],
                        isolated_kernel_cycles_data1=m["cycles_data1"] if m["cycles_data1"] >= 0 else "",
                        kernel_vs_isolated_pct=round(pct(c["kernel"], m["cycles_data0"]), 3),
                        verify=v.get("result", ""), verify_max_abs=v.get("max_abs", ""),
                        console=str(_ws.relative(path, HERE))))
    for r in out:
        r["config"] = CONFIG
    out += jtag_test_calls(selection)
    fields = ["run", "config"] + [k for k in out[0] if k not in ("run", "config")]
    with (_ws.resource(RESULTS / "network_fwd_calls.csv")).open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=fields)
        w.writeheader()
        w.writerows(out)
    write_wide_csv([r for r in out if r["config"] == CONFIG])
    return len(out), [r.name for r in runs]


CONFIG = "batch2_he_uniform"


def jtag_test_calls(selection):
    """The first board run (Flat L4_V2048, batch 16, He-normal init): its report was never
    printed, the 16 records per layer were read from DDR by JTAG (results/*.jtag_records.txt)."""
    path = _ws.resource(RESULTS / "L4_V2048_vgg_flat_L4_V2048.jtag_records.txt")
    if not path.exists():
        return []
    e = {x["net"]: x for x in selection}["flat_L4_V2048"]
    words = {m.group(1): [int(v) for v in m.group(2).split()]
             for m in re.finditer(r"^(L[01]) ([\d ]+)$", path.read_text(), re.M)}
    import struct
    out = []
    for tag, layer in (("L0", "conv1_2"), ("L1", "conv2_2")):
        raw = b"".join(struct.pack("<I", v) for v in words[tag])
        m = e["layers"][layer]["measured"]
        for i in range(16):
            img, _, pad, ker, comp, tot = struct.unpack_from("<iiqqqq", raw, i * 40)
            out.append(dict(run="test_jtag", config="batch16_he_normal_jtag_readout", bitstream="L4_V2048",
                            layout="flat", layer=layer, kernel=e["layers"][layer]["kernel"], image=img,
                            pad_cycles=pad, kernel_cycles=ker, compaction_cycles=comp, total_cycles=tot,
                            isolated_kernel_cycles_data0=m["cycles_data0"],
                            isolated_kernel_cycles_data1=m["cycles_data1"],
                            kernel_vs_isolated_pct=round(pct(ker, m["cycles_data0"]), 3),
                            verify="not printed", verify_max_abs="", console=str(_ws.relative(path, HERE))))
    return out


def write_wide_csv(calls):
    """One row per run x bitstream x layout x layer, the batch's two images side by side."""
    groups = {}
    for c in calls:
        groups.setdefault((c["run"], c["bitstream"], c["layout"], c["layer"]), []).append(c)
    rows = []
    for (run, tag, layout, layer), cs in groups.items():
        cs.sort(key=lambda c: c["image"])
        r = dict(run=run, bitstream=tag, layout=layout, layer=layer, kernel=cs[0]["kernel"],
                 isolated_kernel_cycles_data0=cs[0]["isolated_kernel_cycles_data0"],
                 isolated_kernel_cycles_data1=cs[0]["isolated_kernel_cycles_data1"])
        for c in cs:
            i = c["image"]
            r[f"kernel_cycles_img{i}"] = c["kernel_cycles"]
            r[f"pad_cycles_img{i}"] = c["pad_cycles"]
            r[f"compaction_cycles_img{i}"] = c["compaction_cycles"]
            r[f"total_cycles_img{i}"] = c["total_cycles"]
        last = cs[-1]
        r["kernel_vs_isolated_pct_img1"] = last["kernel_vs_isolated_pct"]
        r["verify"] = cs[0]["verify"]
        r["verify_max_abs"] = cs[0]["verify_max_abs"]
        rows.append(r)
    tags = ["L2_V256", "L2_V1024", "L4_V512", "L4_V2048"]
    rows.sort(key=lambda r: (r["run"] != "round1", r["run"], tags.index(r["bitstream"]), r["layout"], r["layer"]))
    fields = list(dict.fromkeys(k for r in rows for k in r))
    with (_ws.resource(RESULTS / "forward_cycles.csv")).open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=fields)
        w.writeheader()
        w.writerows(rows)


def failure_section(selection):
    """Reruns of the networks that failed VERIFY, and what the dumps / Spike showed."""
    runs = [d for d in sorted(_ws.iterdir(RESULTS)) if d.is_dir() and d.name.startswith("rerun")]
    md = ["## Αποτυχίες VERIFY: reruns και διάγνωση", "",
          "| δίκτυο | layer | round1 | " + " | ".join(r.name for r in runs) + " |",
          "|---|---|---|" + "---|" * len(runs)]
    for e in selection:
        base = parse_console(_ws.resource(_ws.resource(RESULTS / "round1") / f"{e['tag']}_vgg_{e['net']}.txt"))
        reruns = [parse_console(r / f"{e['tag']}_vgg_{e['net']}.txt") for r in runs]
        for layer in LAYERS:
            vals = [base] + reruns
            if not any(v and v["verify"].get(layer, {}).get("result") == "FAIL" for v in vals):
                continue
            cells = []
            for v in vals:
                if not v:
                    cells.append("—")
                    continue
                r = v["verify"][layer]
                k = median_low([c["kernel"] for c in v["calls"][layer]])
                cells.append(f"{r['result']} (max \\|Δ\\| {r['max_abs']:.3g}), kernel {k:,}")
            md.append(f"| {e['net']} | {layer} | " + " | ".join(cells) + " |")
    md.append("")
    for f in sorted(_ws.glob_paths(_ws.resource(RESULTS / "diagnosis"), "*_dump.txt")):
        lines = f.read_text().splitlines()
        md.append(f"`results/diagnosis/{f.name}`:")
        md.append("")
        md.append("```")
        md += [l for l in lines if not l.startswith("    {")][:40]
        md.append("```")
        md.append("")
    md += ["Μοτίβο και στα δύο ντετερμινιστικά FAIL: λάθος μόνο στην **εικόνα 0** (πρώτη κλήση του kernel), "
           "μόνο στο **πρώτο output tile** (πρώτο block Uk καναλιών × πρώτο block P γραμμών) και μόνο σε "
           "**λίγα διαδοχικά στοιχεία** του vector (x 24–30 από vl 32 στο L4_V2048, x 12–14 από vl 16 στο "
           "L2_V256). Η έξοδος της δεύτερης κλήσης, που υπολογίζεται από τους ίδιους πίνακες I/W/bias του "
           "kernel, είναι σωστή, και το glue πακετάρει ακριβώς τα δεδομένα του δικτύου. Ίδιο binary με ίδια "
           "δεδομένα δίνει bit-for-bit το ίδιο λάθος. Το `nchw_L4_V2048` είναι byte-identical με το "
           "`nchw_L2_V1024`, που περνά στο L2_V1024.",
           "",
           "Spike με την ίδια ακολουθία `rand` του newlib, δηλαδή με ίδια δεδομένα μέχρι το rounding των "
           "reductions (`results/diagnosis/spike_same_data.txt`, Σ|x| της εισόδου κατά 5·10⁻⁷ από το JTAG dump), "
           "περνά και στα δύο layers και στις δύο εικόνες, και για τα τρία δίκτυα. Τα σφάλματα είναι λοιπόν "
           "συμπεριφορά του hardware στην πρώτη κλήση, όχι του κώδικα. Το NHWC L2_V1024 conv1_2 είναι "
           "διαλείπον (FAIL στο round1, PASS στο rerun1). Οι κύκλοι των runs με FAIL συμπίπτουν με τα reruns "
           "(≤0.1%), γι' αυτό διατηρούνται στους πίνακες, σημειωμένοι.", ""]
    return md


def main():
    selection = json.loads((_ws.resource(_workspace_root / 'networks/minivggnet/selection.json')).read_text())
    n_calls, runs = write_calls_csv(selection)
    compare = {(r["net"], r["layer"]): r for r in json.loads((_ws.resource(RESULTS / "code_compare.json")).read_text())}
    rows = []
    for e in selection:
        fpga = parse_console(_ws.resource(RESULTS / f"{e['tag']}_vgg_{e['net']}.txt"))
        vlen = int(e["tag"].split("_V")[1])
        spike = parse_console(_ws.resource(_ws.resource(_workspace_root / 'networks/pluto_unroll_flow/minivggnet/build/spike_logs') / f"{e['net']}_v{vlen}.log"))
        for layer in LAYERS:
            l = e["layers"][layer]
            m = l["measured"]
            calls = fpga["calls"][layer] if fpga else []
            col = {k: [c[k] for c in calls] for k in ("kernel", "pad", "compact", "total")}
            code = compare.get((e["net"], layer), {})
            row = dict(
                bitstream=e["tag"], layout=e["layout"], layer=layer, kernel=l["kernel"],
                isolated_cycles_data0=m["cycles_data0"],
                isolated_cycles_data1=m["cycles_data1"] if m["cycles_data1"] >= 0 else None,
                isolated_measurement=m["measurement_kind"],
                network_calls=len(calls),
                network_kernel_first=col["kernel"][0] if calls else None,
                network_kernel_min=min(col["kernel"]) if calls else None,
                network_kernel_median=median_low(col["kernel"]),
                network_kernel_max=max(col["kernel"]) if calls else None,
                network_kernel_median_rest=median_low(col["kernel"][1:]),
                network_pad_median=median_low(col["pad"]),
                network_compact_median=median_low(col["compact"]),
                network_total_median=median_low(col["total"]),
                network_total_mean=round(statistics.mean(col["total"])) if calls else None,
                delta_kernel_median_pct=None, verify=None, max_abs_diff=None,
                sentinel=fpga["sentinel"] if fpga else None, trap_flag=fpga["trap"] if fpga else None,
                loss=fpga["loss"] if fpga else None,
                code_identical=code.get("identical"),
                function_mod64_isolated=code.get("function_mod64_measured"),
                function_mod64_network=code.get("function_mod64_network"),
                spike_kernel_instructions=(spike["stat"].get((layer, "kernel"), {}).get("median")
                                           if spike else None),
                spike_verify=(spike["verify"].get(layer, {}).get("result") if spike else None))
            row["delta_kernel_median_pct"] = pct(row["network_kernel_median"], row["isolated_cycles_data0"])
            if fpga and layer in fpga["verify"]:
                row["verify"] = fpga["verify"][layer]["result"]
                row["max_abs_diff"] = fpga["verify"][layer]["max_abs"]
            rows.append(row)

    RESULTS.mkdir(exist_ok=True)
    with (_ws.resource(RESULTS / "network_fwd.csv")).open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]))
        w.writeheader()
        for r in rows:
            w.writerow({k: ("" if v is None else round(v, 3) if isinstance(v, float) else v)
                        for k, v in r.items()})

    measured = [r for r in rows if r["network_calls"]]
    md = ["# Forward kernels μέσα σε ολόκληρο MiniVGGNet: FPGA", ""]
    md += [
        "MiniVGGNet full (C1=32, C2=64, FC1=512), fp32, training mode από He init, batch 2,",
        "1 step, χωρίς eval. Ολόκληρο το step (forward → loss → backward → SGD) γίνεται compile.",
        "Οι κύκλοι τυπώνονται αμέσως μετά το forward. Ο πυρήνας σταματά (reset) μόλις το report",
        "είναι πλήρες, όσο τρέχει ακόμη το backward, που δεν μετριέται. Το conv2 είναι το conv1_2 και",
        "το conv4 το conv2_2. Τα αντικαθιστά ο rank-1 kernel κάθε bitstream και layout από το",
        "`fpga/results/top5_kernel_measurements.csv`. Ίδιος compiler, flags, runtime και linker",
        "script με τις απομονωμένες μετρήσεις (`fpga/build_fpga.sh`). Τα kernel sources είναι",
        "byte-identical αντίγραφα. Κάθε run γίνεται σε φρέσκο programming του bitstream.",
        "",
        "Χρονομέτρηση ανά εικόνα με `fence; csrr cycle`:",
        "**kernel** = μόνο η κλήση του kernel, δηλαδή το ίδιο παράθυρο με το απομονωμένο harness.",
        "**σύνολο** = padding + kernel (+ compaction στο Flat).",
        "Τα transposes NCHW↔NHWC, το packing βαρών και το αντίγραφο της εξόδου του NCHW",
        "είναι εκτός χρόνου. Median = κάτω μεσαία τιμή των κλήσεων (μία ανά εικόνα του batch).",
        "",
        f"Μετρημένα runs: {len({(r['bitstream'], r['layout']) for r in measured})}/12.",
        "",
        "## Δίνει ο compiler διαφορετικό κώδικα μέσα στο δίκτυο;",
        "",
    ]
    ident = [r for r in rows if r["code_identical"] is not None]
    md.append(f"**{sum(r['code_identical'] for r in ident)}/{len(ident)}** kernel functions έχουν ίδιες "
              "εντολές με το μετρημένο ELF. Στη σύγκριση οι διευθύνσεις γίνονται offsets και τα "
              "pc-relative γίνονται `σύμβολο+offset`. Αλλάζει μόνο η τοποθέτηση: "
              "διεύθυνση function και arrays mod 64. Λεπτομέρειες: `results/code_compare.json`.")
    md.append("")
    for tag in dict.fromkeys(r["bitstream"] for r in rows):
        md += [f"## {tag}", "",
               "| layout | layer | kernel | απομονωμένο data0 | δίκτυο kernel median (min–max) | Δ median | "
               "pad | compaction | σύνολο median | VERIFY |",
               "|---|---|---|---:|---:|---:|---:|---:|---:|---|"]
        for r in (r for r in rows if r["bitstream"] == tag):
            rng = (f"{fmt(r['network_kernel_median'])} ({fmt(r['network_kernel_min'])}–"
                   f"{fmt(r['network_kernel_max'])})") if r["network_calls"] else "—"
            md.append(f"| {LAYOUT_NAMES[r['layout']]} | {r['layer']} | `{r['kernel']}` | "
                      f"{fmt(r['isolated_cycles_data0'])} | {rng} | {fpct(r['delta_kernel_median_pct'])} | "
                      f"{fmt(r['network_pad_median'])} | "
                      f"{fmt(r['network_compact_median']) if r['layout'] == 'flat' else '—'} | "
                      f"{fmt(r['network_total_median'])} | {r['verify'] or '—'} |")
        md.append("")
        sums = []
        for layout in LAYOUT_NAMES:
            pair = [r for r in rows if r["bitstream"] == tag and r["layout"] == layout]
            if all(r["network_total_median"] for r in pair):
                sums.append((sum(r["network_total_median"] for r in pair), layout))
        if sums:
            sums.sort()
            md.append("Σύνολο conv1_2 + conv2_2 ανά εικόνα (median, με padding/compaction): " + ", ".join(
                f"{LAYOUT_NAMES[l]} {fmt(s)}" for s, l in sums) + f". Ταχύτερο: **{LAYOUT_NAMES[sums[0][1]]}**.")
            md.append("")

    md += ["## Ορθότητα", ""]
    for e in selection:
        fpga = parse_console(_ws.resource(RESULTS / f"{e['tag']}_vgg_{e['net']}.txt"))
        if not fpga:
            md.append(f"- {e['net']}: δεν έχει μετρηθεί ακόμη.")
            continue
        v = ", ".join(f"{l} {fpga['verify'][l]['result']} (max |Δ| {fpga['verify'][l]['max_abs']:.2e})"
                      for l in LAYERS if l in fpga["verify"])
        md.append(f"- {e['net']}: sentinel {fpga['sentinel']}, trap flag {fpga['trap']}, VLEN {fpga['vlen']}, "
                  f"{v}, loss {fpga['loss']}.")
    md += ["", "Ο έλεγχος τρέχει το αρχικό `fconv3d_CHx3x3_f32` του δικτύου στις ίδιες εικόνες, μετά "
           "τις timed κλήσεις, με όριο max |Δ| ≤ 1e-3. Ίδια αποτελέσματα και στο Spike, στο VLEN κάθε "
           "bitstream (`build/spike_logs/`).", ""]
    md += failure_section(selection)
    md += ["## Αρχεία", "",
           "- `results/forward_cycles.csv`: μία γραμμή ανά run × bitstream × layout × layer, κύκλοι "
           "kernel/pad/compaction/σύνολο της κάθε εικόνας, απομονωμένη τιμή, Δ%, VERIFY.",
           "- `results/network_fwd_calls.csv`: κάθε timed κλήση κάθε run σε κύκλους (round1, rerun*, και το "
           "πρώτο test run με batch 16 / He-normal, από JTAG readout).",
           "- `VERIFY_FAILURES.md`: τα λάθη του VERIFY, τι ελέγχθηκε, τι μένει ανοιχτό.",
           "- `results/network_fwd.csv`: μία γραμμή ανά bitstream × layout × layer (round1), median/min/max.",
           "- `results/round1/`, `results/rerun*/`: τα consoles του FPGA (md5-verified).",
           "- `results/diagnosis/`: JTAG dumps των FAIL (`dump_layer.py`) και Spike με ίδια δεδομένα.",
           "- `results/code_compare.json`: σύγκριση κώδικα μηχανής ανά kernel.", ""]
    (_ws.resource(RESULTS / "NETWORK_FWD.md")).write_text("\n".join(md) + "\n")
    print(f"wrote results/network_fwd.csv and results/NETWORK_FWD.md ({len(measured)}/{len(rows)} rows measured), "
          f"results/network_fwd_calls.csv ({n_calls} calls from {', '.join(runs)})")


if __name__ == "__main__":
    main()

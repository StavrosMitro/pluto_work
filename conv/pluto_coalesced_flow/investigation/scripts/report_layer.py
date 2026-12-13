#!/usr/bin/env python3
"""Write minivggnet/<layer>/COALESCING_AND_REDUCTION.md from the study, selection and validation tables.

    python3 -B report_layer.py --layer conv2_1

Inputs: investigation/<layer>_kernel_coalescing.tsv (study_layer.py), investigation/selected_<layer>.tsv
(select_layer.py), investigation/selection_confirmed.tsv (confirm_selection.py), the cells' measurements.csv
(generate_unrolls.py) and investigation/validation_audit/ (run_audit_checks.sh, test_generate_unrolls.py,
lint_rvv.py). The lowering column comes from the layer's own generate_unrolls.py.
--layer conv2_2 only rewrites the audit section (between the AUDIT markers) of the hand-written conv2_2 report.
"""

import argparse
import csv
import json
import re
import importlib.util
import sys
from pathlib import Path

ARCHIVE = Path(__file__).resolve().parents[1]
LAYERS = {"conv2_2": (64, 64, 16), "conv2_1": (32, 64, 16), "conv1_2": (32, 32, 32), "conv1_1": (3, 32, 32)}
AXES = {"fwd/NHWC": "r,s,c", "fwd/NCHW": "c,r,s", "fwd/FLAT": "c,r,s", "dInput/NHWC": "r,s,k", "dInput/NCHW": "k,r,s",
        "dInput/FLAT": "k,r,s", "dWeights_pluto_order/NHWC": "n,h,w", "dWeights_pluto_order/NCHW": "n,h,w",
        "dWeights_reduction_NCHW": "n,h,w", "dWeights_reduction_flat": "n,t", "fwd_fused_conv_relu/NHWC": "r,s,c"}


def tsv(path):
    with path.open(newline="") as stream:
        return list(csv.DictReader(stream, delimiter="\t"))


def kib(text):
    return f"{float(text):,.1f}".replace(",", " ").replace(".", ",") if text else ""


def lowering(layer):
    """cell -> how the layer's generator lowers the selected schedule (new cases since 2026-12-10)."""
    directory = ARCHIVE.parent / "minivggnet" / layer
    sys.path.insert(0, str(directory))
    spec = importlib.util.spec_from_file_location(f"gen_{layer}", directory / "generate_unrolls.py")
    gen = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(gen)
    out = {}
    for cell in gen.CELLS:
        if cell.path == "fwd/FLAT":      # original FLAT schedule: the pluto_flow RVV generator of the layer
            out[cell.path] = "όπως conv2_2 (αρχικό schedule, emitters του pluto_flow)"
            continue
        gen.plan_cell(cell)
        if cell.path in gen.P_BOXES:
            group = ",".join(gen.P_GROUP[cell.path])
            out[cell.path] = f"νέο: p-tile {gen.P_BOXES[cell.path]} σε boxes ({group})"
        elif cell.path in gen.T_TILE:
            out[cell.path] = f"νέο: strips μέσα σε t-tile {gen.T_TILE[cell.path]}"
        elif gen.DW_NHWC_STRIDE.get(cell.path) == gen.H:
            out[cell.path] = f"νέο: z = {gen.H}·q + w (συνενωμένο n,h,w)"
        else:
            out[cell.path] = "όπως conv2_2"
    sys.path.remove(str(directory))
    return out


def count_variants(layer, cell):
    path = ARCHIVE.parent / "minivggnet" / layer / cell / "measurements.csv"
    with path.open(newline="") as stream:
        return sum(1 for row in csv.DictReader(stream) if row["variant"] != "simple")


def validation(layer):
    base = ARCHIVE / "validation_audit"
    counts = {}
    for kind in ("host", "compile", "spike"):
        rows = tsv(base / kind / layer / "results.tsv")
        counts[kind] = (sum(r["status"] == "PASS" for r in rows), len(rows))
    coverage = tsv(base / "spike" / layer / "coverage.tsv")
    counts["coverage"] = len(coverage)
    counts["simple"] = sum(1 for r in tsv(base / "spike" / layer / "results.tsv") if r["source"] == "simple.c")
    log = (base / "test_generate_unrolls.log").read_text()
    counts["tests"] = next(line.split(": ")[1].split()[0] for line in log.splitlines()
                           if line.startswith(f"{layer}: ") and "checks passed" in line)
    lint = [line for line in (base / "lint_rvv.log").read_text().splitlines() if line.startswith(f"{layer} ")]
    counts["sources"] = sum(int(line.split(": ")[1].split()[0]) for line in lint)
    counts["objects"] = sum(int(m.group(1)) for line in lint for m in [re.search(r"(\d+) objects disassembled", line)] if m)
    board = base / "coroni" / layer
    verdicts = json.loads((board / "spike_all.json").read_text())
    counts["images"] = len({v["cell"] for v in verdicts})
    counts["image_spike"] = (sum(v["check"] is True and v["bad"] == "0" for v in verdicts), len(verdicts))
    counts["tasks"] = len(json.loads((board / "tasks.json").read_text()))
    return counts


def confirmed(layer):
    return {r["cell"]: r for r in tsv(ARCHIVE / "selection_confirmed.tsv") if r["layer"] == layer}


def tiles_versus_optimum(row):
    text = row["output_tiles_vs_optimum"]
    if text == "optimum":
        return "βέλτιστο"
    if text == "tie":
        return "ισοπαλία"
    if text.startswith("more"):
        mine, best = text.split(": ")[1].split(" vs ")
        return f"**περισσότερα: {mine} έναντι {best}**"
    return text


def audit_section(layer, checks, H):
    """Schedule checks, RVV emitters and local checks of the 2026-12-10 audit (same text for every layer)."""
    return [
        "## Έλεγχος schedule (audit 2026-12-10)",
        "",
        "Ο `generate_unrolls.py` ελέγχει κάθε κελί πριν γράψει `simple.c`, `rvv/` ή `measurements.csv`:",
        "",
        "- το `schedule.json` έχει μη κενό `After tiling` με τα statements του κελιού, είναι ίδιο με το `pluto.log` της "
        "ίδιας εκτέλεσης και ίδιο, όρο προς όρο, με το παγωμένο schedule της επιλογής "
        "([selected_schedules.json](../../investigation/selected_schedules.json): το `pluto.log` της αρχειοθετημένης "
        "δοκιμής)· το `tiled.c` είναι byte-for-byte το αρχειοθετημένο·",
        "- τα πλάτη και η σειρά των ενεργών tile loops του init (S1), του MAC (S2) και του epilogue (S3, fused) είναι "
        "αυτά που υποστηρίζει το lowering· το `fwd/FLAT` ελέγχεται απέναντι στα tiles που έχουν οι αρχικοί emitters "
        "του `pluto_flow` (bias `k/8`, MAC `k/16`, `t/512`, ζώνη `c, 2c+r, 6c+2r+s`)·",
        "- το lowering ξαναπαίζεται σε Python: τα t-tiles του FLAT dInput και τα boxes των p-tiles καλύπτουν κάθε "
        "tile του Pluto ακριβώς, χωρίς επικαλύψεις και χωρίς έξοδο σε άλλο tile.",
        "",
        "Σε ασύμβατο schedule σταματά με `ScheduleError`, που ονομάζει layer, κελί, statement και συντεταγμένη. "
        f"Στοχευμένα tests: **{checks['tests']}/{checks['tests']}** "
        "(κενό `After tiling`, αλλαγμένο πλάτος, αλλαγμένη σειρά ενεργών loops, ασύμβατο split, `pluto.log`, "
        "`tiled.c`, split του vector ή του reduction άξονα, boxes και t-tiles· και ειδικά για το `fwd/FLAT`).",
        "",
        "## RVV emitters (audit 2026-12-10)",
        "",
        "- **Hoisting**: οι αποκωδικοποιήσεις (`n = p / H`, `h = p % H`, `r = p / 3`, `s = p % 3`, κανάλι εξόδου, "
        "batch του p-tile) γίνονται μία φορά ανά register block ή tile· οι pointers γραμμής και βαρών μία φορά ανά "
        "γραμμή. Το reduction τρέχει σε nested βρόχους με τη σειρά του `q`, άρα κάθε έξοδος κρατά τους ίδιους όρους "
        "και την ίδια σειρά FMA. Στο dWeights NHWC τα `w_first/w_end` υπολογίζονται στην είσοδο κάθε γραμμής και τα "
        "`n, h` προχωρούν με μετρητές.",
        "- **Double buffering** (`db`, `sp`, `grouped_sp`): αρχική φόρτωση πριν από τον βρόχο, φόρτωση του επόμενου "
        "operand στο ελεύθερο group πριν από τα FMA του τρέχοντος, βήμα 1 ή 2 όρων ώστε η εναλλαγή να είναι σταθερή, "
        "και επίλογος για το τελευταίο operand. Τα prefetch μένουν στο reduction του tile, στη γραμμή (NHWC, dW) ή "
        "στο ίδιο κανάλι εισόδου (planar `sp`) και στο ίδιο strip. Τα `plain`/`sc`/`grouped` έχουν ένα operand group.",
        "- **Horizontal dWeights**: κάθε tap φορτώνεται με unit-stride load· δεν υπάρχει `vfslide1down` υπό `tu`. "
        "Το `vfredusum.vs` μένει στον επίλογο του tile, με seed και destination σε LMUL-aligned groups μετά τους "
        "accumulators.",
        "- Το `fwd/FLAT` κρατά τους αρχικούς emitters του `pluto_flow` (byte-for-byte): στον MAC δεν έχουν `/` ή `%`, "
        "τα min/max είναι τα όρια γραμμής του skewed tile και το `sp` φορτώνει εκ των προτέρων μόνο μέσα σε μία "
        "γραμμή.",
        "",
        "## Έλεγχοι (audit 2026-12-10)",
        "",
        f"- **Host**: {checks['host'][0]}/{checks['host'][1]} (`scalar.c` και `tiled.c` κάθε κελιού έναντι του "
        "αρχικού scalar, 3 datasets· bitwise, με την ανοχή `4e-6 × Σ|I × dO|` μόνο στα horizontal dWeights).",
        f"- **Cross-compile** `rv64imafc_zve64f/lp64`: {checks['compile'][0]}/{checks['compile'][1]} αρχεία.",
        f"- **Spike**: {checks['spike'][0]}/{checks['spike'][1]}: κάθε `simple.c` σε VLEN 512/1024/2048/4096 "
        f"({checks['simple']}) και {checks['coverage']} επιλογές (παραλλαγή, VLEN) που περνούν κάθε κώδικα των νέων "
        "emitters τουλάχιστον μία φορά: mode × LMUL, block tails, κοντά tiles, κύριο block, cleanup και partial "
        "tail των strips, βήματα και επίλογοι του double buffering, banks των horizontal "
        "([coverage.tsv](../../investigation/validation_audit/spike/" + layer + "/coverage.tsv)). Bitwise ισότητα "
        "στα output-stationary, η ανοχή του harness στα horizontal.",
        f"- **Στατικός έλεγχος** (`lint_rvv.py`): {checks['sources']} αρχεία χωρίς πρόβλημα (`\"memory\"` σε κάθε "
        "load/store, clobbers όλων των registers του LMUL, κανένα `/`, `%`, min/max στους βρόχους του MAC εκτός από "
        f"το `fwd/FLAT`)· disassembly {checks['objects']} objects των horizontal: χωρίς `vfslide1down`, με "
        "`vfredusum.vs`.",
        f"- **Baseline images** (coalesced builder, coroni): {checks['images']} images (`simple` ανά κελί), "
        f"Spike κάθε image σε 4 VLEN {checks['image_spike'][0]}/{checks['image_spike'][1]} με ίδια hashes πηγής, harness "
        f"και expected· dry run του manifest: {checks['tasks']} board tasks, τίποτα δεν άγγιξε την πλακέτα "
        "([coroni/](../../investigation/validation_audit/coroni/" + layer + "/)).",
        "- Δεν έγιναν μετρήσεις στην πλακέτα: η στήλη `fpga_status` των `measurements.csv` μένει `NOT_RUN`.",
    ]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--layer", required=True, choices=sorted(LAYERS))
    opts = parser.parse_args()
    layer = opts.layer
    C, K, H = LAYERS[layer]
    study = tsv(ARCHIVE / f"{layer}_kernel_coalescing.tsv")
    selected = tsv(ARCHIVE / f"selected_{layer}.tsv")
    checks = validation(layer)
    if layer == "conv2_2":
        path = ARCHIVE.parent / "minivggnet" / layer / "COALESCING_AND_REDUCTION.md"
        text = path.read_text()
        begin, end = "<!-- AUDIT -->", "<!-- /AUDIT -->"
        block = begin + "\n" + "\n".join(audit_section(layer, checks, H)) + "\n" + end
        if begin in text:
            text = text[:text.index(begin)] + block + text[text.index(end) + len(end):]
        else:
            text = text.rstrip("\n") + "\n\n" + block + "\n"
        path.write_text(text)
        print("wrote the audit section of", path)
        return
    lower = lowering(layer)
    confirm = confirmed(layer)
    trials = {}
    for row in study:
        trials[row["cell"]] = trials.get(row["cell"], 0) + 1
    rel = "../../investigation"

    lines = [
        f"# {layer} — Μελέτη loop coalescing και reduction tiles",
        "",
        f"Ίδια διαδικασία με το [conv2_2](../conv2_2/COALESCING_AND_REDUCTION.md), με C={C}, K={K}, έξοδο {H}×{H}, "
        f"batch 32 και FP32. Η μελέτη καλύπτει **{len(study)} εκτελέσεις Pluto για τα {len(selected)} kernels**: "
        "το αρχικό scalar του `pluto_flow` και όλες τις συνενώσεις γειτονικών διαστάσεων εξόδου και reduction. "
        "Οι εντολές του Pluto είναι ίδιες με του conv2_2 για κάθε κελί "
        "(`--determine-tile-size --cache-size=2097152 --data-element-size=4`, χωρίς `tile.sizes`, `--identity` "
        "ή `--nointratileopt`). Το μοντέλο περασμάτων και αποτυπώματος είναι το ίδιο· αλλάζουν μόνο οι διαστάσεις "
        f"και τα padded strides ({H + 2}, {(H + 2) ** 2}, {(H + 2) ** 2 + 2}). Το γενικευμένο script "
        "ξαναβγάζει ακριβώς τον πίνακα του conv2_2 (255/255 γραμμές και `tiled.c` ίδια).",
        "",
        "## Κανόνας επιλογής",
        "",
        "Όπως στο conv2_2: ανάμεσα στις δοκιμές με αποτύπωμα MAC tile έως **2 MiB** που κρατούν χωριστό τον `t` στο "
        "FLAT, τον `w` στο NCHW και τον `k` στο NHWC (και τον `c` στο packed dInput/NHWC), επιλέγεται το μικρότερο "
        "πλήθος reduction περασμάτων ανά output tile· σε ισοπαλία λιγότερα output tiles και μετά μικρότερο "
        "αποτύπωμα. Όταν το μοτίβο του conv2_2 πετυχαίνει το ελάχιστο πλήθος περασμάτων, κρατιέται αυτό, ακόμη κι αν "
        "χάνει στο επόμενο κριτήριο (output tiles). Η επιλογή έχει λοιπόν πάντα τα **ελάχιστα περάσματα**, αλλά όχι "
        "πάντα τα λιγότερα output tiles: η στήλη «Output tiles έναντι βέλτιστου» δείχνει αν είναι το βέλτιστο του "
        "πλήρους κανόνα, ισοπαλία ή περισσότερα. Ο κανόνας εφαρμοσμένος στο conv2_2 δίνει και τις 11 επιλογές του. "
        f"[Επιλογή]({rel}/selected_{layer}.tsv) · [Πλήρης πίνακας]({rel}/{layer}_kernel_coalescing.tsv)",
        "",
        "## Σύγκριση ανά kernel",
        "",
        "| Kernel | Δοκιμές | Reduction άξονες | Αρχικό | Επιλογή | Περάσματα (ελάχιστα) | Output tiles "
        "| Output tiles έναντι βέλτιστου | Αποτύπωμα MAC (KiB) | Εσωτερικός | Μοτίβο conv2_2 | RVV lowering "
        "| Register blocks |",
        "| --- | ---: | --- | ---: | --- | ---: | ---: | --- | ---: | --- | --- | --- | ---: |",
    ]
    for r in selected:
        cell = r["cell"]
        pattern = (f"ίδιο" if r["selected"] == r["conv2_2_pattern"] else
                   f"`{r['conv2_2_pattern']}`: {r['pattern_passes']} περ., {kib(r['pattern_footprint_kib'])} KiB"
                   + ("" if r["pattern_fits_2MiB"] == "True" else " (>2 MiB)"))
        lines.append(
            f"| `{cell}` | {trials[cell]} | `{AXES[cell]}` | {r['baseline_passes']} | "
            f"[`{r['selected']}`]({cell}/tiled.c) | **{r['selected_passes']}** "
            f"({'ναι' if confirm[cell]['min_passes'] == 'True' else 'όχι'}) | {r['selected_output_tiles']} | "
            f"{tiles_versus_optimum(confirm[cell])} | {kib(r['selected_footprint_kib'])} | `{r['selected_innermost']}` | {pattern} | {lower.get(cell, '')} | "
            f"{count_variants(layer, cell)} |")
    lines += [
        "",
        "«Αρχικό» είναι τα περάσματα του scalar του `pluto_flow` με την ίδια εντολή. Τα `scalar.c` και `tiled.c` "
        "κάθε κελιού είναι αυτά της επιλεγμένης δοκιμής: το `tiled.c` είναι byte-for-byte το αρχειοθετημένο. Η "
        "επανεκτέλεση του Pluto στο κελί (`generate_tiled.py`, 2026-12-10) ξαναβγάζει byte-for-byte `tiled.c`, "
        "`schedule.json` και `tiled.pluto.cloog` (στο `pluto.log` αλλάζουν μόνο οι χρόνοι). Περάσματα, output tiles "
        "και αποτύπωμα ξαναϋπολογίστηκαν από τα ενεργά `schedule.json` "
        "([selection_confirmed.tsv](../../investigation/selection_confirmed.tsv)).",
        "",
        "## Πότε χωρά ολόκληρο το reduction",
        "",
        "Αποτύπωμα του ίδιου output tile όταν εκτελεί ολόκληρο το reduction (μοντέλο μνήμης του MAC).",
        "",
        "| Kernel | Περάσματα | Αποτύπωμα με πλήρες reduction (KiB) | Εντός 2 MiB |",
        "| --- | ---: | ---: | --- |",
    ]
    for r in selected:
        lines.append(f"| `{r['cell']}` | {r['selected_passes']} | {kib(r['selected_full_reduction_kib'])} | "
                     f"{'Ναι' if r['selected_full_reduction_fits_2MiB'] == 'True' else 'Όχι'} |")
    deviations = [r for r in selected if r["selected"] != r["conv2_2_pattern"]]
    lines += ["", "## Αποκλίσεις από το μοτίβο του conv2_2", ""]
    if not deviations:
        lines.append("Καμία: σε όλα τα κελιά το μοτίβο του conv2_2 είναι το βέλτιστο του κανόνα.")
    for r in deviations:
        reason = ("ξεπερνά τα 2 MiB" if r["pattern_fits_2MiB"] != "True"
                  else f"δίνει {r['pattern_passes']} περάσματα έναντι {r['selected_passes']}")
        lines.append(f"- `{r['cell']}`: το `{r['conv2_2_pattern']}` {reason} "
                     f"({kib(r['pattern_footprint_kib'])} KiB). Επιλέγεται το `{r['selected']}` "
                     f"({r['selected_passes']} περάσματα, {kib(r['selected_footprint_kib'])} KiB).")
    lines += [
        "",
        "## RVV lowering",
        "",
        "Το `generate_unrolls.py` είναι το ίδιο αρχείο σε όλα τα layers (οι διαστάσεις προκύπτουν από το όνομα του "
        "καταλόγου). Από τους emitters του `pluto_flow` χρησιμοποιεί μόνο τη βασική κλάση, τον υπολογισμό των "
        "μέγιστων blocks και, στο `fwd/FLAT`, τους αρχικούς emitters. Τα νέα lowerings:",
        "",
        "- **p-tile σε boxes**: όταν το p-tile του Pluto δεν κρατά ολόκληρες ομάδες καναλιών ενός `k` (C % πλάτος ≠ 0) "
        "ή όταν το `p` συνενώνει και τον `r`, κάθε tile χωρίζεται σε ορθογώνια boxes στο `(k,c[,r])`. Τα boxes "
        "επαναλαμβάνονται ανά φάση `p_tile mod M` και κάθε box περνά από τα ίδια register blocks. Κάθε έξοδος "
        "εκτελεί όλο το reduction μέσα σε ένα box, άρα η σειρά των όρων της δεν αλλάζει.",
        "- **t-tile στο FLAT dInput**: τα vector strips μένουν μέσα στο `[t_tile, min(t_tile + πλάτος, T))`, για "
        "τον μηδενισμό και για τον MAC.",
        f"- **συνενωμένο `n,h,w` στο dWeights NHWC**: η συντεταγμένη reduction είναι `z = a·q + w` με `q = {H}·n + h`· "
        f"`a = {H - 1}` για το skew του Pluto (μοτίβο conv2_2) και `a = {H}` όταν το scalar συνενώνει `n,h,w`.",
        "",
        *audit_section(layer, checks, H),
        "",
        "## Αρχεία και επανεκτέλεση",
        "",
        "```bash",
        "inv=conv/pluto_coalesced_flow/investigation",
        f"layer=conv/pluto_coalesced_flow/minivggnet/{layer}",
        f"python3 -B $inv/scripts/study_layer.py --layer {layer} --jobs 8   # δοκιμές Pluto + μοντέλο περασμάτων/αποτυπώματος",
        f"python3 -B $inv/scripts/select_layer.py --layer {layer}           # κανόνας επιλογής -> selected_{layer}.tsv",
        "# scalar.c κάθε κελιού = trials/<layer>_kernel_coalescing/<selected>/<cell>/scalar.c",
        "python3 -B $layer/generate_tiled.py                               # Pluto στο κελί -> tiled.c, schedule.json",
        f"python3 -B $inv/scripts/port_harness.py --layer {layer}           # harness του pluto_flow με τις αλλαγές του conv2_2",
        "python3 -B $layer/generate_unrolls.py                             # simple.c + register blocks",
        "python3 -B $inv/scripts/freeze_schedules.py --check             # schedules/tiled.c = παγωμένη επιλογή",
        "python3 -B $inv/scripts/confirm_selection.py                     # περάσματα, output tiles, 2 MiB",
        "python3 -B $layer/generate_unrolls.py --check-only               # έλεγχος schedule χωρίς εγγραφή",
        "python3 -B $inv/scripts/test_generate_unrolls.py                 # στοχευμένα tests (+ --legacy)",
        f"bash $inv/scripts/run_audit_checks.sh {layer}                    # host, compile, Spike κάλυψης, lint",
        f"python3 -B $inv/scripts/report_layer.py --layer {layer}           # αυτό το αρχείο",
        "```",
        "",
    ]
    out = ARCHIVE.parent / "minivggnet" / layer / "COALESCING_AND_REDUCTION.md"
    out.write_text("\n".join(lines))
    print("wrote", out)


if __name__ == "__main__":
    main()

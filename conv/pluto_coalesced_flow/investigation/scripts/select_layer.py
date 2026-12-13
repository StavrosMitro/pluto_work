#!/usr/bin/env python3
"""Apply the conv2_2 selection rule to the coalescing study of one layer.

    python3 -B select_layer.py --layer conv2_1 [--family conv2_1_kernel_coalescing]

Rule (COALESCING_AND_REDUCTION.md of conv2_2): among the trials whose MAC footprint fits in 2 MiB and that keep the
layout's separate axis (t in FLAT, w in NCHW, k in NHWC; the packed dInput/NHWC also keeps its lane axis c),
take the fewest reduction passes per output tile; on a tie, fewer output tiles, then the smaller footprint.

The RVV generator (generate_unrolls.py) lowers the coalescing patterns chosen for conv2_2. For each cell the table
reports the rule's optimum, the conv2_2 pattern on this layer, and whether that pattern reaches the optimal pass
count (pattern_is_optimal). The selected trial is the conv2_2 pattern when it reaches the optimum (ties are resolved
towards the pattern the generator lowers), otherwise the rule's optimum and the cell is marked NEEDS_LOWERING.
Writes investigation/selected_<layer>.tsv.
"""

import argparse
import csv
from pathlib import Path

ARCHIVE = Path(__file__).resolve().parents[1]

# conv2_2's selections expressed as trials of the study family (same tiled.c as the selected conv2_2 files)
CONV2_2_PATTERN = {
    "fwd/NHWC": "nh_w_k__rsc",
    "fwd/NCHW": "nk_h_w__crs",
    "fwd/FLAT": "baseline",
    "dInput/NHWC": "nh_w_c__rs_k",
    "dInput/NCHW": "nc_h_w__krs",
    "dInput/FLAT": "nc_t__k_r_s",
    "dWeights_pluto_order/NHWC": "rs_c_k__nh_w",
    "dWeights_pluto_order/NCHW": "kc_rs__n_h_w",
    "dWeights_reduction_NCHW": "kc_rs__n_h_w",
    "dWeights_reduction_flat": "kc_rs__n_t",
    "fwd_fused_conv_relu/NHWC": "nh_w_k__rsc__last",
}


def separate_axes(cell, row):
    axes = (row["output_groups"] + " " + row["reduction_groups"]).split()
    letters = "".join(axes)
    keep = ["k"] if cell.endswith("/NHWC") else ["t"] if "t" in letters else ["w"]
    if cell == "dInput/NHWC":
        keep.append("c")
    return all(axis in axes for axis in keep)


def rank(row):
    return int(row["reduction_tiles"]), int(row["output_tiles"]), int(row["footprint_bytes"])


def kib(value):
    return f"{int(value) / 1024:.1f}" if value not in ("", None) else ""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--layer", required=True)
    parser.add_argument("--family")
    opts = parser.parse_args()
    family = opts.family or f"{opts.layer}_kernel_coalescing"
    with (ARCHIVE / f"{family}.tsv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream, delimiter="\t") if r["variant"] != "active"]
    out = []
    for cell, pattern in CONV2_2_PATTERN.items():
        trials = [r for r in rows if r["cell"] == cell]
        if not trials:
            continue
        baseline = next(r for r in trials if r["variant"] == "baseline")
        fitting = [r for r in trials if r.get("reduction_tiles") and r["fits_2MiB"] == "True" and separate_axes(cell, r)]
        best = min(fitting, key=rank)
        ties = sorted(r["variant"] for r in fitting if int(r["reduction_tiles"]) == int(best["reduction_tiles"]))
        same = next((r for r in trials if r["variant"] == pattern), None)
        optimal = bool(same and same.get("reduction_tiles") and same["fits_2MiB"] == "True"
                       and int(same["reduction_tiles"]) == int(best["reduction_tiles"]))
        chosen = same if optimal else best
        out.append(dict(
            cell=cell, baseline_passes=baseline.get("reduction_tiles", ""),
            baseline_footprint_kib=kib(baseline.get("footprint_bytes")),
            rule_optimum=best["variant"], rule_passes=best["reduction_tiles"], rule_output_tiles=best["output_tiles"],
            rule_footprint_kib=kib(best["footprint_bytes"]), optimal_ties=" ".join(ties),
            conv2_2_pattern=pattern, pattern_passes=(same or {}).get("reduction_tiles", ""),
            pattern_output_tiles=(same or {}).get("output_tiles", ""),
            pattern_footprint_kib=kib((same or {}).get("footprint_bytes")),
            pattern_fits_2MiB=(same or {}).get("fits_2MiB", ""), pattern_is_optimal=optimal,
            selected=chosen["variant"], selected_passes=chosen["reduction_tiles"],
            selected_output_tile=chosen["output_tile"], selected_output_tiles=chosen["output_tiles"],
            selected_footprint_kib=kib(chosen["footprint_bytes"]),
            selected_full_reduction_kib=kib(chosen["full_reduction_bytes"]),
            selected_full_reduction_fits_2MiB=chosen["full_reduction_fits_2MiB"],
            selected_innermost=chosen["innermost"], selected_tiled_schedule=chosen["tiled_schedule"],
            selected_tiled_c=chosen["archived_tiled_c"],
            status="OK" if optimal else "NEEDS_LOWERING"))
    path = ARCHIVE / f"selected_{opts.layer}.tsv"
    with path.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=list(out[0]), delimiter="\t", lineterminator="\n")
        writer.writeheader()
        writer.writerows(out)
    for r in out:
        print(f"{r['cell']:28s} base={r['baseline_passes']:>5} rule={r['rule_passes']:>4} ({r['rule_optimum']}) "
              f"pattern={r['pattern_passes']:>4} fp={r['pattern_footprint_kib']:>8}KiB fits={r['pattern_fits_2MiB']:5} "
              f"-> {r['selected']} [{r['status']}]")
    print("wrote", path)


if __name__ == "__main__":
    main()

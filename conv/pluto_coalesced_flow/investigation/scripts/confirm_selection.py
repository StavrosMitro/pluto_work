#!/usr/bin/env python3
"""Recompute reduction passes, output tiles and the 2 MiB footprint of the 41 active selections from the active
schedule.json files, and compare them with the selection tables.

    python3 -B investigation/scripts/confirm_selection.py

For every cell: the trial of the selection (selected_<layer>.tsv; conv2_2: the conv2_2 pattern trials of the study
family, whose tiled.c is byte-identical to the active one) is measured with study_layer.measure() on the MAC band of
the active schedule.json. The table then states separately
- min_passes: the selection has the fewest reduction passes among the fitting trials that keep the separate axis;
- output_tiles_vs_optimum: on that pass count, whether it also has the fewest output tiles ("optimum"), ties on them
  ("tie") or has more output tiles than the rule's optimum ("more: n vs m", kept because the generator lowers the
  conv2_2 pattern);
- fits_2MiB of the MAC tile footprint and of the full reduction.
Writes investigation/selection_confirmed.tsv.
"""

import csv
import filecmp
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import study_layer as S                         # noqa: E402
from select_layer import CONV2_2_PATTERN, separate_axes   # noqa: E402

ARCHIVE = Path(__file__).resolve().parents[1]
LAYERS = ("conv2_2", "conv2_1", "conv1_2", "conv1_1")


def pluto_body(path):
    """The code Pluto generated (from its iterator declarations on); before it come the declarations and the
    preparation code of scalar.c."""
    text = path.read_text()
    return text[text.index("  int t1"):]


def table(path):
    with path.open(newline="") as stream:
        return list(csv.DictReader(stream, delimiter="\t"))


def main():
    out, failures = [], []
    for layer in LAYERS:
        S.set_layer(layer)
        S.output_shapes.cache_clear()            # the caches of study_layer are not keyed by layer
        S.full_reduction_shape.cache_clear()
        family = {(r["cell"], r["variant"]): r for r in table(ARCHIVE / f"{layer}_kernel_coalescing.tsv")}
        if layer == "conv2_2":
            # conv2_2 dInput/NHWC is the packed RSKC flow, studied in its own family (dinput_nhwc_packed_flow)
            family = {key: r for key, r in family.items() if key[0] != "dInput/NHWC"}
            family.update({("dInput/NHWC", r["variant"]): dict(r, cell="dInput/NHWC")
                           for r in table(ARCHIVE / "dinput_nhwc_packed_flow.tsv")})
        if layer == "conv2_2":
            selected = {cell: variant for cell, variant in CONV2_2_PATTERN.items()}
        else:
            selected = {r["cell"]: r["selected"] for r in table(ARCHIVE / f"selected_{layer}.tsv")}
        for kernel in S.KERNELS:
            if kernel.path not in selected:
                continue
            active = S.LAYER / kernel.path
            if not active.is_dir():
                continue
            variant = selected[kernel.path]
            trial = next(t for t in S.trials(kernel) if t.name == variant)
            directory = trial.directory
            if layer == "conv2_2" and kernel.path == "dInput/NHWC":
                directory = ARCHIVE / "trials/dinput_nhwc_packed_flow" / variant / kernel.path
            same_tiled = filecmp.cmp(directory / "tiled.c", active / "tiled.c", shallow=False)
            same_body = pluto_body(directory / "tiled.c") == pluto_body(active / "tiled.c")
            phases = json.loads((active / "schedule.json").read_text())
            statement = "S1" if kernel.horizontal else "S2"
            tiled = phases["After tiling"][statement]
            final = phases[list(phases)[-1]][statement]
            m = S.measure(trial, tiled, final)
            recorded = family[(kernel.path, variant)]
            same = (int(recorded["reduction_tiles"]) == m["reduction_tiles"]
                    and int(recorded["output_tiles"]) == m["output_tiles"]
                    and int(recorded["footprint_bytes"]) == m["footprint_bytes"])
            fitting = [r for (cell, _), r in family.items() if cell == kernel.path and r.get("reduction_tiles")
                       and r["fits_2MiB"] == "True" and separate_axes(cell, r) and r["variant"] != "active"]
            min_passes = min(int(r["reduction_tiles"]) for r in fitting)
            on_min = [r for r in fitting if int(r["reduction_tiles"]) == min_passes]
            best_tiles = min(int(r["output_tiles"]) for r in on_min)
            if m["reduction_tiles"] != min_passes:
                tiles = "n/a"
            elif m["output_tiles"] > best_tiles:
                tiles = f"more: {m['output_tiles']} vs {best_tiles}"
            elif sum(int(r["output_tiles"]) == best_tiles for r in on_min) > 1:
                tiles = "tie"
            else:
                tiles = "optimum"
            row = dict(layer=layer, cell=kernel.path, selected=variant, passes=m["reduction_tiles"],
                       min_passes=m["reduction_tiles"] == min_passes, rule_min_passes=min_passes,
                       output_tiles=m["output_tiles"], output_tiles_vs_optimum=tiles,
                       footprint_kib=f"{m['footprint_bytes'] / 1024:.1f}", fits_2MiB=m["fits_2MiB"],
                       full_reduction_kib=f"{m['full_reduction_bytes'] / 1024:.1f}",
                       full_reduction_fits_2MiB=m["full_reduction_fits_2MiB"],
                       study_trial_tiled_c=("byte-identical" if same_tiled else
                                            "same Pluto body" if same_body else "different"),
                       matches_study=same)
            out.append(row)
            if not (same and same_body and m["fits_2MiB"]):
                failures.append(row)
    path = ARCHIVE / "selection_confirmed.tsv"
    with path.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=list(out[0]), delimiter="\t", lineterminator="\n")
        writer.writeheader()
        writer.writerows(out)
    for r in out:
        print(f"{r['layer']} {r['cell']:28s} {r['selected']:22s} passes={r['passes']:>3} (min {r['rule_min_passes']}) "
              f"tiles={r['output_tiles']:>5} [{r['output_tiles_vs_optimum']}] {r['footprint_kib']:>7} KiB "
              f"fits={r['fits_2MiB']} study={r['matches_study']} tiled.c={r['study_trial_tiled_c']}")
    print(f"{len(out) - len(failures)}/{len(out)} selections confirmed; wrote {path.relative_to(ARCHIVE.parent)}")
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()

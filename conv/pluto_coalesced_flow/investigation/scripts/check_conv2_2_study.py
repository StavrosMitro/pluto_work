#!/usr/bin/env python3
"""Check the baseline, active and shortlisted tiled conv2_2 schedules."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import csv
from pathlib import Path
import shlex
import subprocess
from tempfile import TemporaryDirectory

from study_conv2_2 import ARCHIVE, FAMILY, KERNELS, LAYER, loop_names, write_tsv
from verify import HOST, OLD_FLOW, REF_NAMES

CHECK_FAMILY = f"{FAMILY}_checks"


def group_rank(row):
    return int(row["reduction_tiles"]), int(row["output_tiles"]), int(row["footprint_bytes"]), row["variant"]


def preserves_mac_axis(kernel, row):
    tiled_axis = row["innermost"]
    groups = tuple(row["output_groups"].split())
    native = dict(zip(loop_names(groups, ("p", "x", "z")), groups))
    return (native.get(tiled_axis, "").endswith(kernel.vector)
            and int(row["marked_mac_sites"]) == int(row["mac_sites"]) > 0)


def candidates(kernel, rows):
    axes = kernel.output + kernel.reduction
    separate = "k" if kernel.path.endswith("/NHWC") else "t" if "t" in axes else "w"
    fitting = [row for row in rows if row["fits_2MiB"] == "True" and row["reduction_tiles"]
               and separate in (row["output_groups"] + " " + row["reduction_groups"]).split()]
    if not fitting:
        return {}
    choices = {"fewest_passes": min(fitting, key=group_rank)}
    coalesced = [row for row in fitting if any(len(group) > 1 for group in
                                              (row["output_groups"] + " " + row["reduction_groups"]).split())]
    if coalesced:
        choices["fewest_passes_coalesced"] = min(coalesced, key=group_rank)
    if kernel.horizontal:
        compatible = [row for row in fitting if {"r", "s"} <= set(row["output_groups"].split())]
        if compatible:
            choices["keeps_taps_separate"] = min(compatible, key=group_rank)
    else:
        compatible = [row for row in fitting if preserves_mac_axis(kernel, row)]
        if kernel.fused:
            compatible = [row for row in compatible if row["relu_shares_mac_loop"] == "True"]
        if compatible:
            choices["marks_output_axis"] = min(compatible, key=group_rank)
        literal_axis = [row for row in compatible if row["innermost"] == kernel.vector]
        if literal_axis:
            choices["keeps_output_axis_separate"] = min(literal_axis, key=group_rank)
    return choices


def check(kernel, row, labels, work, ref):
    source = ARCHIVE / row["archived_tiled_c"]
    binary = work / row["variant"]
    check_log = source.with_name("check.log.txt")
    defines = ["-DCHECK_KERNEL=forward_relu"] if kernel.path == "fwd/NHWC" else []
    commands = [
        [*HOST, *defines, "-DDATASETS=3", source, LAYER / kernel.path / "harness/check.c", ref, "-lm", "-o", binary],
        [binary],
    ]
    recorded = []
    errors = None
    with check_log.open("w") as log:
        for arguments in commands:
            args = list(map(str, arguments))
            recorded.append(shlex.join(args))
            try:
                result = subprocess.run(args, stdout=log, stderr=subprocess.STDOUT, timeout=360)
            except subprocess.TimeoutExpired:
                errors = "TIMEOUT"
                break
            if result.returncode:
                errors = f"EXIT_{result.returncode}"
                break
    outcome = errors or ("PASS" if "CHECK PASS" in check_log.read_text() else "FAIL")
    updated = dict(cell=kernel.path, variant=row["variant"], selection=" ".join(labels),
                   status=outcome, check_log=check_log.relative_to(ARCHIVE).as_posix())
    print(kernel.path, row["variant"], outcome, flush=True)
    return updated, [(source.parent, result) for result in recorded]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jobs", type=int, default=5)
    opts = parser.parse_args()
    with (ARCHIVE / f"{FAMILY}.tsv").open(newline="") as stream:
        all_rows = list(csv.DictReader(stream, delimiter="\t"))
    selection = []
    logs = []
    with TemporaryDirectory(prefix="conv2-2-study-check-") as directory:
        root = Path(directory)
        jobs = []
        for kernel in KERNELS:
            rows = [row for row in all_rows if row["cell"] == kernel.path and row["archived_tiled_c"]]
            selected = {row["variant"]: (row, [row["variant"]]) for row in rows if row["variant"] in ("baseline", "active")}
            for label, row in candidates(kernel, rows).items():
                _, labels = selected.setdefault(row["variant"], (row, []))
                labels.append(label)
            work = root / kernel.path
            work.mkdir(parents=True, exist_ok=True)
            ref = work / "ref.o"
            defines = [f"-D{name}" for name in REF_NAMES[kernel.path]]
            compile_ref = [*HOST, *defines, "-c", str(OLD_FLOW / kernel.path / "scalar.c"), "-o", str(ref)]
            subprocess.run(compile_ref, check=True, timeout=120)
            logs.append((OLD_FLOW / kernel.path, shlex.join(compile_ref)))
            jobs.extend((kernel, row, labels, work, ref) for row, labels in selected.values())
        with ThreadPoolExecutor(max_workers=opts.jobs) as pool:
            for info, entries in pool.map(lambda job: check(*job), jobs):
                selection.append(info)
                logs.extend(entries)

    write_tsv(ARCHIVE / f"{CHECK_FAMILY}.tsv", selection)
    results = {(row["cell"], row["variant"]): row["status"] for row in selection}
    for row in all_rows:
        row["host_check"] = results.get((row["cell"], row["variant"]), "")
    write_tsv(ARCHIVE / f"{FAMILY}.tsv", all_rows)

    manifest = ARCHIVE / "commands.tsv"
    statuses = {str(Path(row["check_log"]).parent): row["status"] for row in selection}
    with manifest.open(newline="") as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        columns = reader.fieldnames
        commands = [row for row in reader if row["experiment"] != CHECK_FAMILY]
    for row in commands:
        if row["experiment"] == FAMILY:
            row["validation"] = statuses.get(row["archive_cwd"], "")
    for source, cmd in logs:
        commands.append(dict(experiment=CHECK_FAMILY, archive_cwd=str(source.relative_to(ARCHIVE))
                             if source.is_relative_to(ARCHIVE) else "",
                             original_cwd=str(Path.cwd()), command_source="recorded", command=cmd))
    # Keep one reproduction entry for each study driver.
    for script in ("study_conv2_2.py", Path(__file__).name):
        commands.append(dict(experiment=CHECK_FAMILY, archive_cwd="scripts", original_cwd=str(Path.cwd()),
                             command_source="reproduction",
                             command=shlex.join(["python3", "-B", str(ARCHIVE / "scripts" / script)])))
    with manifest.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=columns, delimiter="\t", lineterminator="\n")
        writer.writeheader()
        writer.writerows(commands)


if __name__ == "__main__":
    main()

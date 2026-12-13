#!/usr/bin/env python3
"""Compare FLAT output index orders with a separate t loop and the same storage order."""

from concurrent.futures import ThreadPoolExecutor
import csv
from itertools import product
import shlex
import shutil
import subprocess

from study_conv2_2 import (
    ARCHIVE, KERNELS, LAYER, Trial, case_source, command, measure, partitions, schedule, vector_stats, write_tsv,
)

FAMILY = "conv2_2_flat_output_views"
ROOT = ARCHIVE / "trials" / FAMILY


def prepare():
    for kernel in KERNELS:
        if kernel.path not in ("fwd/FLAT", "dInput/FLAT"):
            continue
        channel = kernel.output[1]
        array = kernel.entry_array
        views = (("batch_first", "native"), ("channel_first", "native"), ("channel_first", "linear"))
        for (order, view), reduction in product(views, partitions(kernel.reduction, "")):
            output = (("n" + channel) if order == "batch_first" else (channel + "n"), "t")
            trial = Trial(kernel, "__".join((order, view, "_".join(reduction))), output, reduction)
            text = case_source(trial)
            n, c = ("p / 64", "p % 64") if order == "batch_first" else ("p % 32", "p / 32")
            if view == "native":
                access = f"{array}[{n}][{c}][t]"
                text = text.replace(f"float {array}[2048][288];", f"float {array}[32][64][288];")
            else:
                access = f"{array}[64 * ({n}) + {c}][t]"
            text = text.replace(f"{array}[p][t]", access)
            group = ROOT / trial.name
            work = group / kernel.path
            work.mkdir(parents=True, exist_ok=True)
            for header in LAYER.glob("*.h"):
                shutil.copyfile(header, group / header.name)
            (work / "scalar.c").write_text(text)
            yield trial, work


def run(job):
    trial, work = job
    flags = command(trial.kernel)
    proc = subprocess.run(flags, cwd=work, capture_output=True, text=True, timeout=60)
    (work / "pluto.log.txt").write_text(proc.stdout + proc.stderr)
    output = work / "tiled.c"
    row = dict(cell=trial.kernel.path, variant=trial.name, output_groups=" ".join(trial.output),
               reduction_groups=" ".join(trial.reduction), rvv_axis="t", pluto_exit=proc.returncode,
               archived_tiled_c=output.relative_to(ARCHIVE).as_posix() if output.exists() else "")
    if proc.returncode == 0 and output.exists():
        tiled, final = schedule(proc.stdout, 2)
        row.update(tiled_schedule=", ".join(tiled), final_schedule=", ".join(final))
        row.update(measure(trial, tiled, final))
        row.update(vector_stats(output.read_text(), trial.kernel.entry_array))
    record = dict(experiment=FAMILY, archive_cwd=work.relative_to(ARCHIVE).as_posix(), original_cwd=str(work),
                  c_output="tiled.c" if output.exists() else "", pluto_exit=proc.returncode,
                  command_source="recorded", command=shlex.join(flags))
    return row, record


def main():
    jobs = list(prepare())
    with ThreadPoolExecutor(max_workers=5) as pool:
        results = list(pool.map(run, jobs))
    write_tsv(ARCHIVE / f"{FAMILY}.tsv", [row for row, _ in results])
    manifest = ARCHIVE / "commands.tsv"
    with manifest.open() as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        headers = reader.fieldnames
        commands = [row for row in reader if row["experiment"] != FAMILY]
    with manifest.open("w") as stream:
        writer = csv.DictWriter(stream, fieldnames=headers, delimiter="\t", lineterminator="\n")
        writer.writeheader()
        writer.writerows(commands + [record for _, record in results])
    print(f"{len(results)} FLAT output views checked")


if __name__ == "__main__":
    main()

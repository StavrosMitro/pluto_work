#!/usr/bin/env python3
"""Check one NCHWc group with scalar RVV operations and the existing reference.

    python3 fpga/check_nchwc_host.py conv1_2_B16 [--vlen 2048]
Checks generated C semantics at gcc -O0, not vector hardware/coherence.
"""
import argparse
import datetime
from pathlib import Path
import re
import subprocess
import tempfile
from zoneinfo import ZoneInfo

from check_stream_host import memory_limit, scalarize


HERE = Path(__file__).resolve().parent
NCHWC = HERE.parent / "nchwc"


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("group")
    ap.add_argument("--vlen", type=int, default=2048, choices=(128, 256, 512, 1024, 2048, 4096, 8192))
    ap.add_argument("--all-lmul", action="store_true",
                    help="check even redundant LMULs in the scalar host model (not an FPGA run)")
    args = ap.parse_args()
    group = re.fullmatch(r"(conv1_2|conv2_2)_B(8|16|32|64)", args.group)
    if not group or not (NCHWC / "kernels" / args.group).is_dir():
        ap.error("unknown NCHWc group")
    channels, spatial, checksum = (32, 32, -6895) if group[1] == "conv1_2" else (64, 16, -1477)
    stamp = datetime.datetime.now(ZoneInfo("Europe/Athens")).strftime("%Y%m%d_%H%M%S_%f")
    checks = HERE / "host_checks"
    checks.mkdir(exist_ok=True)
    out = Path(tempfile.mkdtemp(prefix=stamp + "_", dir=checks))
    main_c = (NCHWC / "main.c").read_text()
    main_c = main_c.replace('asm volatile("fence; csrr %0, cycle" : "=r"(c));', 'c = 0;')
    main_c = main_c.replace('asm volatile("fence; csrr %0, cycle" : "=r"(c) :: "memory");', 'c = 0;')
    main_c = re.sub(r'asm volatile\("vsetvli %0, zero, e" SEWS ", m(\d), ta, ma" : "=r"\(v(\d)\)\);',
                    lambda m: f"v{m[2]} = HOST_VLEN / 32 * {m[1]};", main_c)
    if "asm volatile" in main_c:
        raise ValueError("Untranslated inline assembly in main.c")
    if args.all_lmul:
        assignment = "skipped[i] = !lmul_adds_vl(dse_kernels[i].lmul, vlmax1);"
        if main_c.count(assignment) != 1:
            raise ValueError("Cannot disable the LMUL filter in the host-only check")
        main_c = main_c.replace(assignment, "skipped[i] = 0;")
    (out / "main.c").write_text(main_c)
    for path in sorted((NCHWC / "kernels" / args.group).glob("*.c")):
        (out / path.name).write_text(scalarize(path.read_text()))
    command = ["gcc", "-O0", "-std=gnu99", "-DARA_LINUX=1", "-DSEW=32", f"-DHOST_VLEN={args.vlen}",
               f"-DLC={channels}", f"-DLK={channels}", f"-DLP={spatial}", f"-DLQ={spatial}",
               f"-DBLK={group[2]}", f"-DREF_CHECKSUM={checksum}", "-I", str(NCHWC), "-o", str(out / "check")]
    command += [str(p) for p in sorted(out.glob("*.c"))]
    (out / "command.txt").write_text("\n".join(command) + "\n")
    with (out / "build.log").open("w") as log:
        subprocess.run(command, stdout=log, stderr=subprocess.STDOUT, check=True,
                       preexec_fn=memory_limit, timeout=120)
    result = subprocess.run([str(out / "check")], capture_output=True, text=True,
                            preexec_fn=memory_limit, timeout=120)
    (out / "result.log").write_text(result.stdout + result.stderr)
    print(result.stdout, end="")
    print(f"Artifacts: {out}")
    raise SystemExit(result.returncode)


if __name__ == "__main__":
    main()

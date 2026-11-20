#!/usr/bin/env python3
"""Run a bounded selection of the flat image by patching DDR kernel tables.

The production file, instruction bytes and link addresses stay unchanged. Only
kernel counts and selected table entries change in DDR while reset is asserted.
Results are diagnostic, not benchmark ranking inputs.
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
import hashlib
import json
from pathlib import Path
import re
from workspace_paths import subprocess
import struct
import time

HERE = _ws.resource(_workspace_root / 'tools/fpga')
NM = "/home/stavros/ara/install/riscv-llvm/bin/llvm-nm"
XSDB = "/tools/Xilinx/Vivado_Lab/2021.1/bin/xsdb"


def board_step(command, marker, timeout):
    log = _ws.resource(_workspace_root / 'results/conv/fpga/logs/screen.log')
    offset = log.stat().st_size
    subprocess.run(["screen", "-S", "board", "-X", "stuff", command + "\r"], check=True)
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        data = log.read_bytes()[offset:].replace(b"\r", b"").decode(errors="replace")
        if re.search(r"^" + re.escape(marker) + r"$", data, re.M):
            return data
        time.sleep(1)
    raise SystemExit("Diagnostic wrapper did not return; inspect board before continuing")


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("tag", choices=("L2_V256", "L4_V512", "L4_V2048"))
    ap.add_argument("--pluto", type=int, default=0)
    ap.add_argument("--generated", type=int, default=0)
    ap.add_argument("--start-pluto", type=int, default=0)
    ap.add_argument("--start-generated", type=int, default=0)
    ap.add_argument("--timeout", type=int, default=30)
    args = ap.parse_args()
    if not (0 <= args.start_pluto <= args.start_pluto + args.pluto <= 397
            and 0 <= args.start_generated <= args.start_generated + args.generated <= 71
            and 0 < args.timeout <= 120):
        ap.error("invalid counts or diagnostic timeout")
    name = f"flat_probe_p{args.pluto}_g{args.generated}"
    if args.start_pluto or args.start_generated:
        name += f"_s{args.start_pluto}_{args.start_generated}"
    stem = f"{args.tag}_{name}"
    symbols = {}
    for line in subprocess.check_output([NM, "-n", str(_ws.resource(_workspace_root / 'artifacts/conv/fpga/bin/flat_conv1_2.elf'))], text=True).splitlines():
        fields = line.split()
        if len(fields) == 3:
            symbols[fields[2]] = int(fields[0], 16)
    image = (_ws.resource(_workspace_root / 'artifacts/conv/fpga/bin/flat_conv1_2.fpga.bin')).read_bytes()
    expected = hashlib.md5(image).hexdigest()
    expected_names = []
    for table, total, start, count, count_symbol in (
            ("dse_pluto_kernels", 397, args.start_pluto, args.pluto, "dse_num_pluto_kernels"),
            ("dse_gen_kernels", 71, args.start_generated, args.generated, "dse_num_gen_kernels")):
        if symbols[count_symbol] - symbols[table] != total * 48:
            raise SystemExit("Kernel table layout differs from the expected RV64 layout")
        for index in range(start, start + count):
            pointer = struct.unpack_from("<Q", image, symbols[table] - 0x40000000 + index * 48)[0]
            begin = pointer - 0x40000000
            expected_names.append(image[begin:image.index(b"\0", begin)].decode("ascii"))
    subprocess.run(["bash", str(_ws.resource(_workspace_root / 'tools/fpga/run_board.sh')), "program", args.tag], check=True)
    remote = f"/mnt/sd/conv/results/{stem}.txt"
    end = f"PROBE_END_{stem}"
    staged = f"PROBE_STAGED_{stem}"
    data = board_step(
        "md5sum /mnt/sd/conv/flat_conv1_2.fpga.bin; "
        "sh /mnt/sd/k4_app_prep.sh /mnt/sd/conv/flat_conv1_2.fpga.bin "
        f"> {remote}.prep 2>&1; "
        f"grep -E 'LOAD_EXIT|K4_APP_PREP_DONE|FATAL' {remote}.prep; "
        "echo PROBE_RESET=$(cat /sys/class/gpio/gpio412/value); "
        f"echo {staged}", staged, 60)
    if (f"{expected}  /mnt/sd/conv/flat_conv1_2.fpga.bin" not in data
            or "LOAD_EXIT=0 " not in data or "K4_APP_PREP_DONE" not in data
            or "\nPROBE_RESET=1\n" not in data):
        raise SystemExit("Diagnostic staging/MD5/reset validation failed")
    patches = []
    for table, start, count in (("dse_pluto_kernels", args.start_pluto, args.pluto),
                                ("dse_gen_kernels", args.start_generated, args.generated)):
        if start and count:
            # sizeof(dse_kernel_t) == 48 in this RV64 image. Copy existing
            # entries to the table's start; instruction and data addresses
            # inside those entries remain exactly as in the original image.
            address = symbols[table]
            begin = address - 0x40000000 + start * 48
            patches.append((table, address, image[begin:begin + count * 48]))
    if patches:
        directory = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs/probes') / stem)
        directory.mkdir(parents=True, exist_ok=True)
        tcl = ["connect -url tcp:127.0.0.1:3121", "targets 5"]
        checks = []
        for table, address, content in patches:
            source, readback = _ws.resource(directory / f"{table}.bin"), _ws.resource(directory / f"{table}.readback.bin")
            source.write_bytes(content)
            tcl.extend([f"mwr -force -bin -file {{{source}}} 0x{address:X} {len(content)//4}",
                        f"mrd -force -bin -file {{{readback}}} 0x{address:X} {len(content)//4}"])
            checks.append((readback, content))
        tcl.append("disconnect")
        script = _ws.resource(directory / "select.tcl")
        script.write_text("\n".join(tcl) + "\n")
        with (_ws.resource(directory / "xsdb.log")).open("w") as output:
            subprocess.run([XSDB, "-no-ini", str(script)], stdout=output, stderr=subprocess.STDOUT, check=True)
        for readback, content in checks:
            if readback.read_bytes() != content:
                raise SystemExit("JTAG table readback differs; core remains in reset")
    data += board_step(
        f"devmem 0x{symbols['dse_num_pluto_kernels']:X} 32 {args.pluto}; "
        f"devmem 0x{symbols['dse_num_gen_kernels']:X} 32 {args.generated}; "
        f"sh /mnt/sd/k4_app_poll.sh {args.timeout}; "
        f"/mnt/sd/conv/condump > {remote}; "
        "echo 1 > /sys/class/gpio/gpio412/value; sync; "
        f"echo {end}", end, args.timeout + 60)
    (_ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs') / f"{stem}.board.txt")).write_text(data)
    if f"{expected}  /mnt/sd/conv/flat_conv1_2.fpga.bin" not in data or "K4_APP_PREP_DONE" not in data:
        raise SystemExit("Diagnostic staging/MD5 validation failed")
    if "POLL_DONE" not in data:
        raise SystemExit("Diagnostic table selection failed before execution; core remains in reset")
    subprocess.run(["python3", str(_ws.resource(_workspace_root / 'tools/fpga/fetch_results.py')), args.tag, name], check=True)
    result = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results') / f"{stem}.txt")
    result_text = result.read_text()
    if "still running/hung after " not in data:
        actual_names = re.findall(r"^(\w+) (?:PASS|FAIL) \d+ \d+ -?\d+$", result_text, re.M)
        if actual_names != expected_names:
            raise SystemExit("Probe output kernel names differ from the selected original table entries")
    record = dict(tag=args.tag, binary="flat_conv1_2", binary_md5_before_patch=expected,
                  pluto_count=args.pluto, generated_count=args.generated,
                  pluto_start=args.start_pluto, generated_start=args.start_generated,
                  execution_timeout_seconds=args.timeout,
                  timed_out="still running/hung after " in data,
                  result_md5=hashlib.md5(result.read_bytes()).hexdigest(),
                  selected_kernels=expected_names,
                  note="Diagnostic DDR table selection only; excluded from benchmark rankings.")
    (_ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results') / f"{stem}.json")).write_text(json.dumps(record, indent=2) + "\n")
    print(json.dumps({k: v for k, v in record.items() if k != "selected_kernels"}), flush=True)


if __name__ == "__main__":
    main()

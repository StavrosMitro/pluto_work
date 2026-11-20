#!/usr/bin/env python3
"""Deploy current FPGA binaries over PSU JTAG and the board UART.

The Linux RAM map must exclude 0x4e000000..0x4f000000. The CVA6 core must
remain in reset. A tiny read-only mmap helper copies staged bytes to SD;
each staged file is MD5-verified before replacing any deployed file.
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

import datetime
import hashlib
import json
from pathlib import Path
import re
from workspace_paths import subprocess
import sys
import time
import uuid

from probe_flat import board_step

HERE = _ws.resource(_workspace_root / 'tools/fpga')
XSDB = "/tools/Xilinx/Vivado_Lab/2021.1/bin/xsdb"
BASE = 0x4e000000


def step(command, timeout=20):
    token = "DEPLOY_" + uuid.uuid4().hex
    command += "; echo " + token
    # screen's `stuff` silently drops oversized command strings.
    if len(command) > 500:
        raise ValueError("UART command exceeds the bounded transfer size")
    return board_step(command, token, timeout)


def main():
    stamp = datetime.datetime.now().strftime("%Y%m%d_%H%M%S")
    out = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs/deploy') / stamp)
    out.mkdir(parents=True)
    reset = step("echo 1 > /sys/class/gpio/gpio412/value; echo RESET=$(cat /sys/class/gpio/gpio412/value)")
    if "\nRESET=1\n" not in reset:
        raise RuntimeError("Core is not held in reset")
    memory = step("cat /proc/iomem")
    for first, last in re.findall(r"^([0-9a-f]+)-([0-9a-f]+) : System RAM$", memory, re.M):
        if int(first, 16) < 0x4f000000 and int(last, 16) >= BASE:
            raise RuntimeError("Staging region overlaps Linux RAM")
    helper = (_ws.resource(_workspace_root / 'experiments/fpga/memread')).read_bytes()
    step(": > /tmp/conv_memread")
    for start in range(0, len(helper), 40):
        # screen's command parser consumes backslash escapes before the
        # terminal receives the shell command. Protect the printf escapes.
        octal = "".join("\\\\%03o" % b for b in helper[start:start + 40])
        step("printf '" + octal + "' >> /tmp/conv_memread")
    expected_helper = hashlib.md5(helper).hexdigest()
    if expected_helper + "  /tmp/conv_memread" not in step("md5sum /tmp/conv_memread"):
        raise RuntimeError("Helper transfer hash mismatch")
    step("chmod 700 /tmp/conv_memread")
    negative = step("/tmp/conv_memread 0 1 >/dev/null; echo NEGATIVE_EXIT=$?")
    if "\nNEGATIVE_EXIT=1\n" not in negative:
        raise RuntimeError("Read-only helper failed its bounds check")
    print("DEPLOY_HELPER_READY", flush=True)
    names = ["flat_conv1_2_200", "nchw_conv1_2_200", "flat_conv2_2_100", "nchw_conv2_2_100"]
    names += sorted(p.name.removesuffix(".fpga.bin") for p in _ws.glob_paths(_ws.resource(_workspace_root / 'experiments/fpga/bin'), "nchwc_conv*.fpga.bin"))
    paths = [_ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/bin') / (name + ".fpga.bin")) for name in names]
    paths += [_ws.resource(_workspace_root / 'tools/fpga/conv_run.sh'), _ws.resource(_workspace_root / 'artifacts/conv/fpga/bin/md5sums.txt')]
    bundle = bytearray()
    files = []
    for path in paths:
        bundle.extend(b"\0" * (-len(bundle) % 4096))
        data = path.read_bytes()
        files.append(dict(name=path.name, address=BASE + len(bundle), size=len(data),
                          md5=hashlib.md5(data).hexdigest()))
        bundle.extend(data)
    bundle.extend(b"\0" * (-len(bundle) % 4))
    if len(bundle) > 0x1000000:
        raise ValueError("Staging bundle is too large")
    payload = _ws.resource(out / "payload.bin")
    payload.write_bytes(bundle)
    tcl = _ws.resource(out / "stage.tcl")
    tcl.write_text("connect -url tcp:127.0.0.1:3121\nafter 1000\ntargets -set -filter {name =~ \"PSU\"}\n"
                   f"mwr -force -bin -file {{{payload}}} 0x{BASE:X} {len(bundle)//4}\n"
                   "disconnect\n")
    with (_ws.resource(out / "xsdb.log")).open("w") as log:
        subprocess.run([XSDB, "-no-ini", str(tcl)], stdout=log, stderr=subprocess.STDOUT,
                       check=True, timeout=180)
    print(f"DEPLOY_DDR_STAGED {len(bundle)} bytes", flush=True)
    for item in files:
        remote = "/mnt/sd/conv/" + item["name"] + ".incoming"
        data = step(f"/tmp/conv_memread 0x{item['address']:X} {item['size']} > {remote}; md5sum {remote}", 30)
        if item["md5"] + "  " + remote not in data:
            raise RuntimeError("SD transfer MD5 mismatch: " + item["name"])
        print("DEPLOY_VERIFIED " + item["name"], flush=True)
    # Commit only after every incoming file matches. The manifest is last.
    archive = "/mnt/sd/conv/archive/" + stamp
    step("mkdir -p " + archive)
    for item in files:
        name = item["name"]
        remote = "/mnt/sd/conv/" + name
        step(f"if [ -f {remote} ]; then mv {remote} {archive}/{name}; fi; mv {remote}.incoming {remote}")
        if name.startswith("nchwc_conv") and name.endswith(".fpga.bin"):
            old_elf = "/mnt/sd/conv/" + name.removesuffix(".fpga.bin") + ".elf"
            step(f"if [ -f {old_elf} ]; then mv {old_elf} {archive}/; fi")
    report = step("cd /mnt/sd/conv; md5sum -c md5sums.txt; cd /; sync", 30)
    (_ws.resource(out / "board_verification.txt")).write_text(report)
    if "FAILED" in report or len(re.findall(r"\.fpga\.bin: OK$", report, re.M)) != len((_ws.resource(_workspace_root / 'artifacts/conv/fpga/bin/md5sums.txt')).read_text().splitlines()):
        raise RuntimeError("Deployed manifest verification failed")
    (_ws.resource(out / "manifest.json")).write_text(json.dumps(dict(files=files, archive=archive,
                         payload_md5=hashlib.md5(bundle).hexdigest()), indent=2) + "\n")
    print("DEPLOY_COMPLETE all production binary checksums match; old SD versions archived", flush=True)


if __name__ == "__main__":
    main()

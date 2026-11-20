#!/usr/bin/env python3
"""Run/fetch FPGA benchmarks sequentially, preserving logs and binary identity.

Requires an idle board shell with the SD mounted (run run_board.sh check).
Default: nine convolution binaries on all six bitstreams. Each run programs
the FPGA afresh. Flat and NCHW default to their frozen 200-kernel selections.
FAIL results and timeouts are recorded and the batch continues;
staging, transfer or result-validation errors stop it. The SD is unmounted at
the end. Default execution limits are 3600 s for flat/NCHW, 600 s for NCHWc.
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
import datetime
import hashlib
import json
from pathlib import Path
import re
import shutil
from workspace_paths import subprocess
import time
import uuid
from zoneinfo import ZoneInfo

from rank import read_result


HERE = _ws.resource(_workspace_root / 'tools/fpga')
TAGS = ("L2_V256", "L2_V1024", "L2_V4096", "L4_V512", "L4_V2048", "L4_V8192")
NAMES = ("flat_conv1_2_200", "nchw_conv1_2_200", "nchwc_conv1_2_B8", "nchwc_conv1_2_B16",
         "nchwc_conv1_2_B32", "nchwc_conv2_2_B8", "nchwc_conv2_2_B16",
         "nchwc_conv2_2_B32", "nchwc_conv2_2_B64", "flat_conv2_2_100", "nchw_conv2_2_100")


def now():
    return datetime.datetime.now(ZoneInfo("Europe/Athens")).isoformat(timespec="seconds")


def unmount_board():
    log = _ws.resource(_workspace_root / 'results/conv/fpga/logs/screen.log')
    offset = log.stat().st_size
    token = uuid.uuid4().hex
    begin, end = f"UMOUNT_BEGIN_{token}", f"UMOUNT_END_{token}"
    command = ("echo 1 > /sys/class/gpio/gpio412/value; sync; umount /mnt/sd; "
               f"echo {begin}; cat /proc/mounts; echo {end}\r")
    subprocess.run(["screen", "-S", "board", "-X", "stuff", command], check=True)
    for _ in range(40):
        data = log.read_bytes()[offset:].replace(b"\r", b"").decode(errors="replace")
        match = re.search(r"^" + begin + r"\n([\s\S]*?)^" + end + r"$", data, re.M)
        if match:
            if "/mnt/sd" in match[1] or "mmcblk" in match[1]:
                raise RuntimeError("SD is still mounted")
            print("BOARD_PARKED_AND_SD_UNMOUNTED", flush=True)
            return
        time.sleep(1)
    raise RuntimeError("SD unmount confirmation timed out")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--tags", nargs="+", choices=TAGS, default=list(TAGS))
    ap.add_argument("--names", nargs="+", choices=NAMES + ("nchwc_diag", "flat_conv1_2", "nchw_conv1_2"), default=list(NAMES))
    ap.add_argument("--keep-mounted", action="store_true", help="keep SD mounted between phases of one session")
    ap.add_argument("--timeout", type=int, help="execution limit in seconds for each binary")
    args = ap.parse_args()
    if args.timeout is not None and args.timeout <= 0:
        ap.error("--timeout must be positive")
    stamp = datetime.datetime.now(ZoneInfo("Europe/Athens")).strftime("%Y%m%d_%H%M%S_%f")
    batch_file = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs/batches') / f"{stamp}.json")
    batch_file.parent.mkdir(parents=True, exist_ok=True)
    state = dict(started=now(), tags=args.tags, names=args.names, timeout_seconds=args.timeout, runs=[])
    failures = timeouts = 0
    try:
        for tag in args.tags:
            for name in args.names:
                stem = f"{tag}_{name}"
                archive = _ws.resource(_ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs/archive') / stamp) / stem)
                archive.mkdir(parents=True)
                for suffix in (".board.txt", ".fetch.log"):
                    path = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs') / (stem + suffix))
                    if path.exists():
                        shutil.copy2(path, _ws.resource(archive / path.name))
                for path in (_ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs') / f"program_{tag}.log"),
                             _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results') / f"{stem}.json")):
                    if path.exists():
                        shutil.copy2(path, _ws.resource(archive / path.name))
                expected = hashlib.md5((_ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/bin') / f"{name}.fpga.bin")).read_bytes()).hexdigest()
                record = dict(tag=tag, binary=name, binary_md5=expected, started=now())
                state["runs"].append(record)
                batch_file.write_text(json.dumps(state, indent=2) + "\n")
                print(f"BATCH_RUN {len(state['runs'])}/{len(args.tags)*len(args.names)} {tag} {name}", flush=True)
                timeout = str(args.timeout or (3600 if name.startswith(("flat_", "nchw_")) else 600))
                record["execution_timeout_seconds"] = int(timeout)
                subprocess.run(["bash", str(_ws.resource(_workspace_root / 'tools/fpga/run_board.sh')), "run", tag, name, timeout], check=True)
                board_text = (_ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs') / f"{stem}.board.txt")).read_text().replace("\r", "")
                if (f"RUN_END {tag} {name}" not in board_text or "LOAD_EXIT=0" not in board_text
                        or "K4_APP_PREP_DONE" not in board_text):
                    raise RuntimeError(f"{stem}: incomplete or unsuccessful staging/run")
                md5 = re.search(r"^([0-9a-f]{32})  /mnt/sd/conv/" + re.escape(name)
                                + r"\.fpga\.bin$", board_text, re.M)
                if not md5 or md5[1] != expected:
                    raise RuntimeError(f"{stem}: board binary MD5 differs from current local build")
                subprocess.run(["python3", str(_ws.resource(_workspace_root / 'tools/fpga/fetch_results.py')), tag, name], check=True)
                path = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results') / f"{stem}.txt")
                timed_out = "still running/hung after " in board_text
                if timed_out:
                    text = path.read_text()
                    if not re.search(r"^sentinel 0xDEADDEAD$", text, re.M):
                        raise RuntimeError(f"{stem}: timeout without the expected busy sentinel")
                    record.update(status="timeout", clean=False, correctness_result=None)
                    timeouts += 1
                elif name == "nchwc_diag":
                    text = path.read_text()
                    summary = re.search(r"^== diagnosis done, (\d+) wrong elements in total ==$", text, re.M)
                    sentinel = re.search(r"^sentinel 0x([0-9a-fA-F]+)$", text, re.M)
                    if not summary or not sentinel or int(sentinel[1], 16) != int(int(summary[1]) != 0):
                        raise RuntimeError(f"{stem}: inconsistent diagnostic result")
                    record.update(wrong_elements=int(summary[1]), clean=int(summary[1]) == 0)
                else:
                    result = read_result(path)
                    record.update(passed=result["passed"], failed=result["failed"], skipped=result["skipped"],
                                  reference_ok=result["reference_ok"],
                                  clean=result["failed"] == 0 and result["reference_ok"])
                elapsed = re.search(r"DONE after (\d+)s", board_text)
                record.update(finished=now(), runtime_seconds=int(elapsed[1]) if elapsed else None,
                              result_md5=hashlib.md5(path.read_bytes()).hexdigest())
                failures += not timed_out and not record["clean"]
                (_ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results') / f"{stem}.json")).write_text(json.dumps(record, indent=2) + "\n")
                batch_file.write_text(json.dumps(state, indent=2) + "\n")
                print("BATCH_RESULT " + json.dumps(record), flush=True)
        state.update(finished=now(), failing_binaries=failures, timed_out_binaries=timeouts)
    except BaseException as exc:
        state.update(stopped=now(), error=str(exc))
        raise
    finally:
        batch_file.write_text(json.dumps(state, indent=2) + "\n")
        if not args.keep_mounted:
            unmount_board()
    print(f"BATCH_DONE {len(state['runs'])} runs; {failures} failing binaries; {timeouts} timeouts; {batch_file}", flush=True)
    return int(failures != 0 or timeouts != 0)


if __name__ == "__main__":
    raise SystemExit(main())

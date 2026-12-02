#!/usr/bin/env python3
"""Fetch one completed FPGA result through the existing board screen session.

Usage: python3 fpga/fetch_results.py L4_V2048 flat_conv1_2
The board must be idle with the SD mounted. The received file is saved only
after its MD5 matches the board's copy. Existing different results are archived.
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
from pathlib import Path
import re
import shutil
from workspace_paths import subprocess
import time
import uuid
from zoneinfo import ZoneInfo


HERE = _ws.resource(_workspace_root / 'tools/fpga')


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("tag")
    ap.add_argument("name")
    ap.add_argument("--timeout", type=int, default=180)
    args = ap.parse_args()
    for value in (args.tag, args.name):
        if not re.fullmatch(r"[A-Za-z0-9_]+", value):
            ap.error("tag and name must contain only letters, digits and underscores")
    stem = f"{args.tag}_{args.name}"
    remote = f"/mnt/sd/conv/results/{stem}.txt"
    token = uuid.uuid4().hex
    begin, end, done = (f"FETCH_{part}_{token}" for part in ("BEGIN", "END", "DONE"))
    log = _ws.resource(_workspace_root / 'results/conv/fpga/logs/screen.log')
    offset = log.stat().st_size
    command = f"echo {begin}; cat {remote}; echo {end}; md5sum {remote}; echo {done}\r"
    subprocess.run(["screen", "-S", "board", "-X", "stuff", command], check=True)
    deadline = time.monotonic() + args.timeout
    raw = b""
    frame = re.compile(rb"(?m)^" + begin.encode() + rb"\n([\s\S]*?)^"
                       + end.encode() + rb"\n([0-9a-f]{32})  "
                       + re.escape(remote.encode()) + rb"\n"
                       + done.encode() + rb"(?:\n|$)")
    while time.monotonic() < deadline:
        with log.open("rb") as f:
            f.seek(offset)
            raw = f.read()
        normalized = raw.replace(b"\r", b"")
        # A wrapped terminal echo can put the DONE token on a line by itself
        # before cat has finished. Require the complete payload/hash frame.
        match = frame.search(normalized)
        if match:
            break
        time.sleep(1)
    else:
        raise SystemExit("Fetch timed out; result was not replaced")
    (_ws.resource(_ws.resource(_workspace_root / 'results/conv/fpga/logs') / f"{stem}.fetch.log")).write_bytes(raw)
    data, expected = match.groups()
    actual = hashlib.md5(data).hexdigest().encode()
    if actual != expected:
        raise SystemExit(f"Transfer MD5 mismatch: got {actual.decode()}, want {expected.decode()}; "
                         "result was not replaced")
    target = _ws.resource(_ws.resource(_workspace_root / 'conv/flat_compaction_exploration/board_runs_p2/fetched') / f"{stem}.txt")
    target.parent.mkdir(parents=True, exist_ok=True)
    if target.exists() and target.read_bytes() != data:
        stamp = datetime.datetime.now(ZoneInfo("Europe/Athens")).strftime("%Y%m%d_%H%M%S_%f")
        archive = _ws.resource(_ws.resource(target.parent / "archive") / stamp)
        archive.mkdir(parents=True)
        shutil.copy2(target, _ws.resource(archive / target.name))
    target.write_bytes(data)
    print(f"Fetched {target}: {len(data)} bytes, MD5 {actual.decode()} verified")
    for line in data.decode("ascii", errors="replace").splitlines():
        if line.startswith("== ") or line.startswith("sentinel "):
            print(line)


if __name__ == "__main__":
    main()

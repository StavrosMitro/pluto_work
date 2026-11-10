#!/usr/bin/env python3
"""Fetch one completed FPGA result through the existing board screen session.

Usage: python3 fpga/fetch_results.py L4_V2048 flat_conv1_2
The board must be idle with the SD mounted. The received file is saved only
after its MD5 matches the board's copy. Existing different results are archived.
"""
import argparse
import datetime
import hashlib
from pathlib import Path
import re
import shutil
import subprocess
import time
import uuid
from zoneinfo import ZoneInfo


HERE = Path(__file__).resolve().parent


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
    log = HERE / "logs" / "screen.log"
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
    (HERE / "logs" / f"{stem}.fetch.log").write_bytes(raw)
    data, expected = match.groups()
    actual = hashlib.md5(data).hexdigest().encode()
    if actual != expected:
        raise SystemExit(f"Transfer MD5 mismatch: got {actual.decode()}, want {expected.decode()}; "
                         "result was not replaced")
    target = HERE / "results" / f"{stem}.txt"
    target.parent.mkdir(parents=True, exist_ok=True)
    if target.exists() and target.read_bytes() != data:
        stamp = datetime.datetime.now(ZoneInfo("Europe/Athens")).strftime("%Y%m%d_%H%M%S_%f")
        archive = target.parent / "archive" / stamp
        archive.mkdir(parents=True)
        shutil.copy2(target, archive / target.name)
    target.write_bytes(data)
    print(f"Fetched {target}: {len(data)} bytes, MD5 {actual.decode()} verified")
    for line in data.decode("ascii", errors="replace").splitlines():
        if line.startswith("== ") or line.startswith("sentinel "):
            print(line)


if __name__ == "__main__":
    main()

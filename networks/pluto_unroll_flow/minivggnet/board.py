#!/usr/bin/env python3
"""Board side of vggnet_fwd: chunked deploy and result fetch over PSU JTAG + UART.

  python3 vggnet_fwd/board.py deploy <net>...     bin/vgg_<net>.fpga.bin -> /mnt/sd/conv/
  python3 vggnet_fwd/board.py fetch <tag> <net>   /mnt/sd/conv/results/<tag>_vgg_<net>.txt
                                                  -> vggnet_fwd/results/
  python3 vggnet_fwd/board.py run <tag> <net>     run on the programmed FPGA, stop at the report
  python3 vggnet_fwd/board.py park                core in reset, sync, unmount the SD card

Deploy: files go in chunks of up to 16 MB (the staging window of
fpga/deploy_uart_jtag.py): xsdb writes a chunk to 0x4E000000 through the PSU and
the board appends it to <name>.incoming on the SD card with /tmp/conv_memread;
the whole file's MD5 is checked before it replaces <name>. As in the existing
deploy: the CVA6 must be held in reset and the window must be outside Linux RAM.

Run: the network prints the forward cycles right after the training step's
forward pass and then goes on into the backward (compiled in, but slow on the
board and not measured). `run` stages the binary (k4_app_prep.sh), releases the
core, polls the report-done flag (0x5FFFF020) and the exit sentinel with devmem
every POLL seconds, and puts the core back in reset as soon as either is set.
Only then is the console saved, as /mnt/sd/conv/results/<tag>_vgg_<net>.txt.

Needs the board console in the `board` screen session, logged to
fpga/logs/screen.log (fpga/run_board.sh check), and the SD card mounted.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'networks/pluto_unroll_flow/minivggnet'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import hashlib
from pathlib import Path
import re
from workspace_paths import subprocess
import sys
import time
import uuid

HERE = _ws.resource(_workspace_root / 'networks/minivggnet')
FPGA = _ws.resource(_workspace_root / 'tools/fpga')
sys.path.insert(0, str(FPGA))
from probe_flat import board_step  # noqa: E402

XSDB = "/tools/Xilinx/Vivado_Lab/2021.1/bin/xsdb"
BASE = 0x4E000000
CHUNK = 0x1000000  # the staging window and the memread limit
REMOTE = "/mnt/sd/conv"


def step(command, timeout=30):
    token = "VGG_" + uuid.uuid4().hex
    command += "; echo " + token
    if len(command) > 500:  # screen's `stuff` silently drops oversized strings
        raise ValueError("UART command exceeds the bounded transfer size")
    return board_step(command, token, timeout)


def md5_of(output, path):
    m = re.search(r"^([0-9a-f]{32})  " + re.escape(path) + r"$", output, re.M)
    return m.group(1) if m else None


def preconditions():
    # A stray XOFF (^S) once stopped the board's tty output after a run; XON is
    # harmless otherwise.
    subprocess.run(["screen", "-S", "board", "-X", "stuff", "\x11"], check=True)
    time.sleep(1)
    # After a board reboot gpio412 is not exported. `high` makes it an output
    # already at 1, so the core never sees a release while it is set up.
    g = "/sys/class/gpio/gpio412"
    reset = step(f"[ -d {g} ] || echo 412 > /sys/class/gpio/export; echo high > {g}/direction; "
                 f"echo RESET=$(cat {g}/value) DIR=$(cat {g}/direction)")
    if "\nRESET=1 DIR=out\n" not in reset:
        raise RuntimeError("Core is not held in reset")
    memory = step("cat /proc/iomem")
    for first, last in re.findall(r"^([0-9a-f]+)-([0-9a-f]+) : System RAM$", memory, re.M):
        if int(first, 16) < BASE + CHUNK and int(last, 16) >= BASE:
            raise RuntimeError("Staging region overlaps Linux RAM")
    helper = (_ws.resource(_workspace_root / 'experiments/fpga/memread')).read_bytes()
    if md5_of(step("md5sum /tmp/conv_memread 2>/dev/null"), "/tmp/conv_memread") != hashlib.md5(helper).hexdigest():
        step(": > /tmp/conv_memread")
        for start in range(0, len(helper), 40):
            # screen's command parser consumes backslash escapes: protect them.
            octal = "".join("\\\\%03o" % b for b in helper[start:start + 40])
            step("printf '" + octal + "' >> /tmp/conv_memread")
        if md5_of(step("md5sum /tmp/conv_memread"), "/tmp/conv_memread") != hashlib.md5(helper).hexdigest():
            raise RuntimeError("Helper transfer hash mismatch")
        step("chmod 700 /tmp/conv_memread")
    if "\nNEGATIVE_EXIT=1\n" not in step("/tmp/conv_memread 0 1 >/dev/null; echo NEGATIVE_EXIT=$?"):
        raise RuntimeError("Read-only helper failed its bounds check")


def stage(chunk, out_dir):
    payload = _ws.resource(out_dir / "chunk.bin")
    payload.write_bytes(chunk + b"\0" * (-len(chunk) % 4))
    tcl = _ws.resource(out_dir / "stage.tcl")
    tcl.write_text("connect -url tcp:127.0.0.1:3121\nafter 1000\ntargets -set -filter {name =~ \"PSU\"}\n"
                   f"mwr -force -bin -file {{{payload}}} 0x{BASE:X} {payload.stat().st_size // 4}\n"
                   "disconnect\n")
    with (_ws.resource(out_dir / "xsdb.log")).open("a") as log:
        subprocess.run([XSDB, "-no-ini", str(tcl)], stdout=log, stderr=subprocess.STDOUT,
                       check=True, timeout=300)


def deploy(nets):
    files = [_ws.resource(_ws.resource(_workspace_root / 'networks/pluto_unroll_flow/minivggnet/bin') / f"vgg_{net}.fpga.bin") for net in nets]
    for f in files:
        if not f.exists():
            raise SystemExit(f"missing {f} (run build.sh)")
    preconditions()
    todo = []
    for f in files:
        remote = f"{REMOTE}/{f.name}"
        if md5_of(step(f"md5sum {remote} 2>/dev/null", 120), remote) == hashlib.md5(f.read_bytes()).hexdigest():
            print(f"DEPLOY_PRESENT {f.name}", flush=True)
        else:
            todo.append(f)
    df = step(f"df -k {REMOTE} | tail -1")
    free_kb = int(re.search(r"\s(\d+)\s+\d+%", df).group(1))
    need_kb = sum(f.stat().st_size for f in todo) // 1024 + 65536
    if need_kb > free_kb:
        raise SystemExit(f"SD card: {free_kb} KB free, {need_kb} KB needed; remove old vgg_*.fpga.bin first")
    out_dir = _ws.resource(_workspace_root / 'networks/pluto_unroll_flow/minivggnet/build/deploy')
    out_dir.mkdir(parents=True, exist_ok=True)
    for f in todo:
        data = f.read_bytes()
        remote = f"{REMOTE}/{f.name}"
        incoming = remote + ".incoming"
        step(f"rm -f {incoming}")
        for i, at in enumerate(range(0, len(data), CHUNK)):
            chunk = data[at:at + CHUNK]
            stage(chunk, out_dir)
            # No per-chunk MD5: each extra read of the window costs as much as
            # the append, and the whole file's MD5 below catches any bad chunk.
            ok = step(f"/tmp/conv_memread 0x{BASE:X} {len(chunk)} >> {incoming}; echo APPEND_EXIT=$?", 120)
            if "\nAPPEND_EXIT=0\n" not in ok:
                raise RuntimeError(f"{f.name} chunk {i}: append to SD failed")
            print(f"DEPLOY_CHUNK {f.name} {i} {len(chunk)} bytes", flush=True)
        if md5_of(step(f"md5sum {incoming}", 300), incoming) != hashlib.md5(data).hexdigest():
            raise RuntimeError(f"{f.name}: SD file MD5 mismatch; {remote} left unchanged")
        step(f"mv {incoming} {remote}; sync", 120)
        print(f"DEPLOY_VERIFIED {f.name} {hashlib.md5(data).hexdigest()}", flush=True)


def fetch(tag, net, timeout=300):
    """Like fpga/fetch_results.py, on raw bytes: the console holds non-ASCII text."""
    stem = f"{tag}_vgg_{net}"
    remote = f"{REMOTE}/results/{stem}.txt"
    token = uuid.uuid4().hex
    begin, end, done = (f"FETCH_{part}_{token}" for part in ("BEGIN", "END", "DONE"))
    log = _ws.resource(_workspace_root / 'results/conv/fpga/logs/screen.log')
    offset = log.stat().st_size
    subprocess.run(["screen", "-S", "board", "-X", "stuff",
                    f"echo {begin}; cat {remote}; echo {end}; md5sum {remote}; echo {done}\r"], check=True)
    frame = re.compile(rb"(?m)^" + begin.encode() + rb"\n([\s\S]*?)^" + end.encode()
                       + rb"\n([0-9a-f]{32})  " + re.escape(remote.encode()) + rb"\n"
                       + done.encode() + rb"(?:\n|$)")
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        with log.open("rb") as f:
            f.seek(offset)
            match = frame.search(f.read().replace(b"\r", b""))
        if match:
            break
        time.sleep(1)
    else:
        raise SystemExit("fetch: timed out")
    data, expected = match.groups()
    if hashlib.md5(data).hexdigest().encode() != expected:
        raise SystemExit("fetch: MD5 mismatch")
    target = _ws.resource(_ws.resource(_workspace_root / 'networks/minivggnet/results') / f"{stem}.txt")
    target.parent.mkdir(exist_ok=True)
    target.write_bytes(data)
    print(f"Fetched {target}: {len(data)} bytes, MD5 {expected.decode()} verified")
    for line in data.decode(errors="replace").splitlines():
        if line.startswith(("sentinel", "trap_flag", "VERIFY", "== pluto", "STAT,", "epoch")):
            print("  " + line)


POLL = 5
DONE_ADDR, DONE_VALUE = 0x5FFFF020, 0x600DF00D  # pluto_fwd.h


def run(tag, net, limit=900):
    name = f"vgg_{net}"
    binary = f"{REMOTE}/{name}.fpga.bin"
    out = f"{REMOTE}/results/{tag}_{name}.txt"
    expected = hashlib.md5((_ws.resource(_ws.resource(_workspace_root / 'networks/pluto_unroll_flow/minivggnet/bin') / f"{name}.fpga.bin")).read_bytes()).hexdigest()
    preconditions()
    if md5_of(step(f"md5sum {binary}", 120), binary) != expected:
        raise SystemExit(f"{binary} is missing or differs from the host copy (deploy it)")
    prep = step(f"sh /mnt/sd/k4_app_prep.sh {binary} > {REMOTE}/results/{tag}_{name}.prep.txt 2>&1; "
                f"grep -E 'LOAD_EXIT|K4_APP_PREP_DONE|FATAL' {REMOTE}/results/{tag}_{name}.prep.txt", 300)
    if "\nK4_APP_PREP_DONE\n" not in prep.replace("\r", ""):
        raise SystemExit("k4_app_prep.sh failed:\n" + prep)
    # The done flag (pluto_fwd.h) is in the sentinel's page, not in the console.
    step(f"devmem 0x{DONE_ADDR:X} 32 0")
    print(f"RUN_START {tag} {name} md5 {expected}", flush=True)
    step("echo 0 > /sys/class/gpio/gpio412/value")
    start = time.monotonic()
    state = "limit"
    while time.monotonic() - start < limit:
        time.sleep(POLL)
        # Only the two words the proven k4_app_poll.sh-style polling reads:
        # no access to the console while the core may be writing it.
        got = step(f"echo DONE=$(devmem 0x{DONE_ADDR:X}) EOC=$(devmem 0x5FFFF010)", 60).replace("\r", "")
        m = re.search(r"^DONE=(0x[0-9A-Fa-f]+) EOC=(0x[0-9A-Fa-f]+)$", got, re.M)
        if not m:
            continue
        if int(m.group(1), 16) == DONE_VALUE:
            state = "report"
        elif m.group(2).upper() != "0XDEADDEAD":
            state = "ended"
        else:
            continue
        break
    elapsed = time.monotonic() - start
    # Stop the program (the backward is still running in the "report" case).
    step("echo 1 > /sys/class/gpio/gpio412/value")
    saved = step(f"{REMOTE}/condump > {out}; sync; head -3 {out}", 120)
    print(f"RUN_END {tag} {name}: {state} after {elapsed:.0f} s, core reset", flush=True)
    print("\n".join("  " + l for l in saved.replace("\r", "").splitlines()
                    if l.startswith(("sentinel", "bytes", "trap_flag"))), flush=True)
    if state != "report":
        raise SystemExit(f"{tag} {name}: no complete report ({state})")


def park():
    out = step("echo 1 > /sys/class/gpio/gpio412/value; sync; umount /mnt/sd; "
               "echo RESET=$(cat /sys/class/gpio/gpio412/value) MOUNTED=$(grep -c /mnt/sd /proc/mounts)", 120)
    print("\n".join(l for l in out.replace("\r", "").splitlines() if l.startswith("RESET=")))


if __name__ == "__main__":
    if len(sys.argv) >= 3 and sys.argv[1] == "deploy":
        deploy(sys.argv[2:])
    elif len(sys.argv) == 4 and sys.argv[1] == "fetch":
        fetch(sys.argv[2], sys.argv[3])
    elif len(sys.argv) == 4 and sys.argv[1] == "run":
        run(sys.argv[2], sys.argv[3])
    elif sys.argv[1:] == ["park"]:
        park()
    else:
        raise SystemExit(__doc__)

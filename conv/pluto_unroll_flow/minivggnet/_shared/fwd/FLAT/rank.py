#!/usr/bin/env python3
"""Rank the kernels of one Spike run by its cycle count.

    rank.py                    fp32, VLEN 512, top 5
    rank.py --sew 16 --vlen 2048 --top 10

Reads build/run_fp<SEW>_v<VLEN>.log and build/dse_fp<SEW>.kernels.dump.
Kernels that compiled to the same machine code are listed once, with the
others as "same code as".

On Spike the cycle CSR counts retired instructions. A vector instruction
counts as one whatever its length, so this ranking is not an Ara ranking.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import collections
import hashlib
from workspace_paths import os
import re

HERE = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/FLAT'))


def read_log(path):
    rows = []
    for line in open(path):
        p = line.split()
        if len(p) == 5 and p[1] in ("PASS", "FAIL"):
            rows.append(dict(name=p[0], result=p[1], cycles=int(p[2]), cycles2=int(p[3])))
    return rows


def code_hashes(path):
    cur, body = None, collections.defaultdict(list)
    for line in open(path):
        m = re.match(r"Disassembly of section \.text\.dse_(\S+):", line)
        if m:
            cur = m.group(1)
            continue
        if line.startswith("Disassembly of section"):
            cur = None
            continue
        if cur and re.match(r"\s+[0-9a-f]+:", line):
            body[cur].append(re.sub(r"<[^>]*>", "<sym>", line.split(":", 1)[1].strip()))
    return dict((k, hashlib.md5("\n".join(v).encode()).hexdigest()) for k, v in body.items())


def describe(name):
    # p_<pluto run>_m<L>_<ld|sl>  or  g_m<L>_k.._c.._r.._s.._<ld|sl>
    origin = "Pluto" if name.startswith("p_") else "script"
    m = re.search(r"_m(\d)_(ld|sl)$", name) if origin == "Pluto" else re.match(r"g_m(\d)_.*_(ld|sl)$", name)
    return origin, "m" + m.group(1), "loads" if m.group(2) == "ld" else "slides"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--sew", type=int, default=32)
    ap.add_argument("--vlen", type=int, default=512)
    ap.add_argument("--top", type=int, default=5)
    args = ap.parse_args()
    rows = read_log(os.path.join(HERE, "build", "run_fp%d_v%d.log" % (args.sew, args.vlen)))
    hashes = code_hashes(os.path.join(HERE, "build", "dse_fp%d.kernels.dump" % args.sew))
    rows.sort(key=lambda r: (r["cycles"], r["name"]))
    passed = [r for r in rows if r["result"] == "PASS"]
    print("fp%d, VLEN %d: %d kernels, %d PASS, %d FAIL; %d distinct machine codes"
          % (args.sew, args.vlen, len(rows), len(passed), len(rows) - len(passed),
             len(set(hashes.get(r["name"], r["name"]) for r in rows))))

    groups, order = {}, []
    for r in passed:
        h = hashes.get(r["name"], r["name"])
        if h not in groups:
            groups[h] = []
            order.append(h)
        groups[h].append(r)

    def show(title, hs):
        print("\n" + title)
        print("%-4s %-10s %-7s %-5s %-7s %-34s %s" % ("rank", "cycles", "origin", "LMUL", "input", "kernel", "same code as"))
        for i, h in enumerate(hs):
            g = groups[h]
            origin, lmul, mode = describe(g[0]["name"])
            print("%-4d %-10d %-7s %-5s %-7s %-34s %s" % (i + 1, g[0]["cycles"], origin, lmul, mode,
                                                         g[0]["name"], ", ".join(x["name"] for x in g[1:]) or "-"))

    show("Top %d" % args.top, order[:args.top])
    best = []
    for lmul in ("m1", "m2", "m4", "m8"):
        for mode in ("loads", "slides"):
            for origin in ("Pluto", "script"):
                h = next((h for h in order if describe(groups[h][0]["name"]) == (origin, lmul, mode)), None)
                if h:
                    best.append(h)
    show("Best of each LMUL, input mode and origin", best)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Rank the NCHWc kernels of one layer at one VLEN, over every B.

    rank.py --layer conv1_2 --vlen 512 [--top 10] [--sew 32]

Reads build/logs/<layer>_B<b>_fp<SEW>_v<VLEN>.log for every B. "matched" marks
the kernels whose block B equals VLMAX at their LMUL (a full vector). Kernels
that compiled to the same machine code (within one B) are listed once.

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
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import collections
from workspace_paths import glob
import hashlib
from workspace_paths import os
import re

HERE = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc'))
NAME = re.compile(r"p_(conv\d_\d)_B(\d+)_p(\d+)q(\d+)_m(\d)_(ld|db)$")


def read_log(path):
    rows = []
    for line in open(path):
        p = line.split()
        if len(p) == 4 and p[1] in ("PASS", "FAIL"):
            rows.append(dict(name=p[0], result=p[1], cycles=int(p[2])))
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


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--layer", default="conv1_2")
    ap.add_argument("--vlen", type=int, default=512)
    ap.add_argument("--sew", type=int, default=32)
    ap.add_argument("--top", type=int, default=10)
    args = ap.parse_args()
    rows, hashes = [], {}
    for log in sorted(glob.glob(os.path.join(HERE, "build", "logs", "%s_B*_fp%d_v%d.log"
                                               % (args.layer, args.sew, args.vlen)))):
        rows += read_log(log)
        group = os.path.basename(log).rsplit("_v", 1)[0]
        dump = os.path.join(HERE, "build", group + ".kernels.dump")
        if os.path.exists(dump):
            hashes.update(code_hashes(dump))
    if not rows:
        raise SystemExit("no logs for %s fp%d VLEN %d" % (args.layer, args.sew, args.vlen))
    vlmax1 = args.vlen // args.sew
    fails = [r for r in rows if r["result"] != "PASS"]
    print("%s, fp%d, VLEN %d: %d kernels run, %d PASS, %d FAIL"
          % (args.layer, args.sew, args.vlen, len(rows), len(rows) - len(fails), len(fails)))
    seen, ranked = set(), []
    for r in sorted((r for r in rows if r["result"] == "PASS"), key=lambda r: (r["cycles"], r["name"])):
        h = hashes.get(r["name"], r["name"])
        if h in seen:
            continue
        seen.add(h)
        ranked.append(r)

    def show(title, lst):
        print("\n" + title)
        print("%-4s %-9s %-3s %-4s %-5s %-4s %-7s %s" % ("rank", "cycles", "B", "LMUL", "block", "mode", "matched",
                                                          "kernel"))
        for i, r in enumerate(lst):
            m = NAME.match(r["name"])
            b, lmul = int(m.group(2)), int(m.group(5))
            print("%-4d %-9d %-3d m%-3d %-5s %-4s %-7s %s"
                  % (i + 1, r["cycles"], b, lmul, "%sx%s" % (m.group(3), m.group(4)), m.group(6),
                     "yes" if vlmax1 * lmul == b else "no", r["name"]))

    show("Top %d" % args.top, ranked[:args.top])
    best = []
    for b in sorted(set(int(NAME.match(r["name"]).group(2)) for r in ranked)):
        for lmul in (1, 2, 4, 8):
            for mode in ("ld", "db"):
                r = next((r for r in ranked if NAME.match(r["name"]).group(2) == str(b)
                          and NAME.match(r["name"]).group(5) == str(lmul) and NAME.match(r["name"]).group(6) == mode),
                         None)
                if r:
                    best.append(r)
    show("Best of each B, LMUL and mode", best)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Measure the vector-loop bodies of a Pluto NCHWc output (pilot layer).

For each body that runs: its share of the work, how many output pixels
(oj, oi), channel blocks kb, weight vectors (W without kk) and input scalars
it holds. Bodies that never run are left out. Runs an instrumented copy of the
program (gcc -O0, 2 GB limit) in a temporary folder."""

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

import re, resource, sys, tempfile; from workspace_paths import os, subprocess
STMT = re.compile(r"O\[0\]\[([^\]]+)\]\[([^\]]+)\]\[([^\]]+)\]\[(t\d+)\] \+= \(?I\[0\]\[([^\]]+)\]\[([^\]]+)\]\[([^\]]+)\]\[([^\]]+)\] \* W\[([^\]]+)\]\[([^\]]+)\]\[([^\]]+)\]\[([^\]]+)\]\[([^\]]+)\]\[([^\]]+)\]\)?;;")
lines = open(sys.argv[1]).read().split("\n")
bodies, out, cur = [], list(lines), None
for i, l in enumerate(lines):
    if re.match(r"\s*for \((t\d+)=lbv;", l):
        out[i] = "__cnt[%d]++; " % len(bodies) + l
        cur = []; bodies.append(cur); continue
    if l.startswith("#pragma") or l.strip().startswith("#pragma ivdep") or l.strip().startswith("#pragma vector"):
        out[i] = ""
    m = STMT.search(l)
    if m and cur is not None:
        cur.append(m.groups())
    elif cur is not None and l.strip() == "}":
        cur = None
a = next(i for i, l in enumerate(out) if l.startswith("void conv_kernel"))
out[a:a] = ["static long __cnt[%d];" % max(1, len(bodies))]
text = "\n".join(out)
k = text.rindex("return 0;")
text = text[:k] + '{ int i; for (i = 0; i < %d; i++) printf("CNT %%d %%ld\\n", i, __cnt[i]); }\n  ' % len(bodies) + text[k:]
lim = lambda: resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))
with tempfile.TemporaryDirectory() as d:
    open(os.path.join(d, "x.c"), "w").write(text)
    subprocess.run(["gcc", "-w", "-O0", "x.c", "-o", "x"], cwd=d, check=True, preexec_fn=lim)
    res = subprocess.run(["./x"], cwd=d, capture_output=True, text=True, preexec_fn=lim).stdout
cnt = {int(l.split()[1]): int(l.split()[2]) for l in res.splitlines() if l.startswith("CNT")}
total = sum(cnt.get(i, 0) * len(b) for i, b in enumerate(bodies)) or 1
print(res.splitlines()[0])
for i, b in sorted(enumerate(bodies), key=lambda x: -cnt.get(x[0], 0) * len(x[1])):
    if not b or not cnt.get(i):
        continue
    print("body %d: %3.0f%% of the work, %d statements: %d pixels (oj,oi), %d kb, %d weight vectors, %d input scalars"
          % (i, 100.0 * cnt[i] * len(b) / total, len(b), len(set((g[1], g[2]) for g in b)), len(set(g[0] for g in b)),
             len(set(g[8:13] for g in b)), len(set(g[4:8] for g in b))))

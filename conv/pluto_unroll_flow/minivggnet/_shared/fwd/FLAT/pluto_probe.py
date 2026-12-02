#!/usr/bin/env python3
"""Run Pluto on the stream convolution for one (schedule, tile sizes, unroll
factor) and measure what unrolling it really produced.

For each run, in dse/pluto/<name>/:
    input.c, tile.sizes, out.c, out.log     what Pluto read and wrote
    out_instr.c                             out.c with counters, run natively

"What it produced" is measured, not read off the text:
  * every vector-loop body of out.c gets a counter, so we know which bodies
    run and how much of the work each one does;
  * for the body that does most of the work we count how many different k, c,
    r, s it contains: that is the effective (Uk, Uc, Ur, Us);
  * every addition is checked at run time: for each output element the terms
    must arrive in c, r, s order, otherwise the order of additions changed.

Usage:
    pluto_probe.py --grid                 run the built-in grid
    pluto_probe.py --run id 3 64 32 3 3 --ufactor 3
Results are appended to dse/pluto/results.tsv.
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
from workspace_paths import os
import re
import resource
from workspace_paths import subprocess
import sys

HERE = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/FLAT'))
CONV = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared'))
PLUTO = os.path.expanduser("~/pluto/polycc")
SRC = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/reference/conv_nchw_stream.c'))
OUT = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/FLAT/pluto'))
SHAPE = ["-DB=1", "-DC=32", "-DK=32", "-DP=32", "-DQ=32"]
REF = "checksum -6895.0"
EXTENT = {"k": 32, "t": 1088, "c": 32, "r": 3, "s": 3}
STMT = re.compile(r"F\[0\]\[([^\]]+)\]\[(t\d+)\] \+= \(?I\[0\]\[([^\]]+)\]\[([^\]]+)\] \* "
                  r"W\[([^\]]+)\]\[([^\]]+)\]\[([^\]]+)\]\[([^\]]+)\]\)?;;")
VLOOP = re.compile(r"^(\s*)for \((t\d+)=lbv;\2<=ubv;\2\+\+\) \{")
COLUMNS = ["name", "schedule", "tile_sizes", "ufactor", "pluto", "checksum", "loop_order",
           "k_outside_c", "Uk", "Uc", "Ur", "Us", "share_of_work", "other_bodies",
           "order_kept", "loops_stepped", "statements_in_file"]


def limits():
    resource.setrlimit(resource.RLIMIT_AS, (3 * 1024 ** 3, 3 * 1024 ** 3))


def sh(cmd, cwd, timeout, stdout=None, limit=False):
    try:
        return subprocess.run(cmd, cwd=cwd, timeout=timeout, stdout=stdout,
                              stderr=subprocess.STDOUT, preexec_fn=limits if limit else None,
                              text=True).returncode
    except subprocess.TimeoutExpired:
        return "timeout"


def kernel_span(lines):
    a = next(i for i, l in enumerate(lines) if l.startswith("void conv_nchw_stream"))
    b = next(i for i, l in enumerate(lines) if l.startswith("int printf"))
    return a, b


def distinct(exprs):
    """Number of different values a list of index expressions takes."""
    env = {"t%d" % n: 1000 + 37 * n * n for n in range(1, 40)}
    vals = set()
    for e in exprs:
        if not re.fullmatch(r"[0-9t+\-*() ]+", e):
            raise ValueError("unexpected index expression: " + e)
        vals.add(eval(e, {"__builtins__": {}}, env))
    return len(vals)


def loop_order(log):
    """Real loops, outermost first, from the last T(S2) line of the log."""
    lines = [l for l in log.splitlines() if l.startswith("T(S2):")]
    if not lines:
        return [], None
    items = [x.strip() for x in lines[-1][len("T(S2):"):].strip().strip("()").split(",")]
    order = []
    tile = {}
    for it in items:
        if re.fullmatch(r"\d+", it) or it.startswith("zT"):
            continue
        m = re.fullmatch(r"\(?([0-9a-z+]+?)\)?/(\d+)(/1)?", it)
        name = (m.group(1) if m else it)
        dim = name[-1]
        if dim not in EXTENT:               # an expression this parser does not know
            order.append("[%s]" % it)
            continue
        skew = name != dim
        extent = {"r": 65, "s": 193}[dim] if skew else EXTENT[dim]
        if m and m.group(3):                # intra loop of a size-1 tile: trivial
            continue
        if m:                               # tile loop
            size = int(m.group(2))
            tile[dim] = size
            if size >= extent:              # a single tile: trivial
                continue
            if size == 1:
                order.append(dim)
            else:
                order.append("strip" if dim == "t" else "%s-blocks" % dim)
        else:                               # loop inside the tile
            if tile.get(dim, 2) == 1:
                continue
            order.append(dim)
    pos_k = next((i for i, x in enumerate(order) if x == "k"), None)
    pos_c = next((i for i, x in enumerate(order) if x in ("c", "c-blocks")), None)
    k_outside_c = None if pos_k is None or pos_c is None else pos_k < pos_c
    return order, k_outside_c


def analyse(d):
    lines = open(os.path.join(d, "out.c")).read().split("\n")
    a, b = kernel_span(lines)
    bodies = []       # per vector-loop body: list of (k, c, r, s) expressions
    out = list(lines)
    i = a
    while i < b:
        m = VLOOP.match(lines[i])
        if not m:
            if lines[i].startswith("#pragma"):
                out[i] = ""
            i += 1
            continue
        stmts = []
        j = i + 1
        while j < b and ";;" in lines[j]:
            s = STMT.search(lines[j])
            if s:
                kx, tv, cx, rx, sx = s.group(5), s.group(2), s.group(6), s.group(7), s.group(8)
                stmts.append((kx, cx, rx, sx))
                out[j] = lines[j] + " __ord(%s, %s, %s, %s, %s);" % (kx, tv, cx, rx, sx)
            j += 1
        out[i] = "__cnt[%d]++; " % len(bodies) + lines[i]
        bodies.append(stmts)
        i = j
    nb = max(1, len(bodies))
    helper = ["static long __cnt[%d]; static long __viol; static int __last[32][1088];" % nb,
              "static void __ord(int k, int t, int c, int r, int s)",
              "{ int idx = c * 9 + r * 3 + s + 1; if (idx <= __last[k][t]) __viol++; __last[k][t] = idx; }"]
    out[a:a] = helper
    text = "\n".join(out)
    k = text.rindex("return 0;")
    text = (text[:k] + "{ int i; for (i = 0; i < %d; i++) printf(\"CNT %%d %%ld\\n\", i, __cnt[i]);"
            " printf(\"VIOL %%ld\\n\", __viol); }\n  " % nb + text[k:])
    open(os.path.join(d, "out_instr.c"), "w").write(text)

    with open(os.path.join(d, "instr.txt"), "w") as f:
        if sh(["gcc", "-w", "-O1", "out_instr.c", "-o", "out_instr.bin"], d, 600, f) != 0:
            return {"checksum": "no build"}
    run = subprocess.run(["./out_instr.bin"], cwd=d, capture_output=True, text=True, timeout=600)
    cnt = {int(x.split()[1]): int(x.split()[2]) for x in run.stdout.splitlines() if x.startswith("CNT")}
    viol = next((int(x.split()[1]) for x in run.stdout.splitlines() if x.startswith("VIOL")), -1)
    first = run.stdout.splitlines()[0] if run.stdout else ""

    work = [(cnt.get(n, 0) * len(st), st) for n, st in enumerate(bodies) if st]
    total = sum(w for w, _ in work) or 1
    tuples = {}
    for w, st in work:
        if w == 0:
            continue
        tup = tuple(distinct([x[p] for x in st]) for p in range(4))
        tuples[tup] = tuples.get(tup, 0) + w
    ranked = sorted(tuples.items(), key=lambda kv: -kv[1])
    res = {"checksum": "matches" if first == REF else (first or "no output"),
           "order_kept": "yes" if viol == 0 else "no",
           "statements_in_file": str(sum(len(st) for st in bodies))}
    if ranked:
        (uk, uc, ur, us), w = ranked[0]
        res.update(Uk=str(uk), Uc=str(uc), Ur=str(ur), Us=str(us),
                   share_of_work="%.0f%%" % (100.0 * w / total),
                   other_bodies="; ".join("(%d,%d,%d,%d) %.0f%%" % (t + (100.0 * x / total,))
                                          for t, x in ranked[1:4]) or "-")
    return res


def probe(schedule, tiles, ufactor, force=False):
    name = "%s_k%s_c%s_u%d" % (schedule, tiles[0], tiles[2], ufactor)
    if schedule == "sk" and tiles[4] != 193:
        name += "_s%d" % tiles[4]
    d = os.path.join(OUT, name)
    row = dict.fromkeys(COLUMNS, "-")
    row.update(name=name, schedule={"id": "--identity", "sk": "skewed (Pluto's own)",
                                    "idn": "--identity --nointratileopt"}[schedule],
               tile_sizes=" ".join(map(str, tiles)), ufactor=str(ufactor))
    if os.path.isdir(d) and not force:
        print("exists, skipped:", name)
        return None
    os.makedirs(d, exist_ok=True)
    subprocess.run(["gcc", "-E", "-P"] + SHAPE + [SRC, "-o", "input.c"], cwd=d, check=True)
    open(os.path.join(d, "tile.sizes"), "w").write("".join("%d\n" % t for t in tiles))
    flags = ["--pet", "--noparallel"]
    if schedule in ("id", "idn"):
        flags.append("--identity")
    if schedule == "idn":
        flags.append("--nointratileopt")
    flags.append("--nounrolljam" if ufactor == 1 else "--ufactor=%d" % ufactor)
    cmd = [PLUTO, "input.c"] + flags + ["--debug", "-o", "out.c"]
    open(os.path.join(d, "command.txt"), "w").write("~/pluto/polycc input.c " + " ".join(flags)
                                                    + " --debug -o out.c > out.log 2>&1\n")
    with open(os.path.join(d, "out.log"), "w") as f:
        rc = sh(cmd, d, 600, f, limit=True)
    row["pluto"] = "ok" if rc == 0 else str(rc)
    if rc != 0 or not os.path.exists(os.path.join(d, "out.c")):
        return row
    text = open(os.path.join(d, "out.c")).read()
    stepped = sorted(set(re.findall(r"for \((t\d+)=[^;]*;[^;]*;t\d+\+=\d+\)", text)))
    row["loops_stepped"] = " ".join(stepped) or "none"
    order, koc = loop_order(open(os.path.join(d, "out.log")).read())
    row["loop_order"] = " ".join(order)
    row["k_outside_c"] = "-" if koc is None else ("yes" if koc else "no")
    row.update(analyse(d))
    return row


def grid():
    runs = []
    for u in (2, 3, 4, 5, 6, 7, 8, 12, 15):
        for kt in (1, u):
            for ct in (1, u, 32):
                runs.append(("id", [kt, 64, ct, 3, 3], u))
    runs += [("id", [16, 64, 1, 3, 3], 16), ("id", [16, 64, 32, 3, 3], 16),
             ("id", [1, 64, 1, 3, 3], 1),
             ("id", [8, 64, 16, 3, 3], 8), ("id", [8, 64, 4, 3, 3], 8),
             ("id", [32, 64, 32, 3, 3], 8), ("id", [32, 64, 32, 3, 3], 3),
             ("id", [6, 64, 32, 3, 3], 3), ("id", [6, 64, 1, 3, 3], 3),
             ("idn", [3, 64, 32, 3, 3], 3)]
    for u in (2, 3, 8, 15):
        runs.append(("sk", [u, 64, 32, 65, 193], u))
        runs.append(("sk", [1, 64, 32, 65, 193], u))
    runs.append(("sk", [3, 64, 32, 65, 1], 3))
    runs.append(("sk", [8, 64, 32, 65, 1], 8))
    return runs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--grid", action="store_true")
    ap.add_argument("--run", nargs=6, metavar=("SCHED", "TK", "TT", "TC", "TR", "TS"))
    ap.add_argument("--ufactor", type=int, default=3)
    ap.add_argument("--force", action="store_true")
    args = ap.parse_args()
    runs = grid() if args.grid else []
    if args.run:
        runs.append((args.run[0], [int(x) for x in args.run[1:]], args.ufactor))
    if not runs:
        ap.error("nothing to run")
    os.makedirs(OUT, exist_ok=True)
    tsv = os.path.join(OUT, "results.tsv")
    new = not os.path.exists(tsv)
    with open(tsv, "a") as f:
        if new:
            f.write("\t".join(COLUMNS) + "\n")
        for schedule, tiles, u in runs:
            row = probe(schedule, tiles, u, args.force)
            if row is None:
                continue
            f.write("\t".join(row[c] for c in COLUMNS) + "\n")
            f.flush()
            print("%-22s pluto=%-7s (Uk,Uc,Ur,Us)=(%s,%s,%s,%s) share=%s order_kept=%s k_outside_c=%s"
                  % (row["name"], row["pluto"], row["Uk"], row["Uc"], row["Ur"], row["Us"],
                     row["share_of_work"], row["order_kept"], row["k_outside_c"]))
            sys.stdout.flush()


if __name__ == "__main__":
    main()

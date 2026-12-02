#!/usr/bin/env python3
"""Run Pluto on the classic NCHW convolution for one (schedule, tile sizes,
unroll factor) and measure what unrolling it really produced.

Same tool as dse/pluto_probe.py for the stream convolution, with one axis
more: the loop nest is k, oj, oi, c, r, s, so besides (Uk, Uc, Ur, Us) the
output row oj can be unrolled too (Up = output rows computed together).

For each run, in nchw/pluto/<name>/:
    input.c, tile.sizes, out.c, out.log, command.txt

"What it produced" is measured, not read off the text:
  * every vector-loop body of out.c gets a counter, so we know which bodies
    run and how much of the work each one does;
  * for the body that does most of the work we count how many different k,
    oj, c, r, s it contains: that is the effective (Uk, Up, Uc, Ur, Us);
  * every addition is checked at run time: for each output element the terms
    must arrive in c, r, s order, otherwise the order of additions changed.

Usage:
    pluto_probe.py --grid                         run the built-in grid
    pluto_probe.py --run id 3 1 16 32 3 3 --ufactor 3
    pluto_probe.py --analyse path/to/out.c        measure an existing output
Results of --grid/--run are appended to nchw/pluto/results.tsv.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
from workspace_paths import os
import re
import resource
from workspace_paths import subprocess
import sys
import tempfile

HERE = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHW'))
PLUTO = os.path.expanduser("~/pluto/polycc")
SRC = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHW/conv_nchw.c'))
OUT = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHW/pluto'))
SHAPE = ["-DB=1", "-DC=32", "-DK=32", "-DP=32", "-DQ=32"]
REF = "checksum -6895.0"
DIMS = ("k", "oj", "oi", "c", "r", "s")
EXTENT = {"k": 32, "oj": 32, "oi": 32, "c": 32, "r": 3, "s": 3}
STMT = re.compile(r"O\[0\]\[([^\]]+)\]\[([^\]]+)\]\[(t\d+)\] \+= \(?I\[0\]\[([^\]]+)\]\[([^\]]+)\]\[([^\]]+)\] \* "
                  r"W\[([^\]]+)\]\[([^\]]+)\]\[([^\]]+)\]\[([^\]]+)\]\)?;;")
VLOOP = re.compile(r"^(\s*)for \((t\d+)=lbv;\2<=ubv;\2\+\+\) \{")
COLUMNS = ["name", "schedule", "tile_sizes", "ufactor", "pluto", "seconds", "checksum", "loop_order",
           "k_outside_c", "Uk", "Up", "Uc", "Ur", "Us", "share_of_work", "other_bodies",
           "order_kept", "loops_stepped", "statements_in_file"]


# The machine has 7 GB of RAM: 6 parallel runs with no limit on gcc froze it.
# Every Pluto and gcc process gets at most 2 GB, and at most 2 run together.
MEM_LIMIT = 2 * 1024 ** 3
MAX_JOBS = 2


def limits():
    resource.setrlimit(resource.RLIMIT_AS, (MEM_LIMIT, MEM_LIMIT))


def sh(cmd, cwd, timeout, stdout=None, limit=False):
    try:
        return subprocess.run(cmd, cwd=cwd, timeout=timeout, stdout=stdout,
                              stderr=subprocess.STDOUT, preexec_fn=limits if limit else None,
                              text=True).returncode
    except subprocess.TimeoutExpired:
        return "timeout"


def kernel_span(lines):
    a = next(i for i, l in enumerate(lines) if l.startswith("void conv_nchw"))
    b = next(i for i, l in enumerate(lines) if l.startswith("int printf"))
    return a, b


def distinct(exprs):
    """Number of different values a list of index expressions takes."""
    env = {"t%d" % n: 1000 + 37 * n * n for n in range(1, 60)}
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
    order, tile = [], {}
    for it in items:
        if re.fullmatch(r"\d+", it) or it.startswith("zT"):
            continue
        m = re.fullmatch(r"\(?([0-9a-z+]+?)\)?/(\d+)(/1)?", it)
        name = m.group(1) if m else it
        dim = re.findall(r"[a-z]+", name)[-1] if re.findall(r"[a-z]+", name) else name
        if dim not in EXTENT:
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
                order.append("strip" if dim == "oi" else "%s-blocks" % dim)
        else:                               # loop inside the tile
            if tile.get(dim, 2) == 1:
                continue
            order.append(dim)
    pos_k = next((i for i, x in enumerate(order) if x == "k"), None)
    pos_c = next((i for i, x in enumerate(order) if x in ("c", "c-blocks")), None)
    k_outside_c = None if pos_k is None or pos_c is None else pos_k < pos_c
    return order, k_outside_c


def analyse(path):
    """Measure one Pluto output (a complete program). Returns a dict."""
    lines = open(path).read().split("\n")
    a, b = kernel_span(lines)
    bodies = []       # per vector-loop body: list of (k, oj, c, r, s) expressions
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
                kx, px, tv = s.group(1), s.group(2), s.group(3)
                cx, rx, sx = s.group(8), s.group(9), s.group(10)
                stmts.append((kx, px, cx, rx, sx))
                out[j] = lines[j] + " __ord(%s, %s, %s, %s, %s, %s);" % (kx, px, tv, cx, rx, sx)
            j += 1
        out[i] = "__cnt[%d]++; " % len(bodies) + lines[i]
        bodies.append(stmts)
        i = j
    nb = max(1, len(bodies))
    helper = ["static long __cnt[%d]; static long __viol; static int __last[32][32][32];" % nb,
              "static void __ord(int k, int oj, int oi, int c, int r, int s)",
              "{ int idx = c * 9 + r * 3 + s + 1; if (idx <= __last[k][oj][oi]) __viol++;"
              " __last[k][oj][oi] = idx; }"]
    out[a:a] = helper
    text = "\n".join(out)
    k = text.rindex("return 0;")
    text = (text[:k] + "{ int i; for (i = 0; i < %d; i++) printf(\"CNT %%d %%ld\\n\", i, __cnt[i]);"
            " printf(\"VIOL %%ld\\n\", __viol); }\n  " % nb + text[k:])
    with tempfile.TemporaryDirectory() as tmp:
        src = os.path.join(tmp, "instr.c")
        open(src, "w").write(text)
        with open(os.path.join(tmp, "gcc.log"), "w") as f:
            if sh(["gcc", "-w", "-O0", "instr.c", "-o", "instr.bin"], tmp, 900, f, limit=True) != 0:
                return {"checksum": "no build"}
        run = subprocess.run(["./instr.bin"], cwd=tmp, capture_output=True, text=True, timeout=600)
    cnt = {int(x.split()[1]): int(x.split()[2]) for x in run.stdout.splitlines() if x.startswith("CNT")}
    viol = next((int(x.split()[1]) for x in run.stdout.splitlines() if x.startswith("VIOL")), -1)
    first = run.stdout.splitlines()[0] if run.stdout else ""

    work = [(cnt.get(n, 0) * len(st), st) for n, st in enumerate(bodies) if st]
    total = sum(w for w, _ in work) or 1
    tuples = {}
    for w, st in work:
        if w == 0:
            continue
        tup = tuple(distinct([x[p] for x in st]) for p in range(5))
        tuples[tup] = tuples.get(tup, 0) + w
    ranked = sorted(tuples.items(), key=lambda kv: -kv[1])
    text = open(path).read()
    stepped = sorted(set(re.findall(r"for \((t\d+)=[^;]*;[^;]*;t\d+\+=\d+\)", text)))
    res = {"checksum": "matches" if first == REF else (first or "no output"),
           "order_kept": "yes" if viol == 0 else "no",
           "loops_stepped": " ".join(stepped) or "none",
           "statements_in_file": str(sum(len(st) for st in bodies))}
    if ranked:
        (uk, up, uc, ur, us), w = ranked[0]
        res.update(Uk=str(uk), Up=str(up), Uc=str(uc), Ur=str(ur), Us=str(us),
                   share_of_work="%.0f%%" % (100.0 * w / total),
                   other_bodies="; ".join("(%d,%d,%d,%d,%d) %.0f%%" % (t + (100.0 * x / total,))
                                          for t, x in ranked[1:4]) or "-")
    return res


def run_name(schedule, tiles, ufactor):
    tk, tp, ti, tc = tiles[0], tiles[1], tiles[2], tiles[3]
    name = "%s_k%d_p%d_c%d_u%d" % (schedule, tk, tp, tc, ufactor)
    if ti != 16:
        name += "_i%d" % ti
    if schedule == "sk" and tiles[5] != 193:
        name += "_s%d" % tiles[5]
    return name


def probe(schedule, tiles, ufactor, force=False):
    import time
    name = run_name(schedule, tiles, ufactor)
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
    t0 = time.time()
    with open(os.path.join(d, "out.log"), "w") as f:
        rc = sh(cmd, d, 900, f, limit=True)
    row["seconds"] = "%.0f" % (time.time() - t0)
    row["pluto"] = "ok" if rc == 0 else str(rc)
    for hidden in (".srcfilename", ".outfilename", ".regtile"):
        if os.path.exists(os.path.join(d, hidden)):
            os.remove(os.path.join(d, hidden))
    if rc != 0 or not os.path.exists(os.path.join(d, "out.c")):
        return row
    order, koc = loop_order(open(os.path.join(d, "out.log")).read())
    row["loop_order"] = " ".join(order)
    row["k_outside_c"] = "-" if koc is None else ("yes" if koc else "no")
    row.update(analyse(os.path.join(d, "out.c")))
    return row


def grid():
    runs = []
    # --identity, tile of oi = 16 (two strips per row), k outermost.
    # Tiles of k and oj: 1, 2 or the factor (a tile of 2 below the factor
    # leaves that loop's unrolled body empty). For factors from 6 up, both k
    # and oj unrolled means 36 or more sums, more than the 32 registers, so
    # only the families with one of them unrolled are run (plus k1 p1 c1 to
    # show it).
    for u in (2, 3, 4, 5, 6, 7, 8, 12, 15):
        tiles = sorted(set((1, 2, u)))
        if u <= 5:
            pairs = [(kt, pt) for kt in tiles for pt in tiles]
        else:
            pairs = [(1, 2), (u, 2), (2, 1), (1, 1)]
        for kt, pt in pairs:
            for ct in sorted(set((1, u, 32))):
                if u > 5 and (kt, pt) in ((2, 1), (1, 1)) and ct != 1:
                    continue
                # Factor 12 and 15 with c unrolled: the file holds the dead
                # unrolled oj body times U copies of c, hundreds of MB per run.
                if u >= 12 and ct != 1:
                    continue
                runs.append(("id", [kt, pt, 16, ct, 3, 3], u))
    runs.append(("id", [1, 1, 16, 1, 3, 3], 1))
    runs.append(("id", [1, 1, 16, 32, 3, 3], 1))
    # Pluto's own (skewed) schedule, for comparison.
    for u in (2, 3, 8):
        runs.append(("sk", [1, 1, 16, 32, 65, 193], u))
        runs.append(("sk", [u, 1, 16, 32, 65, 193], u))
        runs.append(("sk", [1, u, 16, 32, 65, 193], u))
        runs.append(("sk", [u, u, 16, 32, 65, 193], u))
    runs.append(("sk", [1, 1, 16, 32, 65, 193], 1))
    return runs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--grid", action="store_true")
    ap.add_argument("--run", nargs=7, metavar=("SCHED", "TK", "TP", "TI", "TC", "TR", "TS"))
    ap.add_argument("--ufactor", type=int, default=3)
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--analyse", nargs="+", metavar="OUT_C")
    ap.add_argument("--jobs", type=int, default=1)
    args = ap.parse_args()
    if args.analyse:
        for p in args.analyse:
            r = analyse(p)
            print("%s\t%s" % (p, "\t".join("%s=%s" % (c, r.get(c, "-")) for c in COLUMNS if c in r)))
        return
    runs = grid() if args.grid else []
    if args.run:
        runs.append((args.run[0], [int(x) for x in args.run[1:]], args.ufactor))
    if not runs:
        ap.error("nothing to run")
    os.makedirs(OUT, exist_ok=True)
    tsv = os.path.join(OUT, "results.tsv")
    new = not os.path.exists(tsv)

    def job(r):
        return probe(r[0], r[1], r[2], args.force)

    args.jobs = min(args.jobs, MAX_JOBS)
    if args.jobs > 1:
        # Each row is written as soon as its run ends, so an interrupted grid
        # keeps what it finished.
        from concurrent.futures import ThreadPoolExecutor, as_completed
        pool = ThreadPoolExecutor(args.jobs)
        results = (f.result() for f in as_completed([pool.submit(job, r) for r in runs]))
    else:
        results = map(job, runs)
    with open(tsv, "a") as f:
        if new:
            f.write("\t".join(COLUMNS) + "\n")
        for row in results:
            if row is None:
                continue
            f.write("\t".join(row[c] for c in COLUMNS) + "\n")
            f.flush()
            print("%-24s pluto=%-7s %4ss (Uk,Up,Uc,Ur,Us)=(%s,%s,%s,%s,%s) share=%s order_kept=%s"
                  " k_outside_c=%s order=%s"
                  % (row["name"], row["pluto"], row["seconds"], row["Uk"], row["Up"], row["Uc"],
                     row["Ur"], row["Us"], row["share_of_work"], row["order_kept"], row["k_outside_c"],
                     row["loop_order"]))
            sys.stdout.flush()


if __name__ == "__main__":
    main()

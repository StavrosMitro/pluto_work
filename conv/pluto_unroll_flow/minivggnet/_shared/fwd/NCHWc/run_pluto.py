#!/usr/bin/env python3
"""Step 1 of the NCHWc plan: run Pluto on conv_nchwc_rb.c for every layer, B
and register block RBP x RBQ.

    run_pluto.py        -> pluto/<layer>_B<b>_p<RBP>q<RBQ>/{input.c,out.c,out.log,command.txt}
                           pluto/results.tsv

Flags: --pet --noparallel --identity --notile --nounrolljam (PLUTO_COMMANDS.md,
C7). Each output is checked: the program's checksum, the loop order Pluto
kept (last T(S2) line), and the loop it marked as the vector loop.

Configurations: conv1_2 (B = 8, 16, 32) and conv2_2 (B = 8, 16, 32, 64);
every RBP x RBQ that divides the image and has at most 30 sums (LMUL 1 with
two weight registers; LMUL 2, 4, 8 use the ones with at most 14, 6, 2).

At most 2 Pluto runs at a time, 2 GB each (the machine has 7 GB). A folder
that already has out.c is not run again.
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

from workspace_paths import os
import re
import resource
from workspace_paths import subprocess
from concurrent.futures import ThreadPoolExecutor, as_completed

HERE = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc'))
SRC = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/conv_nchwc_rb.c'))
OUT = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/pluto'))
PLUTO = os.path.expanduser("~/pluto/polycc")
FLAGS = ["--pet", "--noparallel", "--identity", "--notile", "--nounrolljam"]
LAYERS = {"conv1_2": dict(C=32, K=32, P=32, Q=32, B=(8, 16, 32), ref="checksum -6895.0"),
          "conv2_2": dict(C=64, K=64, P=16, Q=16, B=(8, 16, 32, 64), ref="checksum -1477.0")}
SHAPES = [(p, q) for p in (1, 2, 4, 8, 16) for q in (1, 2, 4, 8, 16) if p * q <= 30]
MEM = 2 * 1024 ** 3


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (MEM, MEM))


def configs():
    for layer, L in LAYERS.items():
        for b in L["B"]:
            for rbp, rbq in SHAPES:
                if L["P"] % rbp == 0 and L["Q"] % rbq == 0:
                    yield layer, b, rbp, rbq


def name_of(layer, b, rbp, rbq):
    return "%s_B%d_p%dq%d" % (layer, b, rbp, rbq)


def run(layer, b, rbp, rbq):
    L = LAYERS[layer]
    d = os.path.join(OUT, name_of(layer, b, rbp, rbq))
    os.makedirs(d, exist_ok=True)
    defs = ["-DN=1", "-DC=%d" % L["C"], "-DK=%d" % L["K"], "-DP=%d" % L["P"], "-DQ=%d" % L["Q"],
            "-DB=%d" % b, "-DRBP=%d" % rbp, "-DRBQ=%d" % rbq]
    res = dict(name=name_of(layer, b, rbp, rbq), layer=layer, B=b, RBP=rbp, RBQ=rbq)
    if not os.path.exists(os.path.join(d, "out.c")):
        subprocess.run(["gcc", "-E", "-P"] + defs + [SRC, "-o", "input.c"], cwd=d, check=True)
        open(os.path.join(d, "command.txt"), "w").write(
            "gcc -E -P %s conv_nchwc_rb.c -o input.c\n~/pluto/polycc input.c %s --debug -o out.c > out.log 2>&1\n"
            % (" ".join(defs), " ".join(FLAGS)))
        with open(os.path.join(d, "out.log"), "w") as f:
            try:
                rc = subprocess.run([PLUTO, "input.c"] + FLAGS + ["--debug", "-o", "out.c"], cwd=d, stdout=f,
                                    stderr=subprocess.STDOUT, timeout=600, preexec_fn=limit).returncode
            except subprocess.TimeoutExpired:
                rc = "timeout"
        for h in (".srcfilename", ".outfilename", ".regtile", "out.pluto.cloog"):
            if os.path.exists(os.path.join(d, h)):
                os.remove(os.path.join(d, h))
        res["pluto"] = "ok" if rc == 0 else str(rc)
    else:
        res["pluto"] = "ok"
    out = os.path.join(d, "out.c")
    if res["pluto"] != "ok" or not os.path.exists(out):
        res.update(checksum="-", order="-", vector="-")
        return res
    t = [l for l in open(os.path.join(d, "out.log")) if l.startswith("T(S2)")]
    res["order"] = re.sub(r"\b\d+, ", "", t[-1].strip()[len("T(S2): "):]) if t else "-"
    m = re.search(r"lbv=([^;]*);\s*ubv=([^;]*);\s*(?:#pragma[^\n]*\n\s*)*for \((t\d+)=lbv", open(out).read())
    res["vector"] = "%s..%s" % (m.group(1), m.group(2)) if m else "none"
    r = subprocess.run("gcc -w -O1 out.c -o o.bin && ./o.bin; rm -f o.bin", shell=True, cwd=d,
                       capture_output=True, text=True, preexec_fn=limit)
    res["checksum"] = "matches" if r.stdout.strip() == L["ref"] else (r.stdout.strip() or "no output")
    return res


def main():
    os.makedirs(OUT, exist_ok=True)
    jobs = list(configs())
    results = []
    with ThreadPoolExecutor(2) as ex:
        for f in as_completed([ex.submit(run, *j) for j in jobs]):
            results.append(f.result())
    results.sort(key=lambda r: (r["layer"], r["B"], r["RBP"], r["RBQ"]))
    cols = ["name", "layer", "B", "RBP", "RBQ", "pluto", "checksum", "vector", "order"]
    with open(os.path.join(OUT, "results.tsv"), "w") as f:
        f.write("\t".join(cols) + "\n")
        for r in results:
            f.write("\t".join(str(r[c]) for c in cols) + "\n")
    bad = [r["name"] for r in results if r["pluto"] != "ok" or r["checksum"] != "matches"]
    print("%d configurations -> pluto/, summary pluto/results.tsv; %d not ok %s" % (len(results), len(bad), bad))


if __name__ == "__main__":
    main()

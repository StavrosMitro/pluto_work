#!/usr/bin/env python3
"""Run Pluto on the register-blocked NCHWc input in its two forms and check
that both give the same code.

  form A  georganas_nchwc_input.c         the paper's loop order (k, c, p, q);
          --identity with tiles larger than every loop, so nothing is cut and
          only the intra-tile step runs (it moves k innermost)
  form B  georganas_nchwc_kinner_input.c  k written innermost (c, p, q, k);
          --identity --notile
  form A0 form A with Pluto's default tile sizes (32), for B = 64 only: shows
          whether the default tile cuts the k loop

For every layer, B and register block RBP x RBQ of the plan, one folder
runs/<layer>_B<b>_p<RBP>q<RBQ>_<form>/ with input.c, tile.sizes (A, A0),
out.c, out.log, command.txt. Summary: runs/forms.tsv.

At most 2 Pluto runs at a time, 2 GB each (the machine has 7 GB).
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/out_of_plan/C7_input_forms'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

from workspace_paths import os
import re
import resource
from workspace_paths import subprocess
from concurrent.futures import ThreadPoolExecutor, as_completed

HERE = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc'))  # nchwc/
OUT = str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/out_of_plan/C7_input_forms/runs'))
PLUTO = os.path.expanduser("~/pluto/polycc")
LAYERS = {"conv1_2": dict(C=32, K=32, P=32, Q=32, B=(8, 16, 32), ref="checksum -6895.0"),
          "conv2_2": dict(C=64, K=64, P=16, Q=16, B=(8, 16, 32, 64), ref="checksum -1477.0")}
# Register blocks that divide the image and fit LMUL 1 (at most 30 sums with 2
# weight registers); LMUL 2, 4, 8 use the ones with at most 14, 6, 2 sums.
SHAPES = [(p, q) for p in (1, 2, 4, 8, 16) for q in (1, 2, 4, 8, 16) if p * q <= 30]
MEM = 2 * 1024 ** 3


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (MEM, MEM))


def canon(path):
    """The kernel loop nest with the tN renamed in order of appearance."""
    lines = open(path).read().split("\n")
    a = next(i for i, l in enumerate(lines) if l.startswith("void conv_kernel"))
    b = next(i for i, l in enumerate(lines) if l.startswith("int printf"))
    body = [l.strip() for l in lines[a:b] if l.strip().startswith(("for (", "lbv=", "ubv=", "O[", "if ("))]
    names = {}

    def ren(m):
        return names.setdefault(m.group(0), "v%d" % len(names))

    return [re.sub(r"\bt\d+\b", ren, l) for l in body]


def vector_loop(path):
    text = open(path).read()
    m = re.search(r"lbv=([^;]*);\s*ubv=([^;]*);", text)
    return "%s..%s" % (m.group(1), m.group(2)) if m else "none"


def run(layer, b, rbp, rbq, form):
    L = LAYERS[layer]
    name = "%s_B%d_p%dq%d_%s" % (layer, b, rbp, rbq, form)
    d = os.path.join(OUT, name)
    os.makedirs(d, exist_ok=True)
    src = (os.path.join(os.path.dirname(os.path.abspath(__file__)), "georganas_nchwc_kinner_input.c") if form == "B" else os.path.join(os.path.dirname(os.path.abspath(__file__)), "georganas_nchwc_input.c"))
    defs = ["-DN=1", "-DC=%d" % L["C"], "-DK=%d" % L["K"], "-DP=%d" % L["P"], "-DQ=%d" % L["Q"],
            "-DB=%d" % b, "-DRBP=%d" % rbp, "-DRBQ=%d" % rbq]
    subprocess.run(["gcc", "-E", "-P"] + defs + [src, "-o", "input.c"], cwd=d, check=True)
    flags = ["--pet", "--noparallel", "--identity", "--nounrolljam"]
    if form == "B":
        flags.append("--notile")
    elif form == "A":
        open(os.path.join(d, "tile.sizes"), "w").write("1024\n" * 10)
    open(os.path.join(d, "command.txt"), "w").write(
        "gcc -E -P %s %s -o input.c\n~/pluto/polycc input.c %s --debug -o out.c > out.log 2>&1%s\n"
        % (" ".join(defs), os.path.basename(src), " ".join(flags),
           "   # tile.sizes: 1024 on every line" if form == "A" else
           ("   # default tile sizes (32)" if form == "A0" else "")))
    with open(os.path.join(d, "out.log"), "w") as f:
        try:
            rc = subprocess.run([PLUTO, "input.c"] + flags + ["--debug", "-o", "out.c"], cwd=d, stdout=f,
                                stderr=subprocess.STDOUT, timeout=600, preexec_fn=limit).returncode
        except subprocess.TimeoutExpired:
            rc = "timeout"
    for h in (".srcfilename", ".outfilename", ".regtile", "out.pluto.cloog"):
        if os.path.exists(os.path.join(d, h)):
            os.remove(os.path.join(d, h))
    res = dict(name=name, layer=layer, B=b, RBP=rbp, RBQ=rbq, form=form, rc=str(rc), checksum="-",
               order="-", vector="-")
    out = os.path.join(d, "out.c")
    if rc != 0 or not os.path.exists(out):
        return res
    t = [l for l in open(os.path.join(d, "out.log")) if l.startswith("T(S1)")]
    res["order"] = t[-1].strip()[len("T(S1): "):] if t else "-"
    res["vector"] = vector_loop(out)
    r = subprocess.run("gcc -w -O1 out.c -o o.bin && ./o.bin; rm -f o.bin", shell=True, cwd=d,
                       capture_output=True, text=True, preexec_fn=limit)
    res["checksum"] = "matches" if r.stdout.strip() == L["ref"] else (r.stdout.strip() or "no output")
    return res


def main():
    jobs = []
    for layer, L in LAYERS.items():
        for b in L["B"]:
            for rbp, rbq in SHAPES:
                if rbp > L["P"] or rbq > L["Q"]:
                    continue
                forms = ("A", "B", "A0") if b == 64 else ("A", "B")
                for form in forms:
                    jobs.append((layer, b, rbp, rbq, form))
    os.makedirs(OUT, exist_ok=True)
    results = []
    with ThreadPoolExecutor(2) as ex:
        for f in as_completed([ex.submit(run, *j) for j in jobs]):
            results.append(f.result())
    by = dict(((r["layer"], r["B"], r["RBP"], r["RBQ"], r["form"]), r) for r in results)
    cols = ["layer", "B", "RBP", "RBQ", "form", "rc", "checksum", "vector", "same_as_B", "order"]
    with open(os.path.join(OUT, "forms.tsv"), "w") as f:
        f.write("\t".join(cols) + "\n")
        for k in sorted(by):
            r = by[k]
            other = by.get(k[:4] + ("B",))
            same = "-"
            if r["form"] != "B" and other and r["rc"] == "0" and other["rc"] == "0":
                same = "yes" if canon(os.path.join(OUT, r["name"], "out.c")) == \
                    canon(os.path.join(OUT, other["name"], "out.c")) else "NO"
            r["same_as_B"] = same
            f.write("\t".join(str(r[c]) for c in cols) + "\n")
    print("%d runs -> runs/<name>/, summary runs/forms.tsv" % len(results))


if __name__ == "__main__":
    main()

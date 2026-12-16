#!/usr/bin/env python3
"""Static check of every kernel of pluto_coalesced_v2_flow: compile with the board flags, disassemble, inspect the
loops that hold the MAC (vfmacc). No board, no Spike.

    python3 -B conv/pluto_coalesced_v2_flow/investigation/scripts/static_check.py [--layer conv2_1] [--cell fwd/NHWC]
        [--flow pluto_coalesced_flow] [--jobs 8] [--out investigation/static_check.tsv]

Per kernel (each source of the cell's measurements.csv: simple.c and rvv/*.c):
- MAC loops = innermost loops (a backward branch with no other backward branch inside) that hold at least one vfmacc.
- hot loop = the MAC loop with the most vfmacc (ties: the shorter body). instr_per_fma, vload_per_fma,
  scalar_per_fma: instructions of its body per vfmacc. This is the static cost of the inner MAC, not the cycles.
- sp_in_mac_loops: loads/stores addressed by sp inside any MAC loop = spills in the inner MAC (rule: 0).
- sp_total: loads/stores addressed by sp anywhere in the object (prologue/epilogue saves included, up to ~26).
- vector spills (whole-register vs*r.v / vl*re*.v) are counted in sp_total too.
Flags: the FPGA flags of experiments/pluto_coalesced_flow/conv2_2_board/build.py (-O3 -fno-fast-math
-ffp-contract=off -fcommon -fno-unroll-loops ..., rv64imafc_zve64f / lp64), compiled -c with the local clang
(~/ara/install, the board builds use the same flags on coroni). --flow compares another flow tree with the same cells.
"""
import argparse
import csv
import os
import re
import statistics
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

V2 = Path(__file__).resolve().parents[2]
TOOLS = Path(os.path.expanduser("~/ara/install/riscv-llvm"))
CC, OBJDUMP = TOOLS / "bin/clang", TOOLS / "bin/llvm-objdump"
FLAGS = ["--target=riscv64-unknown-elf", "-march=rv64imafc_zve64f", "-mabi=lp64", "-mno-relax",
         f"--sysroot={TOOLS / 'riscv64-unknown-elf'}", "-fno-vectorize", "-fno-slp-vectorize", "-mllvm",
         "-scalable-vectorization=off", "-mllvm", "-riscv-v-vector-bits-min=0", "-mno-implicit-float",
         "-mcmodel=medany", "-O3", "-fno-fast-math", "-ffp-contract=off", "-fcommon", "-fno-unroll-loops",
         "-fno-builtin-printf", "-ffunction-sections", "-fdata-sections", "-std=gnu99",
         "-Wno-unused-command-line-argument", "-DFPGA=1", "-c"]
LAYERS = ("conv2_2", "conv2_1", "conv1_2", "conv1_1")
LINE = re.compile(r"\s*([0-9a-f]+):\s+(\S+)\s*(.*)")
TARGET = re.compile(r"0x([0-9a-f]+)|\b([0-9a-f]+)\s*<")
SCALAR_MEMORY = {"ld", "lw", "lwu", "lh", "lhu", "lb", "lbu", "sd", "sw", "sh", "sb", "flw", "fld", "fsw", "fsd"}


def branch_target(mnemonic, operands):
    if not (mnemonic.startswith("b") or mnemonic == "j"):
        return None
    match = TARGET.search(operands)
    return int(match[1] or match[2], 16) if match else None


def classify(mnemonic):
    if mnemonic.startswith("vfmacc"):
        return "vfmacc"
    if re.match(r"v(l|ls|lux|lox)e\d|vl\d+re", mnemonic):
        return "vload"
    if mnemonic.startswith("v"):
        return "vector"
    return "scalar"


def sp_access(mnemonic, operands, previous):
    if mnemonic in SCALAR_MEMORY and operands.endswith("(sp)"):
        return True
    # whole-register vector spill: addi aX, sp, off ; vs1r.v / vl1re32.v v, (aX)
    if re.match(r"vs\d+r\.v|vl\d+re\d+\.v", mnemonic):
        base = operands.rsplit("(", 1)[-1].rstrip(")")
        return any(m == "addi" and o.startswith(base + ",") and ", sp," in o for _, m, o in previous[-4:])
    return False


def analyze(path, work):
    obj = Path(work) / (re.sub(r"[^A-Za-z0-9_.-]", "_", str(path)) + ".o")
    compiled = subprocess.run([str(CC), *FLAGS, str(path), "-o", str(obj)], capture_output=True, text=True)
    if compiled.returncode:
        return dict(error=compiled.stderr.strip().splitlines()[-1][:200] if compiled.stderr else "compile failed")
    dump = subprocess.run([str(OBJDUMP), "-d", "--no-show-raw-insn", str(obj)], capture_output=True, text=True,
                          check=True).stdout
    obj.unlink()
    code = [(int(m[1], 16), m[2], m[3]) for m in map(LINE.match, dump.splitlines()) if m]
    index = {address: i for i, (address, _, _) in enumerate(code)}
    sp = [sp_access(mn, ops, code[max(0, i - 4):i]) for i, (_, mn, ops) in enumerate(code)]
    loops = []
    for i, (address, mnemonic, operands) in enumerate(code):
        target = branch_target(mnemonic, operands)
        if target is None or target >= address or target not in index:
            continue
        start = index[target]
        if any((t := branch_target(m, o)) is not None and start <= index.get(t, -1) < j
               for j, (_, m, o) in enumerate(code[start:i], start)):
            continue                                    # not innermost
        kinds = Counter(classify(m) for _, m, _ in code[start:i + 1])
        if kinds["vfmacc"]:
            loops.append((kinds["vfmacc"], -(i + 1 - start), start, i, kinds))
    result = dict(instructions=len(code), sp_total=sum(sp), mac_loops=len(loops),
                  vslide=sum(m.startswith("vslide") for _, m, _ in code),
                  vfred=sum(m.startswith("vfred") for _, m, _ in code))
    if not loops:
        return dict(result, error="no MAC loop")
    fmas, negative_body, start, end, kinds = max(loops)
    body = -negative_body
    result.update(hot_body=body, hot_vfmacc=fmas, instr_per_fma=round(body / fmas, 3),
                  vload_per_fma=round(kinds["vload"] / fmas, 3), scalar_per_fma=round(kinds["scalar"] / fmas, 3),
                  sp_in_mac_loops=sum(sum(sp[s:e + 1]) for _, _, s, e, _ in loops))
    return result


def kernels(root, layers, cells):
    for layer in layers:
        for manifest in sorted((root / "minivggnet" / layer).glob("**/measurements.csv")):
            cell = str(manifest.parent.relative_to(root / "minivggnet" / layer))
            if "update" in cell.split("/") or (cells and cell not in cells):
                continue
            seen = set()
            with manifest.open(newline="") as stream:
                for row in csv.DictReader(stream):
                    if row["source"] not in seen:
                        seen.add(row["source"])
                        yield layer, cell, row


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--layer", action="append", choices=LAYERS)
    parser.add_argument("--cell", action="append")
    parser.add_argument("--flow", default="pluto_coalesced_v2_flow")
    parser.add_argument("--jobs", type=int, default=os.cpu_count())
    parser.add_argument("--out", type=Path)
    options = parser.parse_args()
    root = V2.parent / options.flow
    todo = list(kernels(root, options.layer or LAYERS, set(options.cell or ())))
    with tempfile.TemporaryDirectory(prefix="static-check-") as work, ThreadPoolExecutor(options.jobs) as pool:
        results = list(pool.map(lambda item: analyze(root / "minivggnet" / item[0] / item[1] / item[2]["source"], work),
                                todo))
    columns = ["layer", "cell", "source", "variant", "lmul", "schedule", "vector_registers", "uk", "error",
               "instructions", "mac_loops", "hot_body", "hot_vfmacc", "instr_per_fma", "vload_per_fma",
               "scalar_per_fma", "sp_in_mac_loops", "sp_total", "vslide", "vfred"]
    rows = [dict({k: row.get(k, "") for k in ("variant", "lmul", "schedule", "vector_registers", "uk")},
                 layer=layer, cell=cell, source=row["source"], **result)
            for (layer, cell, row), result in zip(todo, results)]
    out = options.out or root / "investigation/static_check.tsv"
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, columns, delimiter="\t", lineterminator="\n", extrasaction="ignore")
        writer.writeheader()
        writer.writerows(rows)
    groups = defaultdict(list)
    for row in rows:
        groups[(row["layer"], row["cell"])].append(row)
    print(f"{'layer':8} {'cell':27} {'n':>4} {'err':>3} {'regs>32':>7} {'spill':>5} "
          f"{'min i/F':>7} {'med i/F':>7} {'min vle/F':>9} {'simple i/F':>10}  best variant")
    for (layer, cell), group in groups.items():
        good = [r for r in group if not r.get("error")]
        ratios = [r["instr_per_fma"] for r in good]
        best = min(good, key=lambda r: r["instr_per_fma"]) if good else {}
        simple = next((r for r in good if r["source"] == "simple.c"), {})
        over = sum(int(r["vector_registers"] or 0) > 32 for r in group)
        spill = sum(r["sp_in_mac_loops"] > 0 for r in good)
        print(f"{layer:8} {cell:27} {len(group):4} {len(group) - len(good):3} {over:7} {spill:5} "
              f"{min(ratios, default=0):7.2f} {statistics.median(ratios) if ratios else 0:7.2f} "
              f"{min((r['vload_per_fma'] for r in good), default=0):9.2f} {simple.get('instr_per_fma', 0):10.2f}  "
              f"{best.get('variant', '-')}")
    errors = [r for r in rows if r.get("error")]
    for row in errors[:10]:
        print("ERROR", row["layer"], row["cell"], row["source"], row["error"], file=sys.stderr)
    print(f"wrote {out} ({len(rows)} kernels, {len(errors)} errors)")


if __name__ == "__main__":
    main()

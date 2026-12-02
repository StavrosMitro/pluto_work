#!/usr/bin/env python3
"""Compare each kernel's machine code in the network ELF with the measured ELF.

For every net of selection.json and both layers it disassembles the kernel
function in bin/vgg_<net>.elf (<layer>_dse_<kernel>) and in the ELF the FPGA
measurement ran (dse_<kernel>), and normalizes what only the link changes:

  - addresses become offsets from the function start;
  - branch/jump targets become function offsets or callee names;
  - auipc immediates become PCREL, and the low-part users of an auipc result
    (addi / loads / stores on that register) become <symbol>+<offset>;
  - the conv1_2_/conv2_2_ prefix that lets two layers share one ELF is removed.

Then it compares the instruction lists. It also reports the address of the
function and of the kernel's arrays modulo 64 (a cache line of the LLC is 64 B),
because placement is what the link may still change.

  python3 vggnet_fwd/compare_code.py   -> results/code_compare.json + a table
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

import bisect
import json
from pathlib import Path
import re
from workspace_paths import subprocess

HERE = _ws.resource(_workspace_root / 'networks/minivggnet')
CONV = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
BIN = _ws.resource(Path.home() / "ara/install/riscv-llvm/bin")
STORES = re.compile(r"^(s[bhwd]|fs[hwd]|vs\S*|c\.s\S*)$")
BRANCHES = re.compile(r"^(b\S*|j|jal|jr|ret|c\.j\S*|c\.b\S*)$")


def symbols(elf):
    out = subprocess.check_output([_ws.resource(BIN / "llvm-nm"), "-n", "-S", "--defined-only", str(elf)], text=True)
    table = []
    for line in out.splitlines():
        f = line.split()
        if len(f) == 4:
            table.append((int(f[0], 16), int(f[1], 16), f[3]))
    table.sort()
    return table


def strip_prefix(name):
    return re.sub(r"^conv[12]_2_", "", name)


def where(table, addr):
    keys = [t[0] for t in table]
    i = bisect.bisect_right(keys, addr) - 1
    while i >= 0:
        start, size, name = table[i]
        if start <= addr < start + max(size, 1):
            return f"{strip_prefix(name)}+{addr - start:#x}"
        i -= 1
    return f"?{addr:#x}"


def disassemble(elf, symbol):
    out = subprocess.check_output([_ws.resource(BIN / "llvm-objdump"), "--mattr=+v,+d", "-d", "--no-show-raw-insn",
                                   f"--disassemble-symbols={symbol}", str(elf)], text=True)
    insns = []
    for line in out.splitlines():
        m = re.match(r"^\s*([0-9a-f]+):\s+(\S+)\s*(.*)$", line)
        if m:
            insns.append((int(m.group(1), 16), m.group(2), m.group(3).strip()))
    assert insns, (elf, symbol)
    return insns


def normalize(elf, symbol):
    table = symbols(elf)
    insns = disassemble(elf, symbol)
    start = insns[0][0]
    hi = {}  # register -> value of its auipc
    out = []
    for pc, op, args in insns:
        ops = [a.strip() for a in args.split(",")] if args else []
        text = None
        if op == "auipc":
            imm = int(ops[1], 16)
            if imm & 0x80000:
                imm -= 0x100000
            hi[ops[0]] = pc + (imm << 12)
            text = f"auipc {ops[0]}, PCREL"
        elif BRANCHES.match(op):
            m = re.search(r"0x([0-9a-f]+) <([^>]+)>", args)
            if m:
                target = int(m.group(1), 16)
                inside = start <= target <= insns[-1][0]
                label = f"<+{target - start:#x}>" if inside else f"<{strip_prefix(m.group(2))}>"
                text = f"{op} {args[:m.start()].strip()} {label}"
        else:
            m = re.match(r"^(-?0x[0-9a-f]+)\((\w+)\)$", ops[-1]) if ops else None
            if m and m.group(2) in hi:  # load/store off an auipc register
                target = hi[m.group(2)] + int(m.group(1), 16)
                text = f"{op} {', '.join(ops[:-1])}, %lo({where(table, target)})({m.group(2)})"
            elif op in ("addi", "addiw") and len(ops) == 3 and ops[1] in hi:
                target = hi[ops[1]] + int(ops[2], 16)
                text = f"{op} {ops[0]}, {ops[1]}, %lo({where(table, target)})"
            elif op == "mv" and len(ops) == 2 and ops[1] in hi:
                # addi rd, rs, 0 is printed as mv when the symbol's low 12 bits are 0.
                text = f"addi {ops[0]}, {ops[1]}, %lo({where(table, hi[ops[1]])})"
        out.append(text or f"{op} {args}")
        # The first operand is a destination except for stores and branches.
        if ops and op != "auipc" and not STORES.match(op) and not BRANCHES.match(op):
            hi.pop(ops[0], None)
    return start, out


def data_alignment(elf, layer):
    names = {"I", "W", "bias", "F", "O"}
    result = {}
    for addr, size, name in symbols(elf):
        base = strip_prefix(name)
        if base in names and (layer is None or name.startswith(layer + "_")):
            result[base] = addr % 64
    return result


def main():
    selection = json.loads((_ws.resource(_workspace_root / 'networks/minivggnet/selection.json')).read_text())
    rows = []
    for e in selection:
        net_elf = _ws.resource(_ws.resource(_workspace_root / 'networks/pluto_unroll_flow/minivggnet/bin') / f"vgg_{e['net']}.elf")
        if not net_elf.exists():
            continue
        for layer, l in e["layers"].items():
            fn = f"dse_{l['kernel']}"
            ref_elf = _ws.resource(CONV / l["measured"]["elf"])
            ref_start, ref = normalize(ref_elf, fn)
            net_start, net = normalize(net_elf, f"{layer}_{fn}")
            diffs = [i for i in range(max(len(ref), len(net)))
                     if i >= len(ref) or i >= len(net) or ref[i] != net[i]]
            rows.append(dict(
                net=e["net"], layer=layer, kernel=l["kernel"], measured_elf=l["measured"]["elf"],
                instructions_measured=len(ref), instructions_network=len(net),
                identical=not diffs, differing_instructions=len(diffs),
                first_differences=[dict(index=i, measured=ref[i] if i < len(ref) else None,
                                        network=net[i] if i < len(net) else None) for i in diffs[:5]],
                function_mod64_measured=ref_start % 64, function_mod64_network=net_start % 64,
                arrays_mod64_measured=data_alignment(ref_elf, None),
                arrays_mod64_network=data_alignment(net_elf, layer)))
            r = rows[-1]
            print(f"{r['net']:15} {layer} {l['kernel']:28} instr {len(ref):5}/{len(net):5} "
                  f"{'IDENTICAL' if r['identical'] else 'DIFFERENT (%d)' % len(diffs)}  "
                  f"fn%64 {r['function_mod64_measured']:2}/{r['function_mod64_network']:2}  "
                  f"arrays%64 {r['arrays_mod64_measured']} / {r['arrays_mod64_network']}")
    (_ws.resource(_workspace_root / 'networks/minivggnet/results')).mkdir(exist_ok=True)
    (_ws.resource(_workspace_root / 'results/conv/vggnet_fwd/results/code_compare.json')).write_text(json.dumps(rows, indent=2) + "\n")
    print(f"{sum(r['identical'] for r in rows)}/{len(rows)} kernel functions identical after normalization")


if __name__ == "__main__":
    main()

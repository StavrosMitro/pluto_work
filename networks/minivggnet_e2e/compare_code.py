#!/usr/bin/env python3
"""Compare the machine code of every selected kernel in the network ELF with the measured image (normalized).

  python3 compare_code.py <net> [--elf build/bin/e2e_<net>_fpga.elf] [--fetch]

For each slot: the kernel function of the network ELF (symbol <slot_id>__<name>, renamed by build_slots.py) is
disassembled and normalized (addresses -> offsets, branch targets -> offsets/callee, auipc/%lo pairs -> symbol+offset,
slot prefix removed) exactly as networks/pluto_unroll_flow/minivggnet/compare_code.py does, and compared with the same function in the ELF of
the measurement. Where the measured ELF lives:
  - conv1_2/conv2_2 dInput/dW (n32_exhaustive): artifacts/conv/fpga/<suite>/build/<group>/<name>/study.elf (local);
  - the other suites: the image of the measurement is found through its `image_key` (BUILT*.json of the suite), and the
    ELF is searched in build/measured/coroni_elfs.txt (index of ~/pluto_work_runs on coroni); --fetch copies it to
    build/measured/ with scp (read only on coroni).
Result: build/measured/code_compare_<net>.json and a table. A slot with no measured ELF is reported as such, never as identical.
"""
import argparse, bisect, hashlib, json, os, re, subprocess, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
W = HERE
while not (W / '.workspace-root').exists():
    W = W.parent
BIN = Path.home() / 'ara/install/riscv-llvm/bin'
STORES = re.compile(r'^(s[bhwd]|fs[hwd]|vs\S*|c\.s\S*)$')
BRANCHES = re.compile(r'^(b\S*|j|jal|jr|ret|c\.j\S*|c\.b\S*)$')


def run(cmd):
    return subprocess.check_output(cmd, text=True, stderr=subprocess.DEVNULL)


def symbols(elf):
    table = []
    for line in run([str(BIN / 'llvm-nm'), '-n', '-S', '--defined-only', str(elf)]).splitlines():
        f = line.split()
        if len(f) == 4:
            table.append((int(f[0], 16), int(f[1], 16), f[3]))
    table.sort()
    return table


def strip_prefix(name):
    return re.sub(r'^\w+?__', '', name)        # <slot_id>__ added by build_slots.py


def where(table, addr):
    keys = [t[0] for t in table]
    i = bisect.bisect_right(keys, addr) - 1
    while i >= 0:
        start, size, name = table[i]
        if start <= addr < start + max(size, 1):
            return f'{strip_prefix(name)}+{addr - start:#x}'
        i -= 1
    return '?const'     # unresolved: literal pool / rodata constant, its address is a link detail


def disassemble(elf, symbol):
    out = run([str(BIN / 'llvm-objdump'), '--mattr=+v,+d', '-d', '--no-show-raw-insn', f'--disassemble-symbols={symbol}', str(elf)])
    insns = []
    for line in out.splitlines():
        m = re.match(r'^\s*([0-9a-f]+):\s+(\S+)\s*(.*)$', line)
        if m:
            insns.append((int(m.group(1), 16), m.group(2), m.group(3).strip()))
    return insns


def normalize(elf, symbol):
    insns = disassemble(elf, symbol)
    if not insns:
        return None, None
    table = symbols(elf)
    start = insns[0][0]
    hi, out, val = {}, [], {}
    for pc, op, args in insns:
        ops = [a.strip() for a in args.split(',')] if args else []
        text = None
        if op == 'auipc':
            imm = int(ops[1], 16)
            if imm & 0x80000:
                imm -= 0x100000
            hi[ops[0]] = pc + (imm << 12)
            text = f'auipc {ops[0]}, PCREL'
        elif op == 'jalr' and re.match(r'^(-?0x[0-9a-f]+)\((\w+)\)', args) and re.match(r'^(-?0x[0-9a-f]+)\((\w+)\)', args).group(2) in hi:
            m = re.match(r'^(-?0x[0-9a-f]+)\((\w+)\)', args)      # auipc ra / jalr: call of a function through its address
            text = f"jalr {', '.join(ops[:-1]) if len(ops) > 1 else ''} %lo({where(table, hi[m.group(2)] + int(m.group(1), 16))})".replace('jalr  ', 'jalr ')
        elif BRANCHES.match(op):
            m = re.search(r'0x([0-9a-f]+) <([^>]+)>', args)
            if m:
                target = int(m.group(1), 16)
                inside = start <= target <= insns[-1][0]
                label = f'<+{target - start:#x}>' if inside else f'<{strip_prefix(m.group(2))}>'
                text = f"{op} {args[:m.start()].strip()} {label}"
        else:
            m = re.match(r'^(-?0x[0-9a-f]+)\((\w+)\)$', ops[-1]) if ops else None
            if m and m.group(2) in hi:
                target = hi[m.group(2)] + int(m.group(1), 16)
                text = f"{op} {', '.join(ops[:-1])}, %lo({where(table, target)})({m.group(2)})"
            elif op in ('addi', 'addiw') and len(ops) == 3 and ops[1] in hi:
                absval = hi[ops[1]] + int(ops[2], 16)
                val[ops[0]] = absval
                text = f'{op} {ops[0]}, {ops[1]}, %lo({where(table, absval)})'
                text = f'{op} {ops[0]}, {ops[1]}, ADDR'      # the symbol is resolved where the register is used
            elif op == 'mv' and len(ops) == 2 and ops[1] in hi:
                val[ops[0]] = hi[ops[1]]
                text = f'addi {ops[0]}, {ops[1]}, ADDR'
            elif m and m.group(2) in val:                    # load/store off a register that holds a symbol address
                text = f"{op} {', '.join(ops[:-1])}, {where(table, val[m.group(2)] + int(m.group(1), 16))}"
            elif op in ('addi', 'addiw') and len(ops) == 3 and ops[1] in val and re.match(r'^-?\d+$|^-?0x[0-9a-f]+$', ops[2]):
                val[ops[0]] = val[ops[1]] + int(ops[2], 0)
                text = f'{op} {ops[0]}, {ops[1]}, ADDR+'
        out.append(text or f'{op} {args}')
        if ops and op != 'auipc' and not STORES.match(op) and not BRANCHES.match(op):
            hi.pop(ops[0], None)
            if text is None or 'ADDR' not in text:
                val.pop(ops[0], None)
    return start, out


# ---------------------------------------------------------------------------------------------- locating the measured ELF
def image_keys():
    """source path / kernel.c sha256 -> image_key, from the BUILT*.json files of the suites."""
    idx = {}
    for f in list((W / 'experiments').rglob('BUILT*.json')) + list((W / 'conv').rglob('BUILT*.json')):
        try:
            d = json.loads(f.read_text())
        except Exception:
            continue
        stack = [d]
        while stack:
            x = stack.pop()
            if isinstance(x, dict):
                if 'image_key' in x:
                    for a in x.get('aliases', []) or []:
                        for k in (a.get('source'), a.get('source_sha256'), a.get('rvv_sha256')):
                            if k:
                                idx.setdefault(k, set()).add(x['image_key'])
                    for k in (x.get('source'), x.get('rvv_sha256')):
                        if k:
                            idx.setdefault(k, set()).add(x['image_key'])
                stack.extend(x.values())
            elif isinstance(x, list):
                stack.extend(x)
    return idx


FC_BIN = None


def fc_images(sel, tag, coroni):
    """fc kernels: fc/tilemind_flow/minivggnet/fpga_single_sweep/binaries.csv lists the ELF of every measured task"""
    global FC_BIN
    import csv
    if FC_BIN is None:
        FC_BIN = list(csv.DictReader((W / 'fc/tilemind_flow/minivggnet/fpga_single_sweep/binaries.csv').open()))
    kname = re.search(r'^void\s+(\w+)\s*\(void\)', (W / sel['source']).read_text(), re.M)
    out = []
    for r in FC_BIN:
        if kname and r['entry'] == kname.group(1) and r['bitstream'] == tag:
            tail = '/'.join(r['elf'].split('/')[-4:])
            out += [l for l in coroni if l.endswith(tail)]
    return out


def is_fpga_elf(path):
    """built for the FPGA target (rv64imafc_zve64f, no D extension), not the Spike build of the same image"""
    try:
        h = run([str(BIN / 'llvm-readelf'), '-A', str(path)])
    except Exception:
        return False
    m = re.search(r'TagName: arch\s*\n\s*Value: (\S+)', h) or re.search(r'Value: (rv64\S+)', h)
    return bool(m) and 'zve64f' in m.group(1) and '_d2p0' not in m.group(1) and 'rv64gc' not in m.group(1)


def measured_elfs(slot_manifest, sel, idx, coroni, fetch):
    fam = slot_manifest['family']
    name = sel['kernel']
    lay = sel['layout'].lower()
    layer, op = sel['slot'].split('.')[0], sel['slot'].split('.')[-1]
    if fam in ('exh_dIn', 'exh_dW'):
        suite = 'dinput_n32_exhaustive' if fam == 'exh_dIn' else 'dweights_n32_exhaustive'
        p = W / 'artifacts/conv/fpga' / suite / 'build' / f'{lay}_{layer}_n32' / name / 'study.elf'
        return [p] if p.exists() else []
    keys = set()
    for k in (sel['source'], sel.get('sha256')):
        keys |= idx.get(k, set())
    res = []
    tag = sel.get('_tag')
    lines = []
    if slot_manifest['family'].startswith('fc_'):
        lines = fc_images(sel, tag, coroni)
    for line in lines:
        local = HERE / 'build/measured' / ('fc_' + '_'.join(line.split('/')[-3:]))
        if not local.exists() and fetch:
            subprocess.run(['scp', '-q', '-o', 'BatchMode=yes', f'coroni:{line}', str(local)], check=False)
        res.append(local if local.exists() else Path('coroni:' + line))
    for key in sorted(keys):
        for line in coroni:
            if key in line and Path(line).name in ('actual_fpga_object.elf', 'study.elf', 'validation.elf'):     # not spike.elf
                local = HERE / 'build/measured' / (key[:16] + '_' + Path(line).name)
                if local.exists():
                    res.append(local)
                elif fetch:
                    subprocess.run(['scp', '-q', '-o', 'BatchMode=yes', f'coroni:{line}', str(local)], check=False)
                    if local.exists():
                        res.append(local)
                else:
                    res.append(Path('coroni:' + line))
    return res


def size_candidates(elf, size, exclude=()):
    """function symbols of a measured ELF whose size is closest to the kernel's (the measured harness may have
    given the kernel another name, e.g. a wrapper called `kernel`)"""
    cs = [(abs(sz - size) / max(size, 1), name) for _, sz, name in symbols(elf) if sz and name not in exclude and 0.7 * size <= sz <= 1.4 * size]
    return [n for _, n in sorted(cs)[:6]]


def kernel_symbols(manifest, slot_dir):
    """function(s) to compare: the entry function(s) of the kernel file(s) of the slot"""
    names = []
    for kf in manifest.get('kernel_files', []):
        t = (slot_dir / kf).read_text(errors='replace')
        for m in re.finditer(r'^(?:__attribute__\(\([^)]*\)\)\s*)?(?:void|float)\s+(\w+)\s*\(', t, re.M):
            names.append(m.group(1))
            break
    return names


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('net')
    ap.add_argument('--elf')
    ap.add_argument('--fetch', action='store_true')
    a = ap.parse_args()
    elf = Path(a.elf or HERE / f'build/bin/e2e_{a.net}_fpga.elf')
    sel = json.loads((HERE / 'selection.json').read_text())[a.net]
    slots = json.loads((HERE / 'nets' / a.net / 'slots.json').read_text())
    coroni = [l.strip() for l in (HERE / 'build/measured/coroni_elfs.txt').read_text().splitlines()] if (HERE / 'build/measured/coroni_elfs.txt').exists() else []
    idx = image_keys()
    rows = []
    for slot, e in sel.items():
        sid = slot.replace(',', '').replace('.', '_')
        m = slots.get(sid)
        if not m:
            rows.append(dict(slot=slot, status='no slot (stand-in in the step file)'))
            continue
        e = dict(e, slot=slot, _tag=a.net.split('_', 1)[1])
        refs = measured_elfs(m, e, idx, coroni, a.fetch)
        fns = kernel_symbols(m, HERE / 'nets' / a.net / 'slots' / sid)
        if m.get('kernel_in_glue'):
            fns = ['@' + sid + '_run']                                   # exported wrapper (kernel inlined), not renamed
        elif m['family'] == 'dense_sources':
            fns = ['untiled_operation', 'kernel']                      # harness TU: the kernel is included in it
        row = dict(slot=slot, layout=e['layout'], kernel=e['kernel'], functions=fns, measured_elf=[str(r) for r in refs])
        best = None
        for fn in fns:
            mine = fn[1:] if fn.startswith('@') else f'{sid}__{fn}'
            ns, net = normalize(elf, mine)
            if net is None:
                continue
            nsz = next((sz for _, sz, nm in symbols(elf) if nm == mine), 0)
            for r in refs:
                if str(r).startswith('coroni:') or not is_fpga_elf(r):
                    continue
                for rfn in (['kernel'] if fn.startswith('@') else [fn]) + size_candidates(r, nsz):
                    rs, ref = normalize(r, rfn)
                    if ref is None:
                        continue
                    diff = sum(1 for i in range(max(len(ref), len(net))) if i >= len(ref) or i >= len(net) or ref[i] != net[i])
                    cand = dict(function=fn, measured_function=rfn, measured=str(r), instr_measured=len(ref), instr_network=len(net), differing=diff,
                                fn_mod64_network=ns % 64, fn_mod64_measured=rs % 64,
                                first_differences=[(i, ref[i] if i < len(ref) else None, net[i] if i < len(net) else None) for i in range(max(len(ref), len(net))) if i >= len(ref) or i >= len(net) or ref[i] != net[i]][:4])
                    if best is None or diff < best['differing']:
                        best = cand
        if best:
            row.update(best, status='IDENTICAL' if best['differing'] == 0 else f"DIFFERENT ({best['differing']} instructions)")
        else:
            row['status'] = 'no measured ELF found' if not refs else ('measured ELF not fetched (use --fetch)' if any(str(r).startswith('coroni:') for r in refs) else 'measured ELF has no comparable function')
        rows.append(row)
        print(f"{slot:14} {e['layout']:6} {e['kernel'][:34]:34} {row['status']}")
    (HERE / 'build/measured' / f'code_compare_{a.net}.json').write_text(json.dumps(rows, indent=1))
    ident = sum(r['status'] == 'IDENTICAL' for r in rows)
    print(f'{ident}/{len(rows)} slots identical after normalization; '
          f"{sum('no measured' in r['status'] or 'not fetched' in r['status'] for r in rows)} without a comparable measured ELF")


if __name__ == '__main__':
    main()

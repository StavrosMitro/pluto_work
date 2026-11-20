#!/usr/bin/env python3
"""Compile the slot objects of nets/<net>/ with the flags of the build flavor, then rename every global symbol of a slot
(except its entry points) with objcopy --redefine-syms, so that slots cannot collide and the machine code is untouched.
  build_slots.py <net> <spike|fpga> <objdir>     (flags come from the environment: FLAGS, CC, OBJCOPY, NM)"""
import json, os, re, subprocess, sys
from pathlib import Path

net, flavor, objdir = sys.argv[1], sys.argv[2], Path(sys.argv[3])
W = Path(__file__).resolve().parent
while not (W / '.workspace-root').exists():
    W = W.parent
HERE = W / 'networks/minivggnet_e2e'
root = HERE / 'nets' / net
CC, FLAGS = os.environ['CC'], os.environ['FLAGS'].split()   # FLAGS: kernel flags of the flavor (fpga: the flags of the measured builds)
ARA = Path(os.environ.get('ARA', Path.home() / 'ara'))
OBJCOPY, NM = ARA / 'install/riscv-llvm/bin/llvm-objcopy', ARA / 'install/riscv-llvm/bin/llvm-nm'
ENTRY = {'prep', 'in', 'run', 'inbuf', 'out', 'dz', 'in2', 'gbuf'}
out = objdir / 'slots'
out.mkdir(parents=True, exist_ok=True)
slots = json.loads((root / 'slots.json').read_text())


def compile_(src, o, extra, inc):
    cmd = [CC] + FLAGS + extra + [f'-I{x}' for x in inc] + ['-c', str(src), '-o', str(o)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        sys.exit(f'compile failed: {src}\n{r.stderr[-2000:]}')


def globals_defined(o):
    res = subprocess.run([str(NM), '-g', '--defined-only', str(o)], capture_output=True, text=True).stdout
    return [l.split()[-1] for l in res.splitlines() if l.strip()]


for i, m in slots.items():
    d = root / 'slots' / i
    objs = []
    inc = [d, HERE / 'common', ARA / 'apps/common']
    extra = m.get('fpga_flags', m.get('flags', [])) if flavor == 'fpga' else m.get('flags', [])
    go = out / f'{i}.glue.o'
    compile_(d / 'glue.c', go, extra, inc + [d / 'k'])
    objs.append(go)
    for kf in m.get('kernel_files', []):
        if m['family'] in ('dense_sources',) or m.get('kernel_in_glue'):
            continue          # kernel.c is included by the harness glue (as in the measured build)
        ko = out / f'{i}.{Path(kf).stem}.kernel.o'
        compile_(d / kf, ko, extra + m.get('file_flags', {}).get(kf, []), inc + [(d / kf).parent])
        objs.append(ko)
    names = set()
    for o in objs:
        names.update(globals_defined(o))
    keep = {f'{i}_{e}' for e in ENTRY}
    rename = {n: f'{i}__{n}' for n in names if n not in keep}
    mp = out / f'{i}.syms'
    mp.write_text(''.join(f'{a} {b}\n' for a, b in rename.items()))
    for o in objs:
        subprocess.run([str(OBJCOPY), f'--redefine-syms={mp}', str(o)], check=True)
    mp.unlink()
print(f'{len(slots)} slots built into {out}')

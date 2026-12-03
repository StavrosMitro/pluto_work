#!/usr/bin/env python3
"""Find vector reductions whose vd/vs1 is not aligned to the current LMUL (Ara: illegal instruction)."""
import json, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
D = str(Path.home() / 'ara_alnet/install/riscv-llvm/bin/llvm-objdump')
LM = {'m1': 1, 'm2': 2, 'm4': 4, 'm8': 8, 'mf2': 1, 'mf4': 1, 'mf8': 1}
def scan(elf):
    out = subprocess.run([D, '-d', '--mattr=+v', '--no-show-raw-insn', elf], stdout=subprocess.PIPE, universal_newlines=True).stdout
    lm, bad = 1, []
    for line in out.splitlines():
        m = re.search(r'\tvset[i]?vli\s+\S+,\s*\S+,\s*e\d+,\s*(m\w+)', line)
        if m:
            lm = LM[m.group(1)]; continue
        m = re.search(r'\t(v[f]?(?:w)?red\w*)\.vs\s+v(\d+),\s*v(\d+),\s*v(\d+)', line)
        if m and lm > 1 and (int(m.group(2)) % lm or int(m.group(4)) % lm):
            bad.append('%s v%s,v%s,v%s @m%d' % (m.group(1), m.group(2), m.group(3), m.group(4), lm))
    return bad
imgs = json.load(open('out/images.json'))
with ThreadPoolExecutor(15) as ex:
    res = list(ex.map(lambda i: scan(str(Path(i['binary']).with_suffix('.elf'))), imgs))
tasks = json.load(open('out/tasks.json'))
badset = {(i['cell'], i['variant']) for i, b in zip(imgs, res) if b}
print('binaries with misaligned reduction:', len(badset), 'of', len(imgs))
print('board tasks affected:', sum((t['cell'], t['variant']) in badset for t in tasks), 'of', len(tasks))
from collections import Counter
print(Counter(c for c, v in badset))
for i, b in list(zip(imgs, res)):
    if b: print(' ', i['cell'], i['variant'], i['lmul'], b[0]); break
json.dump(sorted(badset), open('out/misaligned_reductions.json', 'w'), indent=1)

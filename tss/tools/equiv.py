#!/usr/bin/env python3
"""v3 output == stock Pluto + tile.sizes(v3 sizes)?  (single-band cases)"""
import json, re, resource, shutil, subprocess, sys, filecmp
from pathlib import Path
S = Path(__file__).resolve().parent
STOCK = str(Path.home() / 'pluto/polycc')
def limit(): resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))
for case in sys.argv[2:]:
    v3 = Path(sys.argv[1]) / case / 'v3'
    log = (v3 / 'pluto.log').read_text()
    kinds = re.findall(r'^\[tss-v3\]   d\d+: (loop|scalar) ', log, re.M)
    sel = re.findall(r'^\[tss-v3\] status=\w+ sizes=([\d,]+)', log, re.M)
    if len(sel) != 1:
        print(case, 'skip (bands:', len(sel), ')'); continue
    sizes = [int(x) for x, k in zip(sel[0].split(','), kinds) if k == 'loop']
    d = Path(sys.argv[1]) / case / 'stock_tilesizes'
    shutil.rmtree(d, ignore_errors=True); d.mkdir(parents=True)
    shutil.copy(v3 / 'input.c', d)
    (d / 'tile.sizes').write_text('\n'.join(map(str, sizes)) + '\n')
    cmd = (v3 / 'command.txt').read_text().split()
    cmd[0] = STOCK
    cmd = [c for c in cmd if c not in ('--determine-tile-size',)]
    r = subprocess.run(cmd, cwd=d, capture_output=True, text=True, timeout=600, preexec_fn=limit)
    same = r.returncode == 0 and filecmp.cmp(d / 'out.c', v3 / 'out.c', shallow=False)
    print(f'{case:16s} tile.sizes={sizes} stock rc={r.returncode} identical_out.c={same}')

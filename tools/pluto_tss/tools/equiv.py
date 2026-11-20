#!/usr/bin/env python3
"""v3 output == stock Pluto + tile.sizes(v3 sizes)?  (single-band cases)"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/pluto_tss/tools'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import json, re, resource, shutil, sys, filecmp; from workspace_paths import subprocess
from pathlib import Path
S = _ws.resource(_workspace_root / 'tools/pluto_tss/tools')
STOCK = str(_ws.resource(Path.home() / 'pluto/polycc'))
def limit(): resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))
for case in sys.argv[2:]:
    v3 = _ws.resource(_ws.resource(Path(sys.argv[1])) / case / 'v3')
    log = (_ws.resource(v3 / 'pluto.log')).read_text()
    kinds = re.findall(r'^\[tss-v3\]   d\d+: (loop|scalar) ', log, re.M)
    sel = re.findall(r'^\[tss-v3\] status=\w+ sizes=([\d,]+)', log, re.M)
    if len(sel) != 1:
        print(case, 'skip (bands:', len(sel), ')'); continue
    sizes = [int(x) for x, k in zip(sel[0].split(','), kinds) if k == 'loop']
    d = _ws.resource(_ws.resource(Path(sys.argv[1])) / case / 'stock_tilesizes')
    shutil.rmtree(d, ignore_errors=True); d.mkdir(parents=True)
    shutil.copy(_ws.resource(v3 / 'input.c'), d)
    (_ws.resource(d / 'tile.sizes')).write_text('\n'.join(map(str, sizes)) + '\n')
    cmd = (_ws.resource(v3 / 'command.txt')).read_text().split()
    cmd[0] = STOCK
    cmd = [c for c in cmd if c not in ('--determine-tile-size',)]
    r = subprocess.run(cmd, cwd=d, capture_output=True, text=True, timeout=600, preexec_fn=limit)
    same = r.returncode == 0 and filecmp.cmp(_ws.resource(d / 'out.c'), _ws.resource(v3 / 'out.c'), shallow=False)
    print(f'{case:16s} tile.sizes={sizes} stock rc={r.returncode} identical_out.c={same}')

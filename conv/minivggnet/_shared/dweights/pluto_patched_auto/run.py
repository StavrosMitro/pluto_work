#!/usr/bin/env python3
"""Private patched Pluto (v2 capacity repair) automatic tiling on NCHW dW, N=32.

Sequential, no unroll-jam, 2 GiB address-space cap on Pluto, gcc and check.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/minivggnet/_shared/dweights/pluto_patched_auto'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import json, re, resource, shutil; from workspace_paths import subprocess
from pathlib import Path

PLUTO = str(_ws.resource(_workspace_root / 'toolchains/dinput/polycc'))
SRC = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/batch_only/reduction')
CHECK = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/batch_only/generation_sources/dweights')
OUT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/pluto_patched_auto/runs')
LAYERS = {'conv1_2': dict(C=32, K=32, P=32, Q=32), 'conv2_2': dict(C=64, K=64, P=16, Q=16)}
COMMON = ['--pet', '--tile', '--determine-tile-size', '--cache-size=2097152', '--data-element-size=4',
          '--noparallel', '--nounrolljam', '--ufactor=1', '--debug']
VARIANTS = {
    'skew': [],
    'skew_nointra': ['--nointratileopt'],
    'identity': ['--identity', '--nodiamond-tile'],
    'identity_nointra': ['--identity', '--nodiamond-tile', '--nointratileopt'],
}

def limit():
    resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))

def run(layer, name):
    d = _ws.resource(OUT / f'{layer}_{name}')
    d.mkdir(parents=True, exist_ok=True)
    shutil.copy(_ws.resource(SRC / f'nchw_{layer}_n32/input.c'), d)
    r = subprocess.run([PLUTO, 'input.c', *COMMON, *VARIANTS[name], '-o', 'out.c'], cwd=d,
                       capture_output=True, text=True, timeout=600, preexec_fn=limit)
    log = r.stdout + r.stderr
    (_ws.resource(d / 'pluto.log')).write_text(log)
    row = dict(layer=layer, variant=name, flags=' '.join(COMMON + VARIANTS[name]), rc=r.returncode)
    sched = re.findall(r'^T\(S1\): (.*)$', log, re.M)
    row['schedule'] = sched[-1] if sched else None
    band = re.search(r'Outermost tilable bands\n(.*)\n', log)
    row['band'] = band[1] if band else None
    row['footprint'] = re.findall(r'^\[cache-footprint\] (.*)$', log, re.M)
    if r.returncode == 0 and (_ws.resource(d / 'out.c')).stat().st_size < 2 << 20:
        defs = [f'-D{k}={v}' for k, v in LAYERS[layer].items()] + ['-DN=32', '-DLAYOUT=0']
        c = subprocess.run(['gcc', '-O2', '-std=c99', '-fno-fast-math', '-ffp-contract=off',
                            '-Wno-unknown-pragmas', *defs, f'-I{CHECK}', 'out.c', str(_ws.resource(CHECK / 'check.c')),
                            '-o', 'check', '-lm'], cwd=d, capture_output=True, text=True,
                           timeout=300, preexec_fn=limit)
        x = subprocess.run(['./check'], cwd=d, capture_output=True, text=True, timeout=600,
                           preexec_fn=limit) if c.returncode == 0 else None
        row['check'] = 'COMPILE_FAIL' if x is None else 'PASS' if 'RESULT PASS' in x.stdout else 'FAIL'
        text = (_ws.resource(d / 'out.c')).read_text()
        row['loops'] = re.findall(r'^\s*for \((t\d+)=(.*?);\1<=(.*?);\1(?:\+\+|\+=\d+)\)', text, re.M)
        row['stmt'] = next((l.strip() for l in text.splitlines() if re.match(r'\s*O\[t', l)), None)
    return row

if __name__ == '__main__':
    rows = []
    for layer in LAYERS:
        for name in VARIANTS:
            row = run(layer, name)
            rows.append(row)
            accepted = next((f for f in row['footprint'] if f.startswith('accepted')), '')
            print(f"{layer} {name:17} rc={row['rc']} {row.get('check', '-'):5} {row['schedule']}\n"
                  f"    band={row['band']}  {accepted}", flush=True)
    (_ws.resource(OUT / 'results.json')).write_text(json.dumps(rows, indent=1))

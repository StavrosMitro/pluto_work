#!/usr/bin/env python3
"""Upstream Pluto flag matrix on NCHW dW (N=32): crash or not, schedule, native check.

4 Pluto runs in parallel.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dweights/pluto_upstream_matrix'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import concurrent.futures, json, re, resource, shutil, threading; from workspace_paths import subprocess
from pathlib import Path

PLUTO = '/home/stavros/pluto/polycc'
SRC = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/batch_only/reduction')
CHECK = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/batch_only/generation_sources/dweights')
OUT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/pluto_upstream_matrix/runs')
LAYERS = {'conv1_2': dict(C=32, K=32, P=32, Q=32), 'conv2_2': dict(C=64, K=64, P=16, Q=16)}
MODEL = ['--determine-tile-size', '--cache-size=2097152', '--data-element-size=4']
VARIANTS = {
    'default': [],
    'notile': ['--notile'],
    'notile_noparallel': ['--notile', '--noparallel'],
    'tile_noparallel': ['--tile', '--noparallel'],
    'tile_noparallel_nointra': ['--tile', '--noparallel', '--nointratileopt'],
    'tile': ['--tile'],
    'tile_nointra': ['--tile', '--nointratileopt'],
    'tile_nodiamond': ['--tile', '--nodiamond-tile'],
    'tile_rar': ['--tile', '--rar'],
    'tile_l2': ['--tile', '--second-level-tile'],
    'tile_clan': ['--tile'],
    'model_default': ['--tile', '--determine-tile-size'],
    'model': ['--tile', *MODEL],
    'model_nointra': ['--tile', *MODEL, '--nointratileopt'],
    'model_nodiamond': ['--tile', *MODEL, '--nodiamond-tile'],
    'model_rar': ['--tile', *MODEL, '--rar'],
    'model_noparallel': ['--tile', *MODEL, '--noparallel'],
    'model_noparallel_nointra': ['--tile', *MODEL, '--noparallel', '--nointratileopt'],
    'model_nodiamond_noparallel': ['--tile', *MODEL, '--nodiamond-tile', '--noparallel'],
    'model_clan': ['--tile', *MODEL],
    'model_notile': MODEL,
}

COMPILE = threading.Lock()

def limit():
    resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))

def job(args):
    layer, name = args
    d = _ws.resource(OUT / f'{layer}_{name}')
    shutil.rmtree(d, ignore_errors=True); d.mkdir(parents=True)
    shutil.copy(_ws.resource(SRC / f'nchw_{layer}_n32/input.c'), d)
    pet = [] if name.endswith('_clan') else ['--pet']
    ujam = ['--nounrolljam']
    cmd = [PLUTO, 'input.c', *pet, *VARIANTS[name], *ujam, '--debug', '-o', 'out.c']
    try:
        r = subprocess.run(cmd, cwd=d, capture_output=True, text=True, timeout=600, preexec_fn=limit)
        log, rc = r.stdout + r.stderr, r.returncode
    except subprocess.TimeoutExpired as e:
        log, rc = (e.stdout or b'').decode(errors='replace') if isinstance(e.stdout, bytes) else (e.stdout or ''), 'timeout'
    (_ws.resource(d / 'pluto.log')).write_text(log)
    row = dict(layer=layer, variant=name, flags=' '.join(pet + VARIANTS[name] + ujam), rc=rc)
    sched = re.findall(r'^T\(S1\): (.*)$', log, re.M)
    row['schedule'] = sched[-1] if sched else None
    row['tail'] = [l for l in log.splitlines() if l.strip()][-3:]
    row['crash'] = next((l for l in log.splitlines()
                         if re.search(r'free\(\)|corruption|Assertion|Segmentation|Aborted|terminate|bad_alloc|Out of memory', l)), None)
    if rc == 0 and not (_ws.resource(d / 'out.c')).exists():
        rc = row['rc'] = 'no out.c'
    if rc == 0:
        row['out_bytes'] = (_ws.resource(d / 'out.c')).stat().st_size
    if rc == 0 and row['out_bytes'] > 2 << 20:
        row['check'] = f"SKIP {row['out_bytes'] >> 20} MB"
    elif rc == 0:
      with COMPILE:
        defs = [f'-D{k}={v}' for k, v in LAYERS[layer].items()] + ['-DN=32', '-DLAYOUT=0']
        c = subprocess.run(['gcc', '-O2', '-std=c99', '-fopenmp', '-fno-fast-math', '-ffp-contract=off',
                            '-Wno-unknown-pragmas', *defs, f'-I{CHECK}', 'out.c', str(_ws.resource(CHECK / 'check.c')),
                            '-o', 'check', '-lm'], cwd=d, capture_output=True, text=True, timeout=300, preexec_fn=limit)
        if c.returncode:
            row['check'] = 'COMPILE_FAIL ' + c.stderr[-300:]
        else:
            x = subprocess.run(['./check'], cwd=d, capture_output=True, text=True, timeout=600,
                               env={'OMP_NUM_THREADS': '1'}, preexec_fn=limit)
            row['check'] = 'PASS' if 'RESULT PASS' in x.stdout else 'FAIL ' + x.stdout[-200:]
    if rc == 0:
        text = (_ws.resource(d / 'out.c')).read_text()
        row['loops'] = re.findall(r'^\s*for \((t\d+)=([^;]*);\1<=([^;]*);\1(\+\+|\+=\d+)\)', text, re.M)
        row['stmt'] = next((l.strip() for l in text.splitlines() if re.match(r'\s*O\[t', l)), None)
        row['unrolled'] = text.count('O[t') > 1
        row['omp'] = '#pragma omp' in text
    print(f"{layer:8} {name:26} rc={rc!s:7} {row.get('check','-')[:12]:12} {row['schedule'] or ''}  "
          f"{'' if rc == 0 else (row['crash'] or (row['tail'] or [''])[-1])[:70]}", flush=True)
    return row

if __name__ == '__main__':
    jobs = [(l, v) for l in LAYERS for v in VARIANTS]
    with concurrent.futures.ThreadPoolExecutor(2) as ex:
        rows = list(ex.map(job, jobs))
    (_ws.resource(OUT / 'results.json')).write_text(json.dumps(rows, indent=1))

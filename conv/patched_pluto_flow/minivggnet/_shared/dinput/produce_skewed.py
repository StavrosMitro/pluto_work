#!/usr/bin/env python3
"""Stock Pluto skewed (free-scheduler) cache tiling of the scalar dInput kernels.

Unmodified ~/pluto, automatic tile-size model for the 2 MiB LLC, no --identity,
no unroll-jam. One run at a time, 2 GiB address-space cap on Pluto, compiler and
check. Each output is verified with the independent dInput checker.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dinput'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import hashlib, json, math, re, resource, shutil, sys; from workspace_paths import subprocess
from pathlib import Path

HERE = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')
PLUTO = _ws.resource(Path.home() / 'pluto/polycc')
OUT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/skewed_scalar')
LAYERS = {'conv1_2': dict(C=32, K=32, P=32, Q=32), 'conv2_2': dict(C=64, K=64, P=16, Q=16)}
CACHE = 2097152
FLAGS = ['--pet', '--noparallel', '--intratileopt', '--nodiamond-tile', '--tile', '--determine-tile-size',
         f'--cache-size={CACHE}', '--data-element-size=4', '--ufactor=1', '--nounrolljam', '--debug']

def sha(p): return hashlib.sha256(_ws.resource(Path(p)).read_bytes()).hexdigest()
def limit(): resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))

def run(command, directory, log, timeout=600):
    with (directory / log).open('w') as output:
        result = subprocess.run(command, cwd=directory, stdout=output, stderr=subprocess.STDOUT,
                                timeout=timeout, preexec_fn=limit)
    return result.returncode, (directory / log).read_text()

def extents(layout, shape):
    e = dict(n=shape['N'], c=shape['C'], k=shape['K'], h=shape['P'], w=shape['Q'], r=3, s=3)
    if layout == 'flat': e['t'] = shape['P'] * (shape['Q'] + 2)
    return e

def span(expr, ext):
    """Range of an affine schedule coordinate such as 2k+r over the iteration box."""
    lo = hi = 0
    for coeff, var in re.findall(r'([+-]?\d*)([a-z])', expr):
        a = int(coeff + '1' if coeff in ('', '+', '-') else coeff)
        lo, hi = lo + min(0, a * (ext[var] - 1)), hi + max(0, a * (ext[var] - 1))
    return lo, hi

def tiles(schedule, ext):
    rows = []
    for coord in schedule.strip('()').split(', '):
        m = re.fullmatch(r'\(?([0-9a-z+\-]+)\)?/(\d+)', coord)
        if not m: continue
        lo, hi = span(m[1], ext)
        size = int(m[2])
        rows.append(dict(coordinate=m[1], size=size, extent=hi - lo + 1,
                         tile_indices=hi // size - lo // size + 1))
    return rows

def generate(layout, layer, n):
    name = f'{layout}_{layer}_n{n}'
    source = _ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/scalar') / name)
    shape = json.loads((_ws.resource(source / 'metadata.json')).read_text())['shape']
    out = _ws.resource(OUT / name)
    out.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(_ws.resource(source / 'input.c'), _ws.resource(out / 'input.c'))
    command = [str(PLUTO), 'input.c', *FLAGS, '-o', 'out.c']
    rc, log = run(command, out, 'pluto.log')
    assert rc == 0, (name, log[-1200:])
    schedules = re.findall(r'^T\(S1\): (.*)$', re.sub(r'\[CLooG\][^\n]*\n', '', log), re.M)
    band = re.search(r'Outermost tilable bands\n(.*)\n', log)
    sizes = [int(x) for x in re.findall(r'^TileSize for dimension \d+: (\d+)$', log, re.M)]
    text = (_ws.resource(out / 'out.c')).read_text()
    inner = [c for c in schedules[-1].strip('()').split(', ') if not re.fullmatch(r'-?\d+', c)][-1]
    checker = _ws.resource(HERE / ('scalar/flat/check_flat.c' if layout == 'flat' else 'validation/check.c'))
    defs = [f'-D{k}={v}' for k, v in dict(**shape, NHWC=int(layout == 'nhwc')).items()]
    compile_command = ['clang', '-O1', '-std=c99', '-fno-fast-math', '-ffp-contract=off',
                       '-fsanitize=undefined,bounds', '-Wno-unknown-pragmas', *defs,
                       '-I' + str(checker.parent), 'out.c', str(checker), '-lm', '-o', 'check']
    rc, build = run(compile_command, out, 'check.build.log', 300)
    assert rc == 0, (name, build[-1200:])
    rc, check = run([str(_ws.resource(out / 'check'))], out, 'check.log', 600)
    assert rc == 0 and 'runtime error:' not in check and 'RESULT PASS' in check, (name, check[-1200:])
    (_ws.resource(out / 'check')).unlink()
    for scratch in _ws.glob_paths(out, '.*'): scratch.unlink()
    row = dict(name=name, layout=layout, layer=layer, shape=shape, cache_bytes=CACHE, element_bytes=4,
               policy='skew', pluto=str(PLUTO), pluto_version=log.splitlines()[0] if log.startswith('PLUTO') else None,
               pluto_command=command, band=band[1] if band else None, model_tile_sizes=sizes,
               pre_tile_schedule=schedules[0], final_schedule=schedules[-1],
               tiles=tiles(schedules[-1], extents(layout, shape)),
               innermost_axis=inner, vector_pragmas=text.count('#pragma ivdep'),
               check=dict(result='PASS', compile_command=compile_command,
                          log=check.strip().splitlines()[-1]),
               provenance=dict(input_sha256=sha(_ws.resource(out / 'input.c')), generator_sha256=sha(__file__),
                               pluto_binary_sha256=sha(_ws.resource(Path.home() / 'pluto/tool/pluto'))),
               fpga_run=False)
    row['artifacts'] = {p.name: sha(p) for p in sorted(_ws.iterdir(out)) if p.is_file() and p.name != 'metadata.json'}
    (_ws.resource(out / 'metadata.json')).write_text(json.dumps(row, indent=2) + '\n')
    print(name, row['final_schedule'], 'PASS', flush=True)
    return row

def readme(rows):
    lines = ['# Skewed scalar (stock Pluto)', '',
             'Αυτόματο tiling του **αμετάβλητου** Pluto (`~/pluto`) για LLC 2 MiB, με ελεύθερο scheduling (skewing).',
             'Χωρίς `--identity`, χωρίς χειροκίνητα `tile.sizes`, χωρίς το ιδιωτικό patch, χωρίς unroll.',
             f'Παράγεται από το [produce_skewed.py](../produce_skewed.py). Είσοδοι: [scalar/](../scalar/README.md).', '',
             'Flags: ' + ' '.join(f'`{f}`' for f in FLAGS if f != '--debug') + '.', '',
             '| Kernel | Τελικό schedule | Tiles: μέγεθος → πλήθος | Εσωτερικό loop | Έλεγχος |',
             '|---|---|---|---|---|']
    for r in rows:
        t = ', '.join(f"{x['coordinate']}/{x['size']}→{x['tile_indices']}" for x in r['tiles'])
        lines.append(f"| {r['name']} | `{r['final_schedule']}` | {t} | {r['innermost_axis']} | {r['check']['result']} |")
    lines += ['', 'Το πλήθος είναι οι τιμές του δείκτη tile στο εύρος της συντεταγμένης. Για τις skewed',
              'συντεταγμένες (π.χ. 2k+r) δεν είναι όλοι οι συνδυασμοί με τους άλλους δείκτες μη κενοί.',
              'Ο έλεγχος είναι ο ανεξάρτητος checker του dInput (scatter reference). Δεν έγινε πρόσβαση στο FPGA.']
    (_ws.resource(OUT / 'README.md')).write_text('\n'.join(lines) + '\n')

def main():
    batches = [int(x) for x in sys.argv[1:]] or [32]
    rows = [generate(layout, layer, n) for n in batches for layout in ('nchw', 'nhwc', 'flat') for layer in LAYERS]
    (_ws.resource(OUT / 'summary.json')).write_text(json.dumps(dict(complete=True, results=rows), indent=2) + '\n')
    readme(rows)
    print('COMPLETE', len(rows), 'stock skewed dInput schedules, all PASS', flush=True)

if __name__ == '__main__':
    main()

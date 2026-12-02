#!/usr/bin/env python3
"""NHWC dW (RSCK weight gradient, forward weight layout) through stock Pluto.

Three schedules of the same scalar source (conv_nhwc.c):
  order  free scheduler, no tiling: only Pluto's loop ordering (intra-tile reordering still runs).
  batch  identity schedule, manual tile.sizes: only the batch is tiled, maximal TN for the 2 MiB LLC.
  auto   free scheduler (skewing allowed), automatic tile sizes for the 2 MiB LLC.
Only the unmodified ~/pluto, no unroll-jam, one run at a time under a 2 GiB address-space cap.
A Pluto crash is recorded as the result; there is no fallback.
Every output is verified with the independent dW checker (check.c).
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dweights'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import hashlib, json, re, resource, shutil, sys; from workspace_paths import os, subprocess
from pathlib import Path

HERE = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
sys.path[:0] = [str(ROOT), str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary')), str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput'))]
from batch_tiling import CACHE, choose_batch, footprint
from produce_skewed import extents, tiles

PLUTO = _ws.resource(Path.home() / 'pluto')
LAYERS = {'conv1_2': dict(C=32, K=32, P=32, Q=32), 'conv2_2': dict(C=64, K=64, P=16, Q=16)}
MODEL = ['--determine-tile-size', f'--cache-size={CACHE}', '--data-element-size=4']
POLICIES = {
    'order': (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/order_scalar'), ['--notile', '--intratileopt']),
    'batch': (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/batch_only/output_stationary'), ['--identity', '--tile', '--intratileopt', '--nodiamond-tile']),
    'auto': (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/auto_tiled'), ['--tile', *MODEL, '--intratileopt', '--nodiamond-tile']),
}
COMMON = ['--pet', '--noparallel', '--ufactor=1', '--nounrolljam', '--debug']

def sha(p): return hashlib.sha256(_ws.resource(Path(p)).read_bytes()).hexdigest()
def limit(): resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))

def run(command, directory, log, timeout=600):
    with (directory / log).open('w') as output:
        result = subprocess.run(command, cwd=directory, stdout=output, stderr=subprocess.STDOUT,
                                timeout=timeout, preexec_fn=limit)
    return result.returncode, (directory / log).read_text()

def coordinates(schedule): return schedule.strip('()').split(', ')

def generate(policy, layer, n):
    shape = dict(N=n, **LAYERS[layer])
    name = f'nhwc_{layer}_n{n}'
    root, flags = POLICIES[policy]
    out = root / name
    shutil.rmtree(out, ignore_errors=True)
    out.mkdir(parents=True)
    defs = [f'-D{k}={v}' for k, v in dict(**shape, LAYOUT=1).items()]
    preprocess = ['gcc', '-E', '-P', *defs, str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/conv_nhwc.c')), '-o', 'input.c']
    rc, log = run(preprocess, out, 'preprocess.log', 30)
    assert rc == 0, (name, log)
    row = dict(name=name, policy=policy, layout='nhwc', weight_gradient_layout='RSCK', layer=layer,
               shape=shape, cache_bytes=CACHE, element_bytes=4, preprocess_command=preprocess)
    if policy == 'batch':
        tn = choose_batch('dw', 'nhwc', shape)
        sizes = [shape['K'], 3, 3, shape['C'], tn]
        (_ws.resource(out / 'tile.sizes')).write_text('\n'.join(map(str, sizes)) + '\n')
        row.update(batch_tile=tn, tile_sizes=dict(zip('krscn', sizes)), footprint=footprint('dw', 'nhwc', shape, tn),
                   next_batch_footprint=footprint('dw', 'nhwc', shape, tn + 1) if tn < n else None)
    command = [str(_ws.resource(PLUTO / 'polycc')), 'input.c', *COMMON[:2], *flags, *COMMON[2:], '-o', 'out.c']
    rc, log = run(command, out, 'pluto.log')
    row.update(pluto_command=command, returncode=rc,
               provenance=dict(source_sha256=sha(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/conv_nhwc.c')), header_sha256=sha(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/dweights.h')),
                               input_sha256=sha(_ws.resource(out / 'input.c')), generator_sha256=sha(__file__),
                               pluto_binary_sha256=sha(_ws.resource(PLUTO / 'tool/pluto'))),
               fpga_run=False)
    if rc != 0 or not (_ws.resource(out / 'out.c')).exists():
        crash = re.search(r'free\(\): [^\n]*|double free or corruption \(\w+\)|Segmentation fault', log)
        (_ws.resource(out / 'out.c')).unlink(missing_ok=True)
        for scratch in [*_ws.glob_paths(out, '.*'), *_ws.glob_paths(out, 'core*')]: scratch.unlink()
        row.update(result='crash', crash=crash[0] if crash else f'returncode {rc}', tiles=[],
                   check=dict(result='not_run'))
        row['artifacts'] = {p.name: sha(p) for p in sorted(_ws.iterdir(out)) if p.is_file()}
        (_ws.resource(out / 'metadata.json')).write_text(json.dumps(row, indent=2) + '\n')
        print(policy, name, 'CRASH', row['crash'], flush=True)
        return row
    schedules = re.findall(r'^T\(S1\): (.*)$', re.sub(r'\[CLooG\][^\n]*\n', '', log), re.M)
    band = re.search(r'Outermost tilable bands\n(.*)\n', log)
    final = schedules[-1]
    inner = [c for c in coordinates(final) if not re.fullmatch(r'-?\d+', c)][-1]
    skewed = any(not re.fullmatch(r'-?\d+|[a-z]|zT\d+|[a-z]/\d+', c) for c in coordinates(final))
    if policy == 'batch':
        assert [c for c in coordinates(final) if '/' in c] == [f'{a}/{s}' for a, s in row['tile_sizes'].items()], final
    compile_command = ['clang', '-O1', '-std=c99', '-fno-fast-math', '-ffp-contract=off',
                       '-fsanitize=undefined,bounds', '-Wno-unknown-pragmas', *defs, '-I' + str(HERE),
                       'out.c', str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/check.c')), '-lm', '-o', 'check']
    rc, build = run(compile_command, out, 'check.build.log', 300)
    assert rc == 0, (name, build[-1200:])
    rc, check = run([str(_ws.resource(out / 'check'))], out, 'check.log', 600)
    assert rc == 0 and 'runtime error:' not in check and 'RESULT PASS' in check, (name, check[-1200:])
    (_ws.resource(out / 'check')).unlink()
    for scratch in _ws.glob_paths(out, '.*'): scratch.unlink()
    row.update(result='pass', band=band[1] if band else None,
               model_tile_sizes=[int(x) for x in re.findall(r'^TileSize for dimension \d+: (\d+)$', log, re.M)],
               pre_tile_schedule=schedules[0], final_schedule=final, skewed=skewed,
               tiles=tiles(final, extents('nhwc', shape)), innermost_axis=inner,
               check=dict(result='PASS', compile_command=compile_command, log=check.strip().splitlines()[-1]),
               output=str(_ws.relative(_ws.resource(out / 'out.c'), ROOT)))
    row['artifacts'] = {p.name: sha(p) for p in sorted(_ws.iterdir(out)) if p.is_file() and p.name != 'metadata.json'}
    (_ws.resource(out / 'metadata.json')).write_text(json.dumps(row, indent=2) + '\n')
    print(policy, name, final, 'inner', inner, 'PASS', flush=True)
    return row

TITLES = {'order': 'Μόνο loop ordering', 'batch': 'Batch-only tiling (manual tile.sizes)',
          'auto': 'Αυτόματο tiling του Pluto (free scheduler)'}

def readme(rows):
    lines = ['# NHWC dW μέσω Pluto (RSCK)', '',
             'Πηγή: [conv_nhwc.c](conv_nhwc.c), `O[r][s][c][k] += I[n][h+r][w+s][c]*G[n][h][w][k]`:',
             'το dW γράφεται στη διάταξη βαρών του forward NHWC (`W[r][s][c][k]`).',
             f'Παράγεται από το [produce_nhwc.py](produce_nhwc.py). LLC {CACHE} bytes, float32, χωρίς unroll-jam.',
             'Μόνο το αυθεντικό Pluto (`~/pluto`), χωρίς patch. Ένα crash καταγράφεται ως αποτέλεσμα.', '',
             'Κοινά flags: ' + ' '.join(f'`{f}`' for f in COMMON if f != '--debug') + '.', '']
    for policy, (root, flags) in POLICIES.items():
        lines += [f'## {TITLES[policy]}', '', 'Flags: ' + ' '.join(f'`{f}`' for f in flags) + '. '
                  f'Φάκελος: [{_ws.relative(root, HERE)}/]({_ws.relative(root, HERE)}/).', '',
                  '| Kernel | Τελικό schedule | Tiles: μέγεθος → πλήθος | Εσωτερικό | Skew | Έλεγχος |',
                  '|---|---|---|---|---|---|']
        for r in (r for r in rows if r['policy'] == policy):
            log = f"[pluto.log]({_ws.relative(root, HERE)}/{r['name']}/pluto.log)"
            if r['result'] == 'crash':
                lines.append(f"| {r['name']} | **crash**: `{r['crash']}` ({log}) | — | — | — | δεν έτρεξε |")
                continue
            t = ', '.join(f"{x['coordinate']}/{x['size']}→{x['tile_indices']}" for x in r['tiles']) or '—'
            lines.append(f"| {r['name']} | `{r['final_schedule']}` | {t} | {r['innermost_axis']} | "
                         f"{'ναι' if r['skewed'] else 'όχι'} | {r['check']['result']} |")
        if policy == 'batch':
            lines += ['', 'TN: το μέγιστο batch tile ώστε I + G + dW ≤ LLC (λογικό footprint, [batch_tiling.py](../batch_tiling.py)).',
                      'Οι άλλοι άξονες μένουν ολόκληροι.']
        lines.append('')
    lines += ['Ο έλεγχος είναι ο ανεξάρτητος checker του dW ([check.c](check.c)), μέσω του `WEIGHT_GRAD` του '
              '[dweights.h](dweights.h). Δεν έγινε πρόσβαση στο FPGA.']
    (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/NHWC_PLUTO.md')).write_text('\n'.join(lines) + '\n')

def main():
    os.environ['UBSAN_OPTIONS'] = 'halt_on_error=1:print_stacktrace=1'
    batches = [int(x) for x in sys.argv[1:]] or [32]
    rows = [generate(policy, layer, n) for policy in POLICIES for n in batches for layer in LAYERS]
    (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/nhwc_pluto_summary.json')).write_text(json.dumps(dict(complete=True, results=rows), indent=2) + '\n')
    readme(rows)
    print('COMPLETE', len(rows), 'NHWC RSCK schedules:', sum(r['result'] == 'pass' for r in rows), 'PASS,',
          sum(r['result'] == 'crash' for r in rows), 'Pluto crashes', flush=True)

if __name__ == '__main__':
    main()

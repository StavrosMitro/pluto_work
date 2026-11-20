#!/usr/bin/env python3
"""Transfer the 36 forward winners' unroll factors to dInput; never guess tiles."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/fpga'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
from collections import Counter, defaultdict
import concurrent.futures
import copy
import csv
import json
from pathlib import Path
import re
import signal
import sys
import tarfile

import dinput_sweep as sweep

ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OLD = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_single')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dinput_forward_unroll')
KERNELS = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/forward_unroll_transfer')
sys.path.insert(0, str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')))
import pool_emit
import spike_smoke as spike


def decode(row):
    layout = {'Flat': 'flat', 'NCHW': 'nchw', 'NCHWc': 'nhwc'}[row['layout']]
    name = row['kernel']
    factors = dict(n=1, c=1, h=1, w=1, k=1, r=3, s=3)
    if layout == 'nhwc':
        block, h, w = map(int, re.search(r'_B(\d+)_p(\d+)q(\d+)_', name).groups())
        assert block == sweep.base.LAYERS[row['layer']]['C']
        path = _ws.resource(_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/kernels') / (row['layer'] + '_B' + str(block))) / (name + '.c'))
        source = path.read_text()
        # Inspect real code, not only p/q in the name: channel stream is x2,
        # whereas filter rows and columns are runtime loops.
        assert re.search(r'for \(t6=0;t6<=2;t6\+\+\)', source)
        assert re.search(r'for \(t8=0;t8<=2;t8\+\+\)', source)
        assert re.search(r'for \(t10=0;t10<=\d+;t10\+=2\)', source)
        factors.update(h=h, w=w, k=2, r=1, s=1)
    elif name.startswith('g_'):
        factors['c'] = int(re.search(r'_k(\d+)', name)[1])
        factors['k'] = int(re.search(r'_c(\d+)', name)[1])
        if layout == 'nchw':
            factors['h'] = int(re.search(r'_p(\d+)', name)[1])
        directory = 'dse/kernels' if layout == 'flat' else 'nchw/kernels'
        path = _ws.resource(_ws.resource(ROOT / directory) / (name + '.c'))
    else:
        # The sole Pluto winner's scalar recipe says Ur=Us=1, but its RVV
        # body exposes all nine taps. The tile name is not the actual unroll.
        assert name == 'p_id_k1_c4_u4_m4_sl'
        path = _ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/FLAT/kernels_pluto') / (name + '.c'))
        source = path.read_text()
        assert 'main body has (Uk, Uc, Ur, Us) = (4, 4, 1, 1)' in source
        assert 't2+=4' in source and 't10+=4' in source
        factors.update(c=4, k=4)
    assert path.is_file(), path
    return layout, factors, path


def prepare():
    OUT.mkdir(exist_ok=True)
    forward_path = _ws.resource(_workspace_root / 'results/conv/fpga/results/plots/best_kernel_by_architecture.csv')
    forward = list(csv.DictReader(forward_path.open()))
    assert len(forward) == 36
    oldsel = json.loads((_ws.resource(OLD / 'selection.json')).read_text())
    oldspec = {(r['group'], r['name']): r for r in oldsel['rows']}
    measured = {(r['tag'], r['group'], r['name']): r for r in csv.DictReader((_ws.resource(OLD / 'measurements.csv')).open())}
    oldcov = json.loads((_ws.resource(OLD / 'coverage.json')).read_text())
    timeouts = {(r['tag'], r['group'], r['name']): r for r in oldcov['isolated_timeouts_or_traps'] + oldcov['retained_excluded_timeouts_or_traps']}
    rows, mappings, sources = {}, [], []
    for winner in forward:
        layout, factors, forward_source = decode(winner)
        layer, tag, m = winner['layer'], winner['bitstream'], int(winner['lmul'])
        group = f'{layout}_{layer}_n32'
        base = next(r for r in oldsel['rows'] if r['group'] == group)
        axes = ('n', 'c') if layout == 'flat' else ('n', 'c', 'h') if layout == 'nchw' else ('n', 'h', 'w')
        mode = 'db' if layout == 'nhwc' else 'sl'
        name = 'c_' + ''.join(a + str(factors[a]) for a in axes) + 'k' + str(factors['k']) + f'_m{m}_{mode}'
        taps = (factors['r'], factors['s'])
        if taps != (3, 3):
            name += f'_r{taps[0]}s{taps[1]}'
        # Reuse only an exact factor match, including tap form and reduction.
        match = next((r for r in oldsel['rows'] if r['group'] == group and r['lmul'] == m and r['mode'] == mode
                      and r['factors'] == factors), None)
        prior = measured.get((tag, group, match['name'])) if match else None
        timeout = timeouts.get((tag, group, match['name'])) if match else None
        mapping = dict(tag=tag, layout=layout, layer=layer, group=group, lmul=m,
                       forward_kernel=winner['kernel'], forward_cycles=int(winner['cycles_data0']),
                       forward_source=str(_ws.relative(forward_source, ROOT)), forward_source_sha256=sweep.sha(forward_source),
                       dinput_kernel=name, factors=factors, tap_unroll=list(taps),
                       status='REUSED_PASS' if prior else 'REUSED_TIMEOUT' if timeout else 'NEW',
                       cycles=int(prior['cycles']) if prior else None,
                       metadata=prior['metadata'] if prior else timeout['metadata'] if timeout else None)
        mappings.append(mapping)
        if prior or timeout:
            assert match['name'] == name
            meta = json.loads((_ws.resource(ROOT / mapping['metadata'])).read_text())
            assert sweep.sha(_ws.resource((_ws.resource(ROOT / mapping['metadata'])).with_name('result.txt'))) == meta['result_sha256']
            continue
        key = group, name
        if key not in rows:
            row = copy.deepcopy(base)
            count = __import__('math').prod(factors[a] for a in axes)
            row.update(name=name, function='dp_' + name, lmul=m, mode=mode, factors=factors,
                       lowering_factors=dict(factors, r=1, s=1), accumulator_vectors=count,
                       registers=(count + sweep.TEMPS[mode]) * m, eligible_tags=[],
                       control=False, control_reason=None, tap_unroll=list(taps))
            assert row['registers'] <= 32
            directory = _ws.resource(_ws.resource(KERNELS / group) / name)
            directory.mkdir(parents=True, exist_ok=True)
            meta = json.loads((_ws.resource(ROOT / row['baseline_metadata'])).read_text())
            rvv, scalar, info = pool_emit.generate(_ws.resource(ROOT / row['source']), meta, m, row['lowering_factors'], mode, tap_unroll=taps)
            rvv = pool_emit.linked_source(rvv, row['function'])
            assert info['registers_reserved'] <= row['registers']
            assert not info['metrics'].get('partial_regions', 0)
            if layout != 'flat': assert rvv.count('vsetvli') == 1
            if mode == 'sl': assert 'vfslide1down.vf' in rvv
            if mode == 'db': assert 'vfslide' not in rvv
            (_ws.resource(directory / 'rvv.c')).write_text(rvv)
            (_ws.resource(directory / 'scalar.c')).write_text(scalar)
            row.update(directory=str(directory), baseline_source=str(_ws.resource(ROOT / row['source'])),
                       production_source=str(_ws.relative(_ws.resource(directory / 'rvv.c'), ROOT)),
                       source_sha256=sweep.sha(_ws.resource(directory / 'rvv.c')), lowering=info)
            sweep.save(_ws.resource(directory / 'metadata.json'), dict(factors=factors, lowering=info,
                       policy='Exact forward-winner factor transfer; overrides maximal-only and Uk=1 restrictions for this study',
                       arithmetic='Current dInput scalar-source per-output reduction order retained; forward loop order is not transplanted'))
            rows[key] = row
        rows[key]['eligible_tags'].append(tag)
    values = list(rows.values())
    assert len(mappings) == 36
    assert Counter(r['status'] for r in mappings) == {'NEW': 31, 'REUSED_PASS': 4, 'REUSED_TIMEOUT': 1}
    assert sum(len(r['eligible_tags']) for r in values) == 31
    result = dict(created=sweep.now(), batch=32, datasets=1, protocol=sweep.PROTOCOL,
                  execution_limit_seconds=10, unique_sources=len(values), rows=values, mappings=mappings,
                  by_group=dict(Counter(r['group'] for r in values)),
                  by_tag={t: sum(t in r['eligible_tags'] for r in values) for t in sweep.TAGS},
                  forward_winners_sha256=sweep.sha(forward_path), generator_sha256=sweep.sha(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/rvv_schedule.py')),
                  scope='36 exact forward-factor transfers; four existing passes and one timeout retained; 31 new executions')
    sweep.save(_ws.resource(OUT / 'selection.json'), result)
    sweep.save(_ws.resource(OUT / 'execution_policy.json'), dict(excluded_lmuls=[], reason='Explicit selected forward-winner transfers only'))
    print('FORWARD_TRANSFER_PREPARED', len(values), 'sources, 31 new calls, 4 PASS + 1 timeout reused', flush=True)


def configure():
    sweep.OUT = OUT
    sweep.SD_SUBDIR = OUT.name


def validate():
    configure()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    chosen = []
    for layout in ('flat', 'nchw', 'nhwc'):
        row = copy.deepcopy(next(r for r in selection['rows'] if r['layout'] == layout and r['factors']['k'] > 1))
        row['object_path'] = str(sweep.compile_one(_ws.resource(ROOT / row['production_source']), _ws.resource(_ws.resource(Path(row['directory'])) / 'rvv.o')))
        chosen.append(row)
    spike.OUT = _ws.resource(OUT / 'validation/spike')
    spike.OUT.mkdir(parents=True, exist_ok=True)
    runtime = spike.runtime()
    results = []
    for row in chosen:
        spike.OUT = _ws.resource(_ws.resource(OUT / 'validation/spike') / row['name'])
        (spike.OUT / row['group']).mkdir(parents=True, exist_ok=True)
        result = spike.group_check((row['group'], [row]), runtime, vlens=(256,))
        results.append(result)
        assert result['complete'], result
    sweep.save(_ws.resource(OUT / 'validation.json'), dict(complete=True, sampled=True, kernels=3, vlen=256, results=results,
               generator_sha256=selection['generator_sha256']))
    print('FORWARD_TRANSFER_SPIKE_PASS', flush=True)


def build():
    configure()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    for layer in ('conv1_2', 'conv2_2'): sweep.reference(layer)
    with concurrent.futures.ThreadPoolExecutor(2) as workers:
        builds = list(workers.map(lambda row: sweep.build(row['group'], [row], allowed_reduction_unrolls=(1, 2, 4)), selection['rows']))
    images = sweep.package(builds)
    names = {i['sd_name'] for i in images}
    for p in _ws.glob_paths(_ws.resource(_ws.resource(OUT / 'sd_card/conv') / OUT.name), '*.bin'):
        if p.name not in names: p.unlink()
    sweep.save(_ws.resource(OUT / 'package_audit.json'), dict(complete=True, binaries=len(images), exactly_one_linked_kernel_per_binary=True,
               no_double_instructions=True, no_whole_vector_spills=True, allowed_Uk=[1, 2, 4]))
    d = _ws.resource(OUT / 'deploy'); d.mkdir(exist_ok=True)
    with tarfile.open(_ws.resource(d / 'sd_package.tar.gz'), 'w:gz') as tar:
        for p in sorted(_ws.iterdir(_ws.resource(_ws.resource(OUT / 'sd_card/conv') / OUT.name))):
            if p.is_file(): tar.add(p, arcname='conv/' + OUT.name + '/' + p.name)
    print('FORWARD_TRANSFER_PACKAGE', len(images), 'binaries', flush=True)


def run():
    configure()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    assert json.loads((_ws.resource(OUT / 'validation.json')).read_text())['complete']
    assert json.loads((_ws.resource(OUT / 'sd_deployment.json')).read_text())['all_board_md5_verified']
    images = json.loads((_ws.resource(OUT / 'images.json')).read_text())['images']
    for image in images:
        assert sweep.sha(_ws.resource(ROOT / image['binary_path'])) == image['binary_sha256']
        row = image['rows'][0]; assert sweep.sha(_ws.resource(ROOT / row['production_source'])) == row['source_sha256']
    runner = sweep.Runner(selection, argparse.Namespace(tags=list(sweep.TAGS)))
    def stop(signum, frame): runner.stop_requested = True
    signal.signal(signal.SIGINT, stop); signal.signal(signal.SIGTERM, stop)
    try:
        runner.run(images)
    except BaseException as exc:
        runner.state.update(status='stopped' if isinstance(exc, sweep.StopAfterDose) else 'error', error=repr(exc)); runner.persist()
        sweep.step('echo 1 > /sys/class/gpio/gpio412/value; sync', 20)
        raise


def summarize():
    import summarize_dinput
    summarize_dinput.OUT = OUT; summarize_dinput.main()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    current = {(r['tag'], r['group'], r['name']): r for r in csv.DictReader((_ws.resource(OUT / 'measurements.csv')).open())}
    coverage = json.loads((_ws.resource(OUT / 'coverage.json')).read_text())
    timed = {(r['tag'], r['group'], r['name']): r for r in coverage['isolated_timeouts_or_traps']}
    oldrows = list(csv.DictReader((_ws.resource(OLD / 'measurements.csv')).open()))
    comparison = []
    for m in selection['mappings']:
        key = m['tag'], m['group'], m['dinput_kernel']; row = current.get(key)
        status = ('PASS (reused)' if m['status'] == 'REUSED_PASS' else 'TIMEOUT (reused)' if m['status'] == 'REUSED_TIMEOUT'
                  else row['status'] if row else timed[key]['status'].upper() if key in timed else 'PENDING')
        cycles = int(row['cycles']) if row and row['status'] == 'PASS' else m['cycles'] if m['status'] == 'REUSED_PASS' else None
        previous = [r for r in oldrows if r['tag'] == m['tag'] and r['group'] == m['group'] and r['status'] == 'PASS']
        previous_best = min(previous, key=lambda r: int(r['cycles'])) if previous else None
        comparison.append(dict(tag=m['tag'], layout=m['layout'], layer=m['layer'], forward_kernel=m['forward_kernel'],
            dinput_kernel=m['dinput_kernel'], lmul=m['lmul'], **{'U'+a:m['factors'][a] for a in ('n','c','h','w','k','r','s')},
            status=status, cycles=cycles or '', previous_dinput_best=previous_best['name'] if previous_best else '',
            previous_dinput_best_cycles=int(previous_best['cycles']) if previous_best else '',
            speedup_vs_previous_best=int(previous_best['cycles']) / cycles if previous_best and cycles else '',
            forward_batch=1, dinput_batch=32, forward_cycles=m['forward_cycles'],
            ideal_dinput_cycles=32*m['forward_cycles'],
            dinput_cycles_per_image=cycles/32 if cycles else '',
            dinput_to_forward_cycles=cycles/m['forward_cycles'] if cycles else '',
            normalized_batch_ratio=cycles/(32*m['forward_cycles']) if cycles else '',
            overhead_vs_ideal_percent=100*(cycles/(32*m['forward_cycles'])-1) if cycles else '',
            metadata=row['metadata'] if row else m['metadata'] or ''))
    with (_ws.resource(OUT / 'forward_transfer_comparisons.csv')).open('w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=list(comparison[0])); w.writeheader(); w.writerows(comparison)
    lines = ['# Forward winner unrolls transferred to dInput', '',
             'FP32 · batch 32 · one dataset · kernel-only cycles. Forward and dInput raw cycle counts are not compared across different batches.',
             'Forward output K → dInput output C; forward reduction C → dInput reduction K; p,q → h,w.',
             'NHWC uses the forward NCHWc winner with B equal to the complete output-channel count. Its r,s remain rolled and Uk=2.',
             'This transfers factors and access mode while retaining the current dInput scalar-source MAC order; it does not copy the forward reduction loop permutation.', '',
             '| Architecture | Layout / layer | Forward winner | dInput transfer | Status | Cycles | Speedup vs prior dInput best |',
             '|---|---|---|---|---|---:|---:|']
    for r in comparison:
        c = f'{r["cycles"]:,}' if r['cycles'] else '—'; speed = f'{r["speedup_vs_previous_best"]:.3f}×' if r['speedup_vs_previous_best'] else '—'
        lines.append(f'| {r["tag"]} | {r["layout"]} / {r["layer"]} | {r["forward_kernel"]} | {r["dinput_kernel"]} | {r["status"]} | {c} | {speed} |')
    (_ws.resource(OUT / 'COMPARISON.md')).write_text('\n'.join(lines) + '\n')
    batch_lines = ['# Forward winner vs matched dInput unroll: batch-32 scaling', '',
        'FP32 · same architecture, logical layer dimensions, LMUL and mapped unroll factors · kernel-only cycles.', '',
        '**Ideal reference:** dInput(N=32) cycles = 32 × forward(N=1) cycles.',
        '**Normalized ratio:** dInput cycles / (32 × forward cycles). 1.000 is ideal; above 1 means extra cycles per image.', '',
        'conv1_2: C=K=32, H=W=32. conv2_2: C=K=64, H=W=16. Both use 3×3, stride 1, same padding.',
        'Each layer has 9,437,184 logical FMAs per image, or 301,989,888 at batch 32. Flat padding overcomputation occurs in both passes.',
        'Weights are already prepared; timing excludes rotation/packing, initialization and correctness checks.', '',
        'The x32 reference assumes comparable per-image execution. Cache/weight reuse, initialization instructions, batch-loop setup',
        'and instruction scheduling can move the measured ratio above or below one. Matching factors does not imply identical code.',
        'NHWC retains dInput channel,r,s reduction order, whereas the forward NCHWc winner uses r,s,channel with paired channel loads.',
        'The rolled transferred NHWC bodies have zero generated prefetch statements: they do not reproduce the forward double-buffer pipeline.',
        'Thus an NHWC deviation here cannot be attributed to batch size alone. See [pipeline and timing audit](BATCH32_INTERPRETATION.md).', '',
        '[Live scaling plot (PNG)](BATCH32_SCALING.png) · [PDF](BATCH32_SCALING.pdf)', '',
        '| Architecture | Layout / layer | Forward kernel | dInput unroll | Status | Forward N=1 cycles | Ideal ×32 | dInput N=32 cycles | Actual multiple | Normalized ratio | Change vs ideal |',
        '|---|---|---|---|---|---:|---:|---:|---:|---:|---:|']
    for r in comparison:
        cy = f'{r["cycles"]:,}' if r['cycles'] else '—'
        multiple = f'{r["dinput_to_forward_cycles"]:.2f}×' if r['cycles'] else '—'
        ratio = f'{r["normalized_batch_ratio"]:.3f}' if r['cycles'] else '—'
        overhead = f'{r["overhead_vs_ideal_percent"]:+.2f}%' if r['cycles'] else '—'
        batch_lines.append(f'| {r["tag"]} | {r["layout"]} / {r["layer"]} | {r["forward_kernel"]} | '
              f'{r["dinput_kernel"]} | {r["status"]} | {r["forward_cycles"]:,} | {r["ideal_dinput_cycles"]:,} | {cy} | '
              f'{multiple} | {ratio} | {overhead} |')
    batch_lines += ['', '[Exact plotted data and provenance](forward_transfer_comparisons.csv). Pending/timeouts have no invented timing.', '']
    (_ws.resource(OUT / 'BATCH32_SCALING.md')).write_text('\n'.join(batch_lines))
    import plot_dinput_forward_batch_scaling
    plot_dinput_forward_batch_scaling.main()


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__); ap.add_argument('action', choices=('prepare', 'validate', 'build', 'run', 'summarize'))
    globals()[ap.parse_args().action]()

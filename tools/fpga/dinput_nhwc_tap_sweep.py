#!/usr/bin/env python3
"""Matched NHWC r/s unroll experiment; reuse the single-kernel FPGA protocol."""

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
import concurrent.futures
import copy
import csv
import datetime
import hashlib
import json
from pathlib import Path
import signal
import sys
import tarfile

import dinput_sweep as sweep

ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
ORIGINAL = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_single')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dinput_nhwc_taps')
KERNELS = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/nhwc_tap_unroll')
VARIANTS = ((1, 1), (1, 3), (3, 1))
sys.path.insert(0, str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')))
import pool_emit
import spike_smoke as spike


def prepare():
    OUT.mkdir(exist_ok=True)
    selection = json.loads((_ws.resource(ORIGINAL / 'selection.json')).read_text())
    originals = {(r['group'], r['name']): r for r in selection['rows']}
    cells = [r for r in csv.DictReader((_ws.resource(ORIGINAL / 'plots/best_unroll_per_lmul.csv')).open())
             if r['layout'] == 'NHWC' and r['cycles']]
    assert len(cells) == 15
    anchors = []
    for c in cells:
        anchors.append(dict(tag=c['bitstream'], group='nhwc_' + c['layer'] + '_n32',
                            name=c['kernel'], cycles=int(c['cycles']), metadata=c['metadata'],
                            transferred_from=None))
    # No NHWC measurement exists on V8192. Transfer the best V4096 m1 block,
    # measuring the unchanged full-tap binary there as a fresh baseline first.
    for layer in ('conv1_2', 'conv2_2'):
        c = next(c for c in cells if c['bitstream'] == 'L2_V4096' and c['layer'] == layer and c['lmul'] == '1')
        anchors.append(dict(tag='L4_V8192', group='nhwc_' + layer + '_n32', name=c['kernel'],
                            cycles=None, metadata=None, transferred_from='L2_V4096'))
    required = {}
    for anchor in anchors:
        required.setdefault((anchor['group'], anchor['name']), set()).add(anchor['tag'])
    rows = []
    default_checks = []
    for (group, name), tags in sorted(required.items()):
        original = originals[group, name]
        assert original['mode'] == 'db' and original['factors']['k'] == 1
        meta = json.loads((_ws.resource(ROOT / original['baseline_metadata'])).read_text())
        source = _ws.resource(ROOT / original['source'])
        # The new option must leave the original full-tap generator unchanged.
        full, _, _ = pool_emit.generate(source, meta, original['lmul'], original['lowering_factors'], 'db')
        full = pool_emit.linked_source(full, original['function'])
        assert full == (_ws.resource(ROOT / original['production_source'])).read_text()
        default_checks.append(dict(group=group, name=name, byte_identical=True))
        for ur, us in VARIANTS:
            row = copy.deepcopy(original)
            row['name'] = name + f'_r{ur}s{us}'
            row['function'] = 'dp_' + row['name']
            row['factors'].update(r=ur, s=us)
            row['tap_unroll'] = [ur, us]
            row['baseline_name'] = name
            row['eligible_tags'] = sorted(tags)
            directory = _ws.resource(_ws.resource(KERNELS / group) / row['name'])
            directory.mkdir(parents=True, exist_ok=True)
            rvv, scalar, info = pool_emit.generate(source, meta, row['lmul'], row['lowering_factors'], 'db', tap_unroll=(ur, us))
            rvv = pool_emit.linked_source(rvv, row['function'])
            assert rvv.count('vsetvli') == 1 and 'vfslide' not in rvv
            assert info['registers_reserved'] == original['registers']
            assert info['metrics'].get('partial_regions', 0) == 0
            (_ws.resource(directory / 'rvv.c')).write_text(rvv)
            (_ws.resource(directory / 'scalar.c')).write_text(scalar)
            sweep.save(_ws.resource(directory / 'metadata.json'), dict(baseline=original['production_source'],
                       tap_unroll=[ur, us], lowering=info, unchanged_output_block=True,
                       db_note='Same two-group scheduler; a one-tap body has no next visible weight to prefetch'))
            row.update(production_source=str(_ws.relative(_ws.resource(directory / 'rvv.c'), ROOT)),
                       source_sha256=sweep.sha(_ws.resource(directory / 'rvv.c')), lowering=info,
                       directory=str(directory), baseline_source=str(source))
            rows.append(row)
    # Include only the two missing V8192 full-tap baseline measurements.
    for anchor in anchors:
        if anchor['cycles'] is None:
            row = copy.deepcopy(originals[anchor['group'], anchor['name']])
            row.update(eligible_tags=[anchor['tag']], tap_unroll=[3, 3], baseline_name=anchor['name'])
            rows.append(row)
    assert len(rows) == 26 and sum(len(r['eligible_tags']) for r in rows) == 53
    for row in rows:
        assert row['lmul'] == originals[row['group'], row['baseline_name']]['lmul']
        assert row['registers'] == originals[row['group'], row['baseline_name']]['registers']
    result = dict(created=sweep.now(), protocol=sweep.PROTOCOL, execution_limit_seconds=10,
                  batch=32, datasets=1, unique_sources=len(rows), by_group=dict(__import__('collections').Counter(r['group'] for r in rows)),
                  by_tag={tag: sum(tag in r['eligible_tags'] for r in rows) for tag in sweep.TAGS},
                  rows=rows, anchors=anchors, paired_existing_cells=15,
                  v8192_transferred_cells=2, new_executions=53,
                  default_generator_checks=default_checks,
                  baseline_selection_sha256=sweep.sha(_ws.resource(ORIGINAL / 'selection.json')),
                  baseline_winners_sha256=sweep.sha(_ws.resource(ORIGINAL / 'plots/best_unroll_per_lmul.csv')),
                  generator_sha256=sweep.sha(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/rvv_schedule.py')))
    sweep.save(_ws.resource(OUT / 'selection.json'), result)
    sweep.save(_ws.resource(OUT / 'execution_policy.json'), dict(excluded_lmuls=[], reason='Explicit matched NHWC r/s experiment, selected anchors only'))
    print('PREPARED', len(rows), 'binary sources;', result['new_executions'], 'FPGA executions', flush=True)


def validate():
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    # Three representative kernels cover all new tap forms, both layers,
    # and m1/m2. Spike is sampled; each FPGA case also checks every output.
    requested = [('conv1_2', 1, [1, 1]), ('conv2_2', 2, [1, 3]), ('conv1_2', 1, [3, 1])]
    chosen = []
    for layer, m, taps in requested:
        row = next(copy.deepcopy(r) for r in selection['rows'] if r['layer'] == layer and r['lmul'] == m and r['tap_unroll'] == taps)
        row['artifacts'] = {'rvv.c': row['source_sha256']}
        row['object_path'] = str(sweep.compile_one(_ws.resource(ROOT / row['production_source']), _ws.resource(_ws.resource(Path(row['directory'])) / 'rvv.o')))
        chosen.append(row)
    spike.OUT = _ws.resource(OUT / 'validation/spike')
    spike.OUT.mkdir(parents=True, exist_ok=True)
    rt = spike.runtime()
    results = []
    for row in chosen:
        # Isolate each sample to keep its result/provenance distinct.
        spike.OUT = _ws.resource(_ws.resource(OUT / 'validation/spike') / row['name'])
        (spike.OUT / row['group']).mkdir(parents=True, exist_ok=True)
        result = spike.group_check((row['group'], [row]), rt, vlens=(256,))
        results.append(result)
        assert result['complete'], result
    sweep.save(_ws.resource(OUT / 'validation.json'), dict(complete=True, sampled=True, kernels=3, vlen=256, results=results))
    print('SAMPLED_SPIKE_PASS 3 kernels', flush=True)


def configure():
    sweep.OUT = OUT
    sweep.SD_SUBDIR = 'dinput_nhwc_taps'


def build():
    configure()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    for layer in ('conv1_2', 'conv2_2'):
        sweep.reference(layer)
    with concurrent.futures.ThreadPoolExecutor(2) as workers:
        builds = list(workers.map(lambda row: sweep.build(row['group'], [row]), selection['rows']))
    images = sweep.package(builds)
    # Remove only superseded hashes from this new, not-yet-deployed package.
    # Earlier experiments and all measured binaries are in separate folders.
    names = {i['sd_name'] for i in images}
    for path in _ws.glob_paths(_ws.resource(OUT / 'sd_card/conv/dinput_nhwc_taps'), '*.bin'):
        if path.name not in names:
            path.unlink()
    sweep.save(_ws.resource(OUT / 'package_audit.json'), dict(complete=True, binaries=len(images), exactly_one_linked_kernel_per_binary=True,
               source_hashes_verified=True, no_double_instructions=True, no_whole_vector_spills=True))
    directory = _ws.resource(OUT / 'deploy')
    directory.mkdir(exist_ok=True)
    archive = _ws.resource(directory / 'sd_package.tar.gz')
    with tarfile.open(archive, 'w:gz') as tar:
        for path in sorted(_ws.iterdir(_ws.resource(OUT / 'sd_card/conv/dinput_nhwc_taps'))):
            if path.is_file():
                tar.add(path, arcname='conv/dinput_nhwc_taps/' + path.name)
    print('ARCHIVE', archive.stat().st_size, 'bytes', flush=True)


def run():
    configure()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    validation = json.loads((_ws.resource(OUT / 'validation.json')).read_text())
    deployment = json.loads((_ws.resource(OUT / 'sd_deployment.json')).read_text())
    assert validation['complete'] and deployment['all_board_md5_verified']
    images = json.loads((_ws.resource(OUT / 'images.json')).read_text())['images']
    assert len(images) == deployment['binaries'] == 26
    for image in images:
        assert image['binary_sha256'] == sweep.sha(_ws.resource(ROOT / image['binary_path']))
        assert image['rows'][0]['source_sha256'] == sweep.sha(_ws.resource(ROOT / image['rows'][0]['production_source']))
    # Full-tap V8192 controls run before the corresponding partial variants.
    images.sort(key=lambda i: (i['group'], i['rows'][0]['tap_unroll'] != [3, 3], i['name']))
    runner = sweep.Runner(selection, argparse.Namespace(tags=list(sweep.TAGS)))
    def stop(signum, frame):
        runner.stop_requested = True
    signal.signal(signal.SIGINT, stop)
    signal.signal(signal.SIGTERM, stop)
    try:
        runner.run(images)
    except BaseException as exc:
        runner.state.update(status='stopped' if isinstance(exc, sweep.StopAfterDose) else 'error', error=repr(exc))
        runner.persist()
        sweep.step('echo 1 > /sys/class/gpio/gpio412/value; sync', 20)
        raise


def summarize():
    # Reuse the validated raw result parser and CSV schema in a separate folder.
    import summarize_dinput
    summarize_dinput.OUT = OUT
    summarize_dinput.main()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    current = list(csv.DictReader((_ws.resource(OUT / 'measurements.csv')).open()))
    old = list(csv.DictReader((_ws.resource(ORIGINAL / 'measurements.csv')).open()))
    observed = {(r['tag'], r['group'], r['name']): r for r in old + current}
    measurements = {(r['tag'], r['group'], r['name']): r for r in old + current if r['status'] == 'PASS'}
    cov = json.loads((_ws.resource(OUT / 'coverage.json')).read_text())
    timed = {(r['tag'], r['group'], r['name']): r['status'].upper() for r in cov['isolated_timeouts_or_traps']}
    comparison = []
    for anchor in selection['anchors']:
        baseline = measurements.get((anchor['tag'], anchor['group'], anchor['name']))
        for ur, us in ((3, 3), *VARIANTS):
            name = anchor['name'] if (ur, us) == (3, 3) else anchor['name'] + f'_r{ur}s{us}'
            row = measurements.get((anchor['tag'], anchor['group'], name))
            key = anchor['tag'], anchor['group'], name
            status = observed[key]['status'] if key in observed else timed.get(key, 'PENDING')
            comparison.append(dict(tag=anchor['tag'], group=anchor['group'], baseline_kernel=anchor['name'],
                       Ur=ur, Us=us, kernel=name, status=status, cycles=int(row['cycles']) if row else '',
                       full_tap_cycles=int(baseline['cycles']) if baseline else '',
                       speedup_vs_full=int(baseline['cycles']) / int(row['cycles']) if baseline and row else '',
                       metadata=row['metadata'] if row else '', transferred_from=anchor['transferred_from'] or ''))
    with (_ws.resource(OUT / 'tap_comparisons.csv')).open('w', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=list(comparison[0])); writer.writeheader(); writer.writerows(comparison)
    lines = ['# NHWC dInput: matched filter-tap unroll comparison', '',
             'FP32 · batch 32 · double-buffer scheduler · one dataset · kernel-only cycles.',
             'Output block and LMUL are fixed within each comparison. V8192 anchors are transferred from V4096 and measured afresh.',
             'A one-tap body cannot prefetch a second visible weight: reduced unrolling also reduces cross-tap scheduling scope.', '',
             '| Architecture | Layer | Output block / LMUL | Ur | Us | Status | Cycles | Speedup vs (3,3) |',
             '|---|---|---|---:|---:|---|---:|---:|']
    for r in comparison:
        speed = f'{r["speedup_vs_full"]:.3f}×' if r['speedup_vs_full'] != '' else '—'
        cycles = f'{r["cycles"]:,}' if r['cycles'] != '' else '—'
        lines.append(f'| {r["tag"]} | {r["group"].replace("nhwc_", "").replace("_n32", "")} | '
                     f'{r["baseline_kernel"]} | {r["Ur"]} | {r["Us"]} | {r["status"]} | {cycles} | {speed} |')
    (_ws.resource(OUT / 'COMPARISON.md')).write_text('\n'.join(lines) + '\n')


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('action', choices=('prepare', 'validate', 'build', 'run', 'summarize'))
    globals()[ap.parse_args().action]()


if __name__ == '__main__':
    main()

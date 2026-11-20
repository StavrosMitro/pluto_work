#!/usr/bin/env python3
"""dInput batch 32: exhaustive register-blocking search, pruned only where a run cannot inform.

Harness, build, package and board protocol are those of dinput_total.py. The time is ONE interval:
padding (dense dO -> padded input) + kernel + compaction (Flat stream -> dense dI), with no cycle
reads in between, as in the network. Old kernel-only measurements are therefore not reused.

Only unrolls that change the vector registers: the output axes (Flat n,c; NCHW n,c,h; NHWC n,h,w).
Uk = 1 and full r,s taps everywhere (neither changes the vector registers). Access: sl, NHWC db.

  1. Useful LMUL: m runs on a bitstream only if m/2 does not already cover the vector axis.
  2. One factor per pass count: per axis (cache tile included) only the smallest factor giving each
     number of passes; a larger factor with the same passes adds accumulators and a cleanup only.
  3. Maximal blocks per LMUL: a block is dropped when a block of the same LMUL that contains it fits
     the 32 registers (an unroll that adds registers and removes passes is still available).
Every kernel runs on every bitstream rule 1 allows: padding and compaction use the bitstream's own
m8 vl, so bitstreams that share the kernel's vl still differ in the whole operation.

  prepare | validate | build | run [--tags ...] | summarize
"""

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
import collections
import concurrent.futures
import copy
import csv
import itertools
import json
import math
import re
from fractions import Fraction
from pathlib import Path

import dinput_sweep as sweep
import dinput_total as dt

ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_exhaustive')
SUBDIR = 'dinput_n32_exhaustive'
KERNELS = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/n32_exhaustive')
OLD = (_ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_single'), _ws.resource(_workspace_root / 'experiments/fpga/dinput_forward_unroll'))
TEMPS = {'sl': 4, 'db': 2}
AXES = {'flat': ('n', 'c'), 'nchw': ('n', 'c', 'h'), 'nhwc': ('n', 'h', 'w')}
EXTENT_KEY = {'n': 'N', 'c': 'C', 'h': 'P', 'w': 'Q'}


def lanes_vlen(tag):
    m = re.match(r'L(\d+)_V(\d+)$', tag)
    return int(m[1]), int(m[2])


def tiles(extent, size):
    return [size] * (extent // size) + ([extent % size] if extent % size else [])


def factors(extent, size):
    """Smallest factor for each pass count over the cache tiles of one axis."""
    best = {}
    for f in range(1, size + 1):
        best.setdefault(sum(math.ceil(t / f) for t in tiles(extent, size)), f)
    return sorted(best.values())


def coverage(extent, size, f):
    return sum(t // f * f for t in tiles(extent, size)) / extent


def kernel_name(layout, f, m, mode):
    return 'c_' + ''.join(a + str(f[a]) for a in AXES[layout]) + f'k1_m{m}_{mode}'


def old_rows():
    rows = {}
    for directory in OLD:
        for r in json.loads((_ws.resource(directory / 'selection.json')).read_text())['rows']:
            rows.setdefault((r['group'], r['name']), r)
    return rows


def space(template):
    """Rules 1-3 for one group; template is a row of that group from the single-kernel selection."""
    layout, tiles_ = template['layout'], template['cache_tiles']
    shape = dict(N=32, **sweep.base.LAYERS[template['layer']])
    avl, mode = template['max_avl'], 'db' if layout == 'nhwc' else 'sl'
    options = {a: factors(shape[EXTENT_KEY[a]], tiles_[a]) for a in AXES[layout]}
    blocks = []
    for m in (1, 2, 4, 8):
        tags = [t for t in sweep.TAGS if m == 1 or lanes_vlen(t)[1] // 32 * (m // 2) < avl]
        cap = 32 // m - TEMPS[mode]
        if not tags or cap < 1:
            continue
        fit = [dict(zip(AXES[layout], v)) for v in itertools.product(*options.values()) if math.prod(v) <= cap]
        for f in fit:
            if any(g != f and all(g[a] >= f[a] for a in f) for g in fit):
                continue
            blocks.append(dict(lmul=m, mode=mode, f=f, tags=tags, accumulators=math.prod(f.values()),
                               registers=(math.prod(f.values()) + TEMPS[mode]) * m,
                               coverage=math.prod(coverage(shape[EXTENT_KEY[a]], tiles_[a], f[a]) for a in f)))
    return blocks


def strip_function(text):
    return re.sub(r'\bd[pf]_c_\w+\(void\)', 'F(void)', text)


def generate(template, block, name):
    meta = json.loads((_ws.resource(ROOT / template['baseline_metadata'])).read_text())
    lowering = {**dict(n=1, c=1, h=1, w=1, k=1, r=1, s=1), **block['f']}
    rvv, scalar, info = dt.pool_emit.generate(_ws.resource(ROOT / template['source']), meta, block['lmul'], lowering, block['mode'])
    rvv = dt.pool_emit.linked_source(rvv, 'dp_' + name)
    assert info['registers_reserved'] == block['registers'], (name, info['registers_reserved'])
    directory = _ws.resource(_ws.resource(KERNELS / template['group']) / name)
    directory.mkdir(parents=True, exist_ok=True)
    sweep.write_if_changed(_ws.resource(directory / 'rvv.c'), rvv)
    sweep.write_if_changed(_ws.resource(directory / 'scalar.c'), scalar)
    sweep.save(_ws.resource(directory / 'metadata.json'), dict(rule='exhaustive maximal pass-minimal block', lowering=info))
    return _ws.resource(directory / 'rvv.c'), info


def build_row(args):
    template, block, previous = args
    layout = template['layout']
    f = {**dict(n=1, c=1, h=1, w=1, k=1, r=3, s=3), **block['f']}
    name = kernel_name(layout, f, block['lmul'], block['mode'])
    path, info = generate(template, block, name)
    row = copy.deepcopy(template)
    for key in ('origin', 'tap_unroll', 'control_reason', 'pluto_factor'):
        row.pop(key, None)
    share = Fraction(block['coverage']).limit_denominator(1 << 20)
    row.update(name=name, function='dp_' + name, kind='custom', lmul=block['lmul'], mode=block['mode'],
               factors=f, lowering_factors=dict(f, r=1, s=1), accumulator_vectors=block['accumulators'],
               registers=block['registers'], control=False, control_reason=None,
               output_main_coverage=dict(numerator=share.numerator, denominator=share.denominator, fraction=block['coverage']),
               production_source=str(_ws.relative(path, ROOT)), source_sha256=sweep.sha(path), lowering=info,
               useful_tags=block['tags'], origin='exhaustive_maximal', tap_unroll=[3, 3])
    # The old measurement counts only for the same instruction stream.
    row['identical_to_measured'] = bool(previous) and strip_function(path.read_text()) == strip_function(
        (_ws.resource(ROOT / previous['production_source'])).read_text())
    return row


def prepare():
    OUT.mkdir(exist_ok=True)
    templates = {}
    for r in json.loads((_ws.resource(OLD[0] / 'selection.json')).read_text())['rows']:
        if not r['control'] and r['mode'] in TEMPS:
            templates.setdefault(r['group'], r)
    previous = old_rows()
    jobs = []
    for group, template in sorted(templates.items()):
        for block in space(template):
            name = kernel_name(template['layout'], {**dict(n=1, c=1, h=1, w=1), **block['f']}, block['lmul'], block['mode'])
            jobs.append((template, block, previous.get((group, name))))
    with concurrent.futures.ProcessPoolExecutor(4) as workers:
        rows = list(workers.map(build_row, jobs))
    for row in rows:
        row['eligible_tags'] = list(row['useful_tags'])
    built = sorted(rows, key=lambda r: (r['group'], r['lmul'], r['name']))
    executions = sum(len(r['eligible_tags']) for r in built)
    result = dict(created=sweep.now(), protocol=sweep.PROTOCOL, execution_limit_seconds=sweep.EXECUTION_SECONDS,
                  batch=32, datasets=1, kernels_per_binary=1, unique_sources=len(built),
                  timing='one interval: padding (dense dO -> padded input) + kernel + compaction (Flat stream -> dense dI)',
                  policy='output-axis register blocking only; useful LMUL; one factor per pass count; maximal per LMUL; '
                         'Uk=1, r3s3, sl/db; every kernel on every useful bitstream; nothing reused',
                  kernels=len(rows), by_group=dict(collections.Counter(r['group'] for r in rows)),
                  by_tag={t: sum(t in r['eligible_tags'] for r in built) for t in sweep.TAGS},
                  executions=executions, generator_sha256=sweep.sha(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/rvv_schedule.py')), rows=built)
    sweep.save(_ws.resource(OUT / 'selection.json'), result)
    sweep.save(_ws.resource(OUT / 'execution_policy.json'), dict(excluded_lmuls=[], reason='eligible_tags already apply rule 1'))
    print('PREPARED', len(rows), 'kernels,', executions, 'executions', json.dumps(result['by_tag']), flush=True)


def configure():
    # dt.build/run call dt.configure again, which installs dt.driver: replace dt.driver itself, so that
    # every build and Spike check times padding + kernel + compaction as one interval.
    if not getattr(dt.driver, 'whole', False):
        separate = dt.driver
        def whole(group, rows, whole=True):
            return separate(group, rows, whole=True)
        whole.whole = True
        dt.driver = whole
    dt.OUT, dt.SUBDIR = OUT, SUBDIR
    dt.configure()


def validate():
    """Spike: two new kernels per layout and layer, the largest batch block and the largest cleanup."""
    import spike_smoke as spike
    configure()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    chosen = []
    for group in sorted(selection['by_group']):
        candidates = [r for r in selection['rows'] if r['group'] == group and not r['identical_to_measured']]
        first = max(candidates, key=lambda r: (r['factors']['n'], r['registers'], r['name']))
        second = min((r for r in candidates if r is not first), key=lambda r: (r['output_main_coverage']['fraction'], r['name']))
        chosen += [first, second]
    directory = _ws.resource(OUT / 'validation/spike')
    directory.mkdir(parents=True, exist_ok=True)
    spike.OUT = directory
    rt = spike.runtime()
    with concurrent.futures.ThreadPoolExecutor(4) as workers:
        results = list(workers.map(lambda row: dt.spike_check(row, directory, rt, whole=True), chosen))
    sweep.save(_ws.resource(OUT / 'validation.json'), dict(complete=all(r['passed'] for r in results), sampled=True,
                                            kernels=len(results), results=results))
    assert all(r['passed'] for r in results)


def build():
    configure()
    dt.build()


def run(tags):
    configure()
    # This suite's .bin ends before the 16-byte BSS alignment gap. The ARM
    # loader faults on some unaligned copy tails: pad only a temporary copy.
    sweep.Runner.PREP_SCRIPT = '/mnt/sd/conv/k4_app_prep_aligned.sh'
    policy = _ws.resource(OUT / 'programming_policy.json')
    sweep.Runner.PROGRAM_EVERY = json.loads(policy.read_text())['reprogram_every_binaries'] if policy.exists() else 1
    if sweep.Runner.PROGRAM_EVERY == 2:
        pilot = json.loads((_ws.resource(OUT / 'pair_programming_pilot.json')).read_text())
        assert pilot['complete'] and pilot['accepted'], 'Paired programming requires an accepted sampled pilot'
    dt.run(tags)


def summarize():
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    rows = {(r['group'], r['name']): r for r in selection['rows']}
    out = []
    for path in sorted(_ws.glob_paths(_ws.resource(OUT / 'runs'), '*/dose_*/metadata.json')):
        record = json.loads(path.read_text())
        r = rows[record['group'], record['names'][0]]
        m = dict(status=record['status'].upper(), cycles=None)
        if record.get('status') == 'complete':
            raw = _ws.resource(path.with_name('result.txt')).read_text()
            assert sweep.sha(_ws.resource(path.with_name('result.txt'))) == record['result_sha256']
            name, cycles = dt.WHOLE.search(raw).groups()
            assert int(cycles) == record['results'][0]['cycles']
            m = dict(status=record['results'][0]['status'], cycles=int(cycles))
        elif record.get('status') not in ('timeout', 'trap'):
            continue
        out.append(dict(tag=record['tag'], group=r['group'], name=r['name'], layout=r['layout'], layer=r['layer'],
                        reprogram_every_binaries=record.get('reprogram_every_binaries', 1),
                        pl_reprogrammed=record.get('pl_reprogrammed', True),
                        lmul=r['lmul'], Un=r['factors']['n'], Uc=r['factors']['c'], Uh=r['factors']['h'],
                        Uw=r['factors']['w'], registers=r['registers'], status=m['status'], cycles=m['cycles'],
                        milliseconds=m['cycles'] / 50e3 if m['cycles'] else None, metadata=str(_ws.relative(path, ROOT))))
    if out:
        with (_ws.resource(OUT / 'measurements_total.csv')).open('w', newline='') as f:
            writer = csv.DictWriter(f, fieldnames=list(out[0]))
            writer.writeheader()
            writer.writerows(out)
    best = {}
    for m in out:
        key = (m['tag'], m['layout'], m['layer'])
        if m['status'] == 'PASS' and (key not in best or m['cycles'] < best[key]['cycles']):
            best[key] = m
    status = collections.Counter(m['status'] for m in out)
    lines = ['# dInput batch 32: padding + kernel + compaction as one operation', '',
             f'Runs: {len(out)} of {selection["executions"]} ({dict(status)}).', '',
             '| Bitstream | Layout / layer | Best | LMUL | registers | cycles | ms |', '|---|---|---|---:|---:|---:|---:|']
    for (tag, layout, layer), m in sorted(best.items()):
        lines.append(f'| {tag} | {layout} / {layer} | {m["name"]} | m{m["lmul"]} | {m["registers"]} | '
                     f'{m["cycles"]:,} | {m["milliseconds"]:.1f} |')
    (_ws.resource(OUT / 'TOTAL.md')).write_text('\n'.join(lines) + '\n')
    print('\n'.join(lines))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('action', choices=('prepare', 'validate', 'build', 'run', 'summarize'))
    ap.add_argument('--tags', nargs='+', choices=sweep.TAGS, default=list(sweep.TAGS))
    args = ap.parse_args()
    if args.action == 'run':
        run(args.tags)
    else:
        globals()[args.action]()


if __name__ == '__main__':
    main()

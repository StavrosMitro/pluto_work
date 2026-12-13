#!/usr/bin/env python3
"""Collect the conv2_2 pluto_flow board runs from coroni into CSV files.

    python3 experiments/pluto_flow/conv2_2_board/collect.py [--no-fetch] [--layer conv2_2|conv2_1|conv1_2|conv1_1|operators|fc]

(paths below are for the default conv2_2; --layer conv2_1, conv1_2 or conv1_1 uses results/pluto_flow/<layer> and its cells;
--layer operators (2026-12-07, build_ops.py) uses results/pluto_flow/operators and operators/pluto_flow/minivggnet/<layer>/<op>/<layout>:
the batchnorm and max-pooling harnesses print only kernel=, so cycles = kernel cycles there and layer = bn1_bn2, pool1, ...)

2026-12-09 (user): two more sources.
- The L2_V2048 / L4_V4096 (noprobes_20261202) runs of every conv layer and of the operators, from the root
  pluto_flow_newbits_20261207/<layer>/runs/, into results/pluto_flow/<layer>/fpga/runs_newbits_20261207/. Their binaries
  are byte-identical to the L4_V2048 / L2_V4096 ones (checked by md5), so the Spike sample is matched by VLEN.
- --layer fc: the fully connected fc1 / fc2 (batch 32, build_fc.py) on L2_V1024, L4_V2048, L2_V4096, L2_V2048, L4_V4096,
  from pluto_flow_fc_20261207/runs/, into results/pluto_flow/fc and fc/pluto_flow/minivggnet/<layer>/<op>/<layout>. The FC
  harness prints packing=, kernel=, total=: cycles = kernel (the cell tables' cycles), packing_cycles = packing,
  total_with_packing_cycles = total (the cell tables' total_cycles).
Runs that never started and were archived (runs/not_started_*) and the 35 s grouped_sp TIMEOUTs that were run again at
75 s (runs/timeout35s_*) are not taken: only runs/<TAG>/<run>/ is fetched.

1. rsync from coroni only status.json + result.txt of every sweep run (runs/<TAG>/<cell__variant>/, L2_V1024, L4_V2048,
   L2_V4096; not the L4_V512 pilot), plus results.csv,
   into results/pluto_flow/conv2_2/fpga/runs/ (evidence). Invalid/old runs (runs/invalid_*, runs/timeout8s_*) are not taken.
2. results/pluto_flow/conv2_2/fpga_measurements.csv: one row per board run (long format, like the other flows).
   cycles = total of the harness = padding + kernel + compaction (dataset 0, N=32). NUMERICAL_FAIL keeps its cycles.
3. conv/pluto_flow/minivggnet/conv2_2/<cell>/measurements.csv: fpga_status/arch/cycles filled, one row per
   variant x measured bitstream; variants not run yet keep one NOT_RUN row. Safe to re-run at any time.
"""
import argparse, csv, json, subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
# Sweep with vectorized padding and prepacked dInput weights (2026-12-03). The earlier sweep (scalar padding, weight
# preparation inside the timed region; root pluto_flow_conv2_2_20261203) is kept in
# results/pluto_flow/conv2_2/legacy_scalar_padding_20261203/ and on coroni.
REMOTE = 'coroni:pluto_work_runs/pluto_flow_conv2_2_prepacked_20261203/runs/'
OUT = ROOT / 'results/pluto_flow/conv2_2'
CELLS = ROOT / 'conv/pluto_flow/minivggnet/conv2_2'
LAYER = 'conv2_2'
# --layer: run root on coroni per layer (conv2_1 added 2026-12-04: same harness, flags, steps and limits)
REMOTES = {'conv2_2': REMOTE, 'conv2_1': 'coroni:pluto_work_runs/pluto_flow_conv2_1_20261204/runs/',
           'conv1_2': 'coroni:pluto_work_runs/pluto_flow_conv1_2_20261205/runs/',    # conv1_2, conv1_1 added 2026-12-05
           'conv1_1': 'coroni:pluto_work_runs/pluto_flow_conv1_1_20261205/runs/',
           'operators': 'coroni:pluto_work_runs/pluto_flow_ops_20261207/runs/',      # batchnorm + max pooling, 2026-12-07
           'fc': 'coroni:pluto_work_runs/pluto_flow_fc_20261207/runs/'}              # fc1 + fc2, 2026-12-09
TAGS = ['L4_V512', 'L2_V1024', 'L4_V2048', 'L2_V4096', 'L2_V2048', 'L4_V4096']
SWEEP = ['L2_V1024', 'L4_V2048', 'L2_V4096']   # L4_V512 skipped by the user; its pilot (timeout 8 s) stays on coroni only
NEWBITS = ['L2_V2048', 'L4_V4096']             # noprobes_20261202 bitstreams, 2026-12-09
# (local dir under results/pluto_flow/<layer>/fpga/, remote runs/, tags) per layer; the default is the layer's own root
NEWBITS_REMOTE = 'coroni:pluto_work_runs/pluto_flow_newbits_20261207/%s/runs/'
SOURCES = {'fc': [('runs', REMOTES['fc'], SWEEP + NEWBITS)]}
FIELDS = ['cell', 'layer', 'op', 'layout', 'arch', 'variant', 'lmul', 'status', 'cycles', 'kernel_cycles', 'padding_cycles',
          'compaction_cycles', 'packing_cycles', 'total_with_packing_cycles', 'timing_scope', 'bad', 'spike', 'seconds', 'timeout_s', 'batch', 'dataset', 'binary_md5', 'time', 'evidence']


SPIKE_FILES = ['out/spike_sample.json']          # Spike: sample only (user, 2026-12-03)
VLEN_TAG = {512: 'L4_V512', 1024: 'L2_V1024', 2048: 'L4_V2048', 4096: 'L2_V4096'}


def fetch_spike(dst):
    # Spike results (3% sample): PASS/FAIL per (cell, variant, bitstream)
    dst.mkdir(parents=True, exist_ok=True)
    base = REMOTE.split(':', 1)[1].rsplit('/runs/', 1)[0]
    for f in SPIKE_FILES:
        subprocess.run(['rsync', '-a', 'coroni:%s/%s' % (base, f), str(dst / f.replace('/', '__'))], check=False)


def spike_map(dst):
    out = {}
    for p in sorted(dst.glob('*.json')):
        for r in json.loads(p.read_text()):
            ok = r.get('check') and str(r.get('bad')) == '0'
            # keyed by VLEN (2026-12-09): Spike has no LLC, and a binary runs on every bitstream of its VLEN
            out[(r['cell'], r['variant'], r['vlen'])] = 'PASS' if ok else 'FAIL'
    return out


def vlen_of(tag):
    return int(tag.split('_V')[1])


def fetch(dst, remote=None, tags=SWEEP):
    dst.mkdir(parents=True, exist_ok=True)
    rules = ['--include=/results.csv']
    for t in tags:
        rules += ['--include=/%s/' % t, '--include=/%s/*/' % t,
                  '--include=/%s/*/status.json' % t, '--include=/%s/*/result.txt' % t]
    subprocess.run(['rsync', '-a', '--delete', '--prune-empty-dirs'] + rules + ['--exclude=*', remote or REMOTE, str(dst) + '/'],
                   check=True)


def cell_names():
    # op/layout as the cell tables write them (dWeights_reduction_NCHW is a cell of its own: op dWeights, layout NCHW)
    names = {}
    for path in CELLS.glob('**/measurements.csv'):
        with path.open(newline='') as f:
            first = next(csv.DictReader(f))
        names[str(path.parent.relative_to(CELLS))] = (first['op'], first['layout'])
    return names


def rows(sources, spike):
    out, names = [], cell_names()
    for p in sorted(q for runs, tags in sources for t in tags for q in runs.glob(t + '/*/status.json')):
        s = json.loads(p.read_text()); t = s['task']
        op, layout = names[t['cell']]
        def num(key):
            value = s.get(key, s.get('fields', {}).get(key))
            return int(value) if value not in (None, '') else ''

        if op == 'dInput':
            if num('packing') != '':
                scope = 'prepacked'
            elif num('total') != '':
                scope = 'legacy_padding' if t['variant'] == 'simple' else 'legacy_combined'
            else:
                scope = ''
        else:
            scope = ''
        layer = t['cell'].split('/')[0] if LAYER in ('operators', 'fc') else LAYER
        total = num('kernel') if LAYER in ('operators', 'fc') else num('total')   # operators, fc: the kernel call is the timed scope
        if LAYER == 'fc':      # FC harness: packing = prepare_weights() (W_packed; ~10 cycles of counter reads elsewhere), total = both
            packing, with_packing, scope = num('packing'), num('total'), 'kernel'
        else:
            packing = num('packing') if op == 'dInput' else ''
            with_packing = num('total_with_packing') if op == 'dInput' else ''
        out.append(dict(cell=t['cell'], layer=layer, op=op, layout=layout, arch=t['bitstream'], variant=t['variant'], lmul=t.get('lmul', ''),
                        status=s['result'], cycles=total, kernel_cycles=num('kernel'), padding_cycles=num('padding'),
                        compaction_cycles=num('compaction'), packing_cycles=packing,
                        total_with_packing_cycles=with_packing,
                        timing_scope=scope, bad=num('bad'), seconds=num('seconds_to_done'),
                        spike=spike.get((t['cell'], t['variant'], vlen_of(t['bitstream'])), ''),
                        timeout_s=s.get('timeout_seconds', ''), batch=32, dataset=0, binary_md5=t['binary_md5'],
                        time=s.get('time', ''), evidence=str(p.parent.relative_to(ROOT))))
    out.sort(key=lambda r: (r['cell'], TAGS.index(r['arch']), r['variant']))
    return out


def update_cell(path, measured):
    with path.open(newline='') as f:
        reader = csv.DictReader(f); header = reader.fieldnames; old = list(reader)
    timing_fields = ('timing_scope', 'padding_cycles', 'kernel_cycles', 'compaction_cycles',
                     'packing_cycles', 'total_with_packing_cycles')
    if LAYER == 'fc':     # the FC cell tables (generate_unrolls.py) have their own packing_cycles / total_cycles columns
        timing = {'packing_cycles': 'packing_cycles', 'total_cycles': 'total_with_packing_cycles'}
    elif old and old[0]['op'] == 'dInput':
        timing = {field: field for field in timing_fields}
    else:
        timing = {}
    header.extend(field for field in timing if field not in header)
    order, template = [], {}
    for r in old:
        if r['variant'] not in template:
            order.append(r['variant'])
            template[r['variant']] = dict(r, fpga_status='NOT_RUN', arch='', cycles='')
            template[r['variant']].update({field: '' for field in timing})
    new = []
    for v in order:
        runs = sorted(measured.get(v, []), key=lambda m: TAGS.index(m['arch']))
        if not runs:
            new.append(template[v]); continue
        for m in runs:
            row = dict(template[v], fpga_status=m['status'], arch=m['arch'], cycles=m['cycles'])
            row.update({field: m[source] for field, source in timing.items()})
            new.append(row)
    missing = set(measured) - set(template)
    assert not missing, '%s: board variants not in the cell table: %s' % (path, sorted(missing)[:5])
    with path.open('w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=header, lineterminator='\n'); w.writeheader(); w.writerows(new)
    return sum(1 for r in new if r['fpga_status'] != 'NOT_RUN')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--no-fetch', action='store_true', help='use the local copy only')
    ap.add_argument('--layer', default='conv2_2', choices=sorted(REMOTES))
    a = ap.parse_args()
    global REMOTE, OUT, CELLS, LAYER
    LAYER, REMOTE = a.layer, REMOTES[a.layer]
    OUT, CELLS = ROOT / 'results/pluto_flow' / a.layer, ROOT / 'conv/pluto_flow/minivggnet' / a.layer
    if a.layer == 'operators':
        CELLS = ROOT / 'operators/pluto_flow/minivggnet'
    if a.layer == 'fc':
        CELLS = ROOT / 'fc/pluto_flow/minivggnet'
    sources = SOURCES.get(a.layer, [('runs', REMOTE, SWEEP),
                                    ('runs_newbits_20261207', NEWBITS_REMOTE % a.layer, NEWBITS)])
    if not a.no_fetch:
        for local, remote, tags in sources:
            fetch(OUT / 'fpga' / local, remote, tags)
        fetch_spike(OUT / 'spike')
    data = rows([(OUT / 'fpga' / local, tags) for local, _, tags in sources], spike_map(OUT / 'spike'))
    OUT.mkdir(parents=True, exist_ok=True)
    with (OUT / 'fpga_measurements.csv').open('w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=FIELDS, lineterminator='\n'); w.writeheader(); w.writerows(data)
    by_cell = {}
    for r in data:
        by_cell.setdefault(r['cell'], {}).setdefault(r['variant'], []).append(r)
    for path in sorted(CELLS.glob('**/measurements.csv')):
        cell = str(path.parent.relative_to(CELLS))
        n = update_cell(path, by_cell.get(cell, {}))
        if n:
            print('%-30s %4d measured rows' % (cell, n))
    counts = {}
    for r in data:
        counts[(r['arch'], r['status'])] = counts.get((r['arch'], r['status']), 0) + 1
    print('runs:', len(data), ' '.join('%s/%s=%d' % (k[0], k[1], v) for k, v in sorted(counts.items(), key=lambda kv: (TAGS.index(kv[0][0]), kv[0][1]))))
    print('wrote', (OUT / 'fpga_measurements.csv').relative_to(ROOT))


if __name__ == '__main__':
    main()

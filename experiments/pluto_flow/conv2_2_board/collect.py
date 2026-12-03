#!/usr/bin/env python3
"""Collect the conv2_2 pluto_flow board runs from coroni into CSV files.

    python3 experiments/pluto_flow/conv2_2_board/collect.py [--no-fetch]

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
REMOTE = 'coroni:pluto_work_runs/pluto_flow_conv2_2_20261203/runs/'
OUT = ROOT / 'results/pluto_flow/conv2_2'
CELLS = ROOT / 'conv/pluto_flow/minivggnet/conv2_2'
TAGS = ['L4_V512', 'L2_V1024', 'L4_V2048', 'L2_V4096']
SWEEP = ['L2_V1024', 'L4_V2048', 'L2_V4096']   # L4_V512 skipped by the user; its pilot (timeout 8 s) stays on coroni only
FIELDS = ['cell', 'layer', 'op', 'layout', 'arch', 'variant', 'lmul', 'status', 'cycles', 'kernel_cycles', 'padding_cycles',
          'compaction_cycles', 'packing_cycles', 'total_with_packing_cycles', 'timing_scope', 'bad', 'spike', 'seconds', 'timeout_s', 'batch', 'dataset', 'binary_md5', 'time', 'evidence']


SPIKE_FILES = ['out/spike_sample.json', 'out_spike_dw/spike_all.json', 'out_spike_dwred/spike_all.json',
               'out_spike_dwflat/spike_all.json']
VLEN_TAG = {512: 'L4_V512', 1024: 'L2_V1024', 2048: 'L4_V2048', 4096: 'L2_V4096'}


def fetch_spike(dst):
    # Spike results (3% sample + full runs of the dWeights cells): PASS/FAIL per (cell, variant, bitstream)
    dst.mkdir(parents=True, exist_ok=True)
    base = REMOTE.split(':', 1)[1].rsplit('/runs/', 1)[0]
    for f in SPIKE_FILES:
        subprocess.run(['rsync', '-a', 'coroni:%s/%s' % (base, f), str(dst / f.replace('/', '__'))], check=False)


def spike_map(dst):
    out = {}
    for p in sorted(dst.glob('*.json')):
        for r in json.loads(p.read_text()):
            ok = r.get('check') and str(r.get('bad')) == '0'
            out[(r['cell'], r['variant'], VLEN_TAG.get(r['vlen'], ''))] = 'PASS' if ok else 'FAIL'
    return out


def fetch(dst):
    dst.mkdir(parents=True, exist_ok=True)
    rules = ['--include=/results.csv']
    for t in SWEEP:
        rules += ['--include=/%s/' % t, '--include=/%s/*/' % t,
                  '--include=/%s/*/status.json' % t, '--include=/%s/*/result.txt' % t]
    subprocess.run(['rsync', '-a', '--delete', '--prune-empty-dirs'] + rules + ['--exclude=*', REMOTE, str(dst) + '/'], check=True)


def cell_names():
    # op/layout as the cell tables write them (dWeights_reduction_NCHW is a cell of its own: op dWeights, layout NCHW)
    names = {}
    for path in CELLS.glob('**/measurements.csv'):
        with path.open(newline='') as f:
            first = next(csv.DictReader(f))
        names[str(path.parent.relative_to(CELLS))] = (first['op'], first['layout'])
    return names


def rows(runs, spike):
    out, names = [], cell_names()
    for p in sorted(q for t in SWEEP for q in runs.glob(t + '/*/status.json')):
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
        out.append(dict(cell=t['cell'], layer='conv2_2', op=op, layout=layout, arch=t['bitstream'], variant=t['variant'], lmul=t.get('lmul', ''),
                        status=s['result'], cycles=num('total'), kernel_cycles=num('kernel'), padding_cycles=num('padding'),
                        compaction_cycles=num('compaction'), packing_cycles=num('packing') if op == 'dInput' else '',
                        total_with_packing_cycles=num('total_with_packing') if op == 'dInput' else '',
                        timing_scope=scope, bad=num('bad'), seconds=num('seconds_to_done'),
                        spike=spike.get((t['cell'], t['variant'], t['bitstream']), ''),
                        timeout_s=s.get('timeout_seconds', ''), batch=32, dataset=0, binary_md5=t['binary_md5'],
                        time=s.get('time', ''), evidence=str(p.parent.relative_to(ROOT))))
    out.sort(key=lambda r: (r['cell'], TAGS.index(r['arch']), r['variant']))
    return out


def update_cell(path, measured):
    with path.open(newline='') as f:
        reader = csv.DictReader(f); header = reader.fieldnames; old = list(reader)
    timing_fields = ('timing_scope', 'padding_cycles', 'kernel_cycles', 'compaction_cycles',
                     'packing_cycles', 'total_with_packing_cycles')
    is_dinput = old and old[0]['op'] == 'dInput'
    if is_dinput:
        header.extend(field for field in timing_fields if field not in header)
    order, template = [], {}
    for r in old:
        if r['variant'] not in template:
            order.append(r['variant'])
            template[r['variant']] = dict(r, fpga_status='NOT_RUN', arch='', cycles='')
            if is_dinput:
                template[r['variant']].update({field: '' for field in timing_fields})
    new = []
    for v in order:
        runs = sorted(measured.get(v, []), key=lambda m: TAGS.index(m['arch']))
        if not runs:
            new.append(template[v]); continue
        for m in runs:
            row = dict(template[v], fpga_status=m['status'], arch=m['arch'], cycles=m['cycles'])
            if is_dinput:
                row.update({field: m[field] for field in timing_fields})
            new.append(row)
    missing = set(measured) - set(template)
    assert not missing, '%s: board variants not in the cell table: %s' % (path, sorted(missing)[:5])
    with path.open('w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=header, lineterminator='\n'); w.writeheader(); w.writerows(new)
    return sum(1 for r in new if r['fpga_status'] != 'NOT_RUN')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--no-fetch', action='store_true', help='use the local copy only')
    a = ap.parse_args()
    runs = OUT / 'fpga/runs'
    if not a.no_fetch:
        fetch(runs); fetch_spike(OUT / 'spike')
    data = rows(runs, spike_map(OUT / 'spike'))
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

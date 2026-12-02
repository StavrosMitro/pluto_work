#!/usr/bin/env python3
"""Collect every FPGA board measurement of the MiniVGGNet layers into one tidy table.

    python3 tools/plots/collect_measurements.py      # -> results/plots/layer_comparison/measurements.csv
                                                     #    results/plots/layer_comparison/tiling_pairs.csv

One row per (kernel variant, architecture) board run. Columns:
  layer, op, arch, layout, algorithm, schedule, lmul, variant, factors, registers,
  batch, status, cycles, dataset, evidence
status: PASS | NUMERICAL_FAIL | TIMEOUT | TRAP | INCOMPLETE  (SKIP rows are dropped)
batch : images per timed call (conv1_2/conv2_2 forward was measured per image, N=1; the rest N=32)
Repeated runs of the same kernel are reduced to their median.
Only board (FPGA) data; Spike-only studies are not included.
"""
import csv, json, re, statistics, sys
from collections import defaultdict
from pathlib import Path

W = Path(__file__).resolve().parent
while not (W / '.workspace-root').exists():
    if W == W.parent:
        sys.exit('workspace root (.workspace-root) not found')
    W = W.parent
OUT = W / 'results/plots/layer_comparison'
ARCH_ORDER = ['L2_V256', 'L4_V512', 'L2_V1024', 'L4_V2048', 'L2_V4096', 'L4_V4096', 'L4_V8192']
LAY = {'nchw': 'NCHW', 'flat': 'FLAT', 'nhwc': 'NHWC', 'NCHW': 'NCHW', 'NHWC': 'NHWC', 'NC': 'NC'}
CHANNELS = {'conv1_2': 32, 'conv2_2': 64}
rows = []


def status_of(s):
    s = (s or '').upper()
    return {'FAIL': 'NUMERICAL_FAIL', 'NUMERICAL_FAIL': 'NUMERICAL_FAIL', 'PASS': 'PASS', 'TIMEOUT': 'TIMEOUT',
            'TRAP': 'TRAP'}.get(s, 'INCOMPLETE')


def lmul_of(name):
    m = re.search(r'(?:^|_)m(\d)(?:_|$)', name)
    return int(m.group(1)) if m else ''


def add(layer, op, arch, layout, algorithm, variant, status, cycles, dataset, evidence, *, schedule='', lmul='',
        factors=None, registers='', batch=32):
    if arch not in ARCH_ORDER:
        return
    cyc = int(float(cycles)) if cycles not in (None, '', 'None', '0', 0) else ''
    if status in ('PASS', 'NUMERICAL_FAIL') and cyc == '':
        status = 'INCOMPLETE'
    rows.append(dict(layer=layer, op=op, arch=arch, layout=layout, algorithm=algorithm, schedule=schedule,
                     lmul=lmul if lmul != '' else lmul_of(variant), variant=variant,
                     factors=json.dumps(factors or {}, sort_keys=True), registers=registers, batch=batch,
                     status=status, cycles=cyc, dataset=dataset, evidence=str(evidence)))


def read(rel):
    return list(csv.DictReader(open(W / rel)))


# 1. conv1_2 / conv2_2 forward, per image (N=1): 200/100-kernel unroll suites, NCHW / FLAT / NCHWc
rel = 'results/pluto_unroll_flow/conv/fpga/results/latest_kernel_measurements.csv'
for r in read(rel):
    if r['result'] == 'SKIP':
        continue
    fam = r['family']
    if fam == 'nchwc':
        b = int(re.search(r'_B(\d+)', r['variant']).group(1))
        layout = 'NHWC' if b == CHANNELS[r['layer']] else 'NCHWc'
        fac = {'B': b}
    else:
        layout, fac = LAY[fam], {}
    fac.update({k: int(v) for k, v in re.findall(r'(?<=_)([a-z]+)(\d+)(?=_)', '_' + r['kernel'] + '_')
                if k not in ('m', 'conv', 'B')})
    pq = re.search(r'_p(\d+)q(\d+)_', r['kernel'])
    if pq:
        fac.update(p=int(pq.group(1)), q=int(pq.group(2)))
    vals = [int(x) for x in (r['cycles_data0'], r['cycles_data1']) if x not in ('', '0')]
    add(r['layer'], 'fwd', r['bitstream'], layout, 'direct', r['kernel'], status_of(r['result']),
        vals[0] if vals else '', 'fwd_unroll_suite', rel, schedule=r['kernel'].rsplit('_', 1)[1], factors=fac,
        batch=1)
rel = 'results/pluto_unroll_flow/conv/fpga/results/kernel_timeouts.csv'
for r in read(rel):
    fam, layer = r['binary'].split('_')[0], '_'.join(r['binary'].split('_')[1:3])
    add(layer, 'fwd', r['bitstream'], LAY[fam], 'direct', r['kernel'], 'TIMEOUT', '', 'fwd_unroll_suite', rel,
        schedule=r['kernel'].rsplit('_', 1)[1], batch=1)

# 2. conv1_2 / conv2_2 dInput N=32 exhaustive (totals include pad / compaction)
rel = 'results/patched_pluto_flow/conv/fpga/dinput_n32_exhaustive/measurements_total.csv'
for r in read(rel):
    add(r['layer'], 'dIn', r['tag'], LAY[r['layout']], r.get('implementation') or 'direct', r['name'],
        status_of(r['status']), r['cycles'], 'dinput_n32_exhaustive', r['metadata'],
        schedule=r['name'].rsplit('_', 1)[1], lmul=int(r['lmul']),
        factors={k: int(r[k]) for k in ('Un', 'Uc', 'Uh', 'Uw') if r[k]}, registers=r['registers'])

# 3. conv1_2 / conv2_2 dWeights N=32 exhaustive (direct sl / sl_pipe / ld, im2col+GEMM)
rel = 'results/patched_pluto_flow/conv/fpga/dweights_n32_exhaustive/measurements_total.csv'
for r in read(rel):
    add(r['layer'], 'dW', r['tag'], LAY[r['layout']], r['implementation'], r['name'], status_of(r['status']),
        r['cycles'], 'dweights_n32_exhaustive', r['metadata'], schedule=r['schedule'], lmul=int(r['lmul']),
        factors={k: int(r[k]) for k in ('Uk', 'Uc', 'Ur', 'Us') if r[k]}, registers=r['registers'])

# 4. conv1_1 / conv2_1 (TileMind tile sizes + register unrolls), N=32, all layouts and passes.
#    Board runs: group_sweep (4 kernels/image) -> single_sweep -> next_stages; the latest run wins.
FC = W / 'conv/flat_compaction_exploration'
latest = {}
def tm_runs():
    for f in sorted(FC.glob('group_sweep/*/board_run/status.json')):
        yield 0, f, json.loads(f.read_text())
    for f in sorted(FC.glob('single_sweep/*/board_run/status.json')):
        yield 1, f, json.loads(f.read_text())
    for f in sorted(FC.glob('next_stages/id*/FINAL.json')):
        d = json.loads(f.read_text())
        yield 2, f, dict(source_rows=[d['row']], result=d['result'], values=d.get('values', []))
for prio, f, d in tm_runs():
    vals = {int(v[1]): v for v in d.get('values') or []}
    for i, row in enumerate(d.get('source_rows', [])):
        v = vals.get(i)
        if v:
            st = 'PASS' if int(v[4]) == 0 else 'NUMERICAL_FAIL'
            cyc = v[2]
        else:
            st = 'TIMEOUT' if d.get('result') == 'TIMEOUT' else 'INCOMPLETE'
            cyc = ''
        key = (row['case'], row['bitstream'], row['variant'])
        old = latest.get(key)
        # a later stage overrides; a completed run is never replaced by a later failure to complete
        if old is None or prio >= old[0] and not (old[2] in ('PASS', 'NUMERICAL_FAIL') and st not in ('PASS', 'NUMERICAL_FAIL')):
            latest[key] = (prio, row, st, cyc, f.relative_to(W))
for (case, arch, variant), (prio, row, st, cyc, ev) in latest.items():
    layer, lay, op = re.match(r'(conv\d_\d)_(nchw|flat|nhwc)_(fwd|dinput|dweights)', case).groups()
    op = {'fwd': 'fwd', 'dinput': 'dIn', 'dweights': 'dW'}[op]
    fac = {k: int(n) for k, n in re.findall(r'_(u[a-z]+)(\d+)', variant)}
    add(layer, op, arch, LAY[lay], 'direct', variant, st, cyc, 'tilemind_conv1_1_conv2_1', ev,
        schedule=variant.rsplit('_', 1)[1], lmul=int(row['lmul']), factors=fac,
        registers=row.get('registers_reserved', ''))

# 5. NCHW dWeights implementations for all four conv layers (median of repeats)
DW = 'conv/tilemind_flow/minivggnet/_shared/dweights'
def med_runs(rel, key, *, impl_of, variant_of):
    groups = defaultdict(list)
    for r in read(rel):
        groups[key(r)].append(r)
    for k, rs in groups.items():
        done = [int(r['cycles']) for r in rs if r['result'] in ('PASS', 'NUMERICAL_FAIL') and r['cycles']]
        st = 'PASS' if any(r['result'] == 'PASS' for r in rs) else status_of(rs[-1]['result'])
        r = rs[0]
        add(r['layer'], 'dW', r['bitstream'], 'NCHW', impl_of(r), variant_of(r), st,
            int(statistics.median(done)) if done else '', 'conv_dw_implementations', rel, lmul=int(r['lmul']),
            factors={'rows': int(r['rows']), 'strips': int(r['strips'])}, schedule='')
retry = {(r['layer'], r['bitstream'], r['lmul'], r['rows'], r['strips']): r
         for r in read(f'{DW}/direct_gather/fpga_single_sweep/retry20/board_runs/measurements.csv')}
rel = f'{DW}/direct_gather/fpga_single_sweep/board_runs/measurements.csv'
for r in read(rel):
    rr = retry.get((r['layer'], r['bitstream'], r['lmul'], r['rows'], r['strips']))
    if r['result'] == 'TIMEOUT' and rr and rr['result'] != 'TIMEOUT':
        r = dict(r, result=rr['result'], cycles=rr['cycles'])
    add(r['layer'], 'dW', r['bitstream'], 'NCHW', 'direct_gather', f"m{r['lmul']}_rows{r['rows']}_strips{r['strips']}",
        status_of(r['result']), r['cycles'], 'conv_dw_implementations', rel, lmul=int(r['lmul']),
        factors={'rows': int(r['rows']), 'strips': int(r['strips'])})
for sub, impl in (('gather_comparison', None), ('packed_tiled', 'packed_tiled'),
                  ('packed_full_batch', 'packed_full_batch')):
    rel = f'{DW}/{sub}/fpga_single_sweep/board_runs/measurements.csv'
    med_runs(rel, lambda r: (r['layer'], r['bitstream'], r['lmul'], r['rows'], r['strips'], r['implementation']),
             impl_of=(lambda r: r['implementation']) if impl is None else (lambda r, i=impl: i),
             variant_of=lambda r: f"{r['implementation']}_m{r['lmul']}_rows{r['rows']}")

# 6. FC1 / FC2: forward, dWeights, update (vector_aware / cache_first policies), dInput (+ReLU5) of FC1
rel = 'fc/tilemind_flow/minivggnet/fpga_single_sweep/board_runs/measurements.csv'
binm = {b['task_id']: b for b in read('fc/tilemind_flow/minivggnet/fpga_single_sweep/binaries.csv')}
for r in read(rel):
    b = binm[r['task_id']]
    op = {'fwd': 'fwd', 'dweights': 'dW', 'update': 'update'}[r['operation']]
    var = b['entry'].replace(f"{r['layer']}_{r['operation']}_", '')
    if op == 'update':
        var = f"{r['policy']}_m{b['lmul']}"
    add(r['layer'], op, r['bitstream'], 'NC', r['policy'] or 'pluto_tiled', var, status_of(r['result']), r['cycles'],
        'fc_single_sweep', rel, schedule='' if op == 'update' else var.rsplit('_', 1)[1], lmul=int(b['lmul']),
        factors={k: int(n) for k, n in re.findall(r'_(u[a-z]+)(\d+)', '_' + var)})
rel = 'results/tilemind_flow/fc/fc1_dinput_relu_fpga/measurements.csv'
for r in read(rel):
    add('fc1', 'dIn', r['bitstream'], {'nontransposed': 'W non-transposed', 'transposed': 'W transposed'}[r['layout']],
        'simple' if r['kernel'] == 'simple' else 'pluto_tiled', r['kernel'], status_of(r['result']), r['cycles'],
        'fc1_dinput_relu', rel, schedule=r['kernel'].rsplit('_', 1)[-1] if '_' in r['kernel'] else '',
        factors={k: int(n) for k, n in re.findall(r'_(u[a-z]+)(\d+)', '_' + r['kernel'])})

# 7. MaxPool forward / backward (simple + unrolled), incl. fused layout conversion
POOL_LAY = {'NCHW': 'NCHW', 'NHWC': 'NHWC', 'NCHW_to_NHWC': 'NCHW→NHWC', 'NHWC_to_NCHW': 'NHWC→NCHW'}
for rel, op in (('experiments/tilemind_flow/operators/maxpool_forward_20261117/board_grouped/measurements.csv', 'fwd'),
                ('experiments/tilemind_flow/operators/maxpool_forward_20261117/board_simple/measurements.csv', 'fwd'),
                ('experiments/tilemind_flow/operators/maxpool_backward_20261118/board_runs/measurements.csv', 'bwd')):
    for r in read(rel):
        m = re.match(r'(pool\d)_(NCHW_to_NHWC|NHWC_to_NCHW|NCHW|NHWC)(_backward)?$', r['layer'])
        fac = json.loads(r['factors'] or '{}')
        var = r['kind'] if r['kind'] == 'simple' else f"m{r['lmul']}_" + '_'.join(f'{k}{v}' for k, v in sorted(fac.items()))
        add(m.group(1), op, r['bitstream'], POOL_LAY[m.group(2)], r['kind'], var, status_of(r['result']), r['cycles'],
            'maxpool_' + op, rel, lmul=int(r['lmul']), factors=fac)

# 8. BatchNorm NCHW / NC (seed-aligned operators, simple + unrolled; bit-exact check -> NUMERICAL_FAIL = rounding)
rel = 'experiments/tilemind_flow/operators/bn_seed_alignment_20261118/board_runs/measurements.csv'
for r in read(rel):
    m = re.match(r'(bn1_bn2|bn3_bn4|bn5)_(NCHW|NC)_(training_forward|forward|backward_full)', r['layer'])
    fac = json.loads(r['factors'] or '{}')
    var = r['kind'] if r['kind'] == 'simple' else f"m{r['lmul']}_" + '_'.join(f'{k}{v}' for k, v in sorted(fac.items()))
    add(m.group(1), 'bwd' if 'backward' in m.group(3) else 'fwd', r['bitstream'], m.group(2), r['kind'], var,
        status_of(r['result']), r['cycles'], 'bn_seed_alignment', rel, lmul=int(r['lmul']), factors=fac)
#    Older register sweep (2026-11-17): the only NHWC BatchNorm, softmax+CE; simple kernels only
rel = 'experiments/tilemind_flow/operators/fpga_register_sweep_20261117/board_simple/measurements.csv'
for r in read(rel):
    m = re.match(r'(bn1|bn3|bn5)_(NCHW|NHWC|NC)_(training|backward_full)$', r['layer'])
    if m:
        layer = {'bn1': 'bn1_bn2', 'bn3': 'bn3_bn4', 'bn5': 'bn5'}[m.group(1)]
        add(layer, 'fwd' if m.group(3) == 'training' else 'bwd', r['bitstream'], m.group(2), 'simple (11-17)',
            'simple (11-17)', status_of(r['result']), r['cycles'], 'register_sweep_20261117', rel, lmul=1)
    m = re.match(r'softmax_original_(forward|backward)$', r['layer'])
    if m:
        add('softmax', 'fwd' if m.group(1) == 'forward' else 'bwd', r['bitstream'], 'NC', 'original', 'original',
            status_of(r['result']), r['cycles'], 'register_sweep_20261117', rel, lmul=1)

#    Hand-written softmax + cross-entropy loss (2026-11-17), the kernel used by the end-to-end network
rel = 'experiments/tilemind_flow/operators/softmax_manual_20261117/board_measurement_b4550c07/measurements.csv'
for r in read(rel):
    add('softmax', 'fwd', r['bitstream'], 'NC', 'manual (softmax+CE)', 'manual', status_of(r['result']), r['cycles'],
        'softmax_manual_20261117', rel, lmul=1)

OUT.mkdir(parents=True, exist_ok=True)
rows.sort(key=lambda r: (r['layer'], r['op'], ARCH_ORDER.index(r['arch']), r['layout'], r['algorithm'], r['variant']))
with open(OUT / 'measurements.csv', 'w', newline='') as f:
    w = csv.DictWriter(f, fieldnames=list(rows[0]))
    w.writeheader()
    w.writerows(rows)

# Tiled vs untiled pairs (same unroll, cache-tile loops removed), experiments/untiled_comparison_20261118
pairs = []
rel = 'experiments/untiled_comparison_20261118/comparisons.csv'
_sel = {x['comparison_id']: x for x in json.loads((W / 'experiments/untiled_comparison_20261118/SELECTION.json').read_text())}
_leg = {x['comparison_id']: x for x in json.loads((W / 'experiments/untiled_comparison_20261118/LEGACY_PLAN.json').read_text())}
for r in read(rel):
    case = r['case']
    cid = int(r['comparison_id']) if r['comparison_id'] not in ('', None) else None
    srow = (_sel.get(cid) or {}).get('row') or (_leg.get(cid) or {}).get('row') or {}
    unroll = srow.get('variant') or srow.get('kernel') or ''
    if not unroll:
        fac = r['factors'].strip('{}').replace("'", '').replace(': ', '').replace(', ', ' ')
        unroll = f"m{r['lmul']}" + (f' {fac}' if fac else '') if r['family'] != 'existing_matched_gather' else \
            Path(r['source']).parent.name
    if r['family'] in ('update', 'dweights_update'):
        continue
    m = (re.match(r'(conv\d_\d)_(nchw|flat|nhwc)_(fwd|dinput|dweights)(?:_gather)?$', case)
         or re.match(r'(pool\d)_(NCHW_to_NHWC|NHWC_to_NCHW|NCHW|NHWC)(_backward)?$', case)
         or re.match(r'(bn1_bn2|bn3_bn4|bn5)_(NCHW|NC)_(training_forward|forward|backward_full)$', case)
         or re.match(r'(fc\d)_(fwd|dweights)()$', case))
    if not m:
        continue
    layer, a, b = m.groups()
    if layer.startswith('conv'):
        layout, op = LAY[a], {'fwd': 'fwd', 'dinput': 'dIn', 'dweights': 'dW'}[b]
    elif layer.startswith('pool'):
        layout, op = POOL_LAY[a], 'bwd' if b else 'fwd'
    elif layer.startswith('bn'):
        layout, op = a, 'bwd' if 'backward' in b else 'fwd'
    else:
        layout, op = 'NC', {'fwd': 'fwd', 'dweights': 'dW'}[a]
    pairs.append(dict(layer=layer, op=op, arch=r['architecture'], layout=layout, family=r['family'], case=case,
                      algorithm='gather' if r['family'] == 'existing_matched_gather' else 'direct',
                      already_untiled=r['already_untiled'], unroll=unroll,
                      lmul=r['lmul'], factors=r['factors'], tiled_cycles=r['tiled_cycles'],
                      untiled_cycles=r['untiled_cycles'], tiled_status=status_of(r['tiled_result']),
                      untiled_status=status_of(r['untiled_result']), source=r['source']))
with open(OUT / 'tiling_pairs.csv', 'w', newline='') as f:
    w = csv.DictWriter(f, fieldnames=list(pairs[0]))
    w.writeheader()
    w.writerows(pairs)

from collections import Counter
print(f'{len(rows)} measurements -> {OUT / "measurements.csv"}; {len(pairs)} tiled/untiled pairs')
for k, v in sorted(Counter((r['layer'], r['op']) for r in rows).items()):
    st = Counter(r['status'] for r in rows if (r['layer'], r['op']) == k)
    print(f'  {k[0]:8s} {k[1]:6s} {v:5d}  ' + ' '.join(f'{s}={n}' for s, n in sorted(st.items())))

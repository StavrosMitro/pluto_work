#!/usr/bin/env python3
"""DRAFT kernel selection for the end-to-end MiniVGGNet (batch 32), from measured board data.

Plan: todo/e2e_minivggnet.md (step 1). Writes CSV to stdout:
    python3 networks/minivggnet_e2e/select_draft.py > networks/minivggnet_e2e/selection_draft.csv

Rule: per (slot, layout, bitstream) take the fastest candidate whose board run COMPLETED
(PASS or numerical FAIL); TIMEOUT / TRAP / INCOMPLETE / never-run are not eligible.
Untiled replaces tiled only if it is faster by more than 1 % (single runs).
NCHW version: slot layout = fastest of NCHW-classic and FLAT (totals incl. pad/compaction).
im2col+GEMM is not a Pluto tiling+unroll candidate and is excluded.
For a numerical-FAIL pick the fastest PASS alternative is reported too.
"""
import csv, json, sys
from pathlib import Path

W = Path(__file__).resolve().parent
while not (W / '.workspace-root').exists():
    if W == W.parent:
        sys.exit('workspace root (.workspace-root) not found')
    W = W.parent
ARCHS = ('L2_V1024', 'L4_V2048')
OK = {'PASS', 'NUMERICAL_FAIL', 'FAIL'}
cands = []  # dict(slot, layout, arch, cycles, status, kernel, source, origin, tiled)


def add(slot, layout, arch, cycles, status, kernel, source, origin, tiled=True):
    if arch not in ARCHS or cycles in (None, '', 'None'):
        return
    if status not in OK:
        return
    cands.append(dict(slot=slot, layout=layout, arch=arch, cycles=int(float(cycles)),
                      status=status, kernel=kernel, source=str(source), origin=origin, tiled=tiled))


# 1. untiled_comparison SELECTION (best tiled per case) + COMPARISONS (untiled twin)
sel = json.loads((W / 'experiments/untiled_comparison_20261118/SELECTION.json').read_text())
cmp_ = json.loads((W / 'experiments/untiled_comparison_20261118/COMPARISONS.json').read_text())
CASEMAP = {
    'conv1_1_nchw_fwd': ('conv1_1.fwd', 'NCHW'), 'conv1_1_flat_fwd': ('conv1_1.fwd', 'FLAT'),
    'conv1_1_nhwc_fwd': ('conv1_1.fwd', 'NHWC'),
    'conv1_1_nchw_dweights': ('conv1_1.dW', 'NCHW'), 'conv1_1_flat_dweights': ('conv1_1.dW', 'FLAT'),
    'conv1_1_nhwc_dweights': ('conv1_1.dW', 'NHWC'),
    'conv2_1_nchw_fwd': ('conv2_1.fwd', 'NCHW'), 'conv2_1_flat_fwd': ('conv2_1.fwd', 'FLAT'),
    'conv2_1_nhwc_fwd': ('conv2_1.fwd', 'NHWC'),
    'conv2_1_nchw_dinput': ('conv2_1.dIn', 'NCHW'), 'conv2_1_flat_dinput': ('conv2_1.dIn', 'FLAT'),
    'conv2_1_nhwc_dinput': ('conv2_1.dIn', 'NHWC'),
    'conv2_1_nchw_dweights': ('conv2_1.dW', 'NCHW'), 'conv2_1_flat_dweights': ('conv2_1.dW', 'FLAT'),
    'conv2_1_nhwc_dweights': ('conv2_1.dW', 'NHWC'),
    'pool1_NCHW': ('pool1.fwd', 'NCHW'), 'pool1_NHWC': ('pool1.fwd', 'NHWC'),
    'pool1_NCHW_to_NHWC': ('pool1.fwd', 'NCHW->NHWC'),
    'pool1_NCHW_backward': ('pool1.bwd', 'NCHW'), 'pool1_NHWC_backward': ('pool1.bwd', 'NHWC'),
    'pool1_NHWC_to_NCHW_backward': ('pool1.bwd', 'NHWC->NCHW'),
    'pool2_NCHW': ('pool2.fwd', 'NCHW'), 'pool2_NHWC': ('pool2.fwd', 'NHWC'),
    'pool2_NCHW_backward': ('pool2.bwd', 'NCHW'), 'pool2_NHWC_backward': ('pool2.bwd', 'NHWC'),
    'bn1_bn2_NCHW_training_forward': ('bn1,bn2.fwd', 'NCHW'), 'bn3_bn4_NCHW_training_forward': ('bn3,bn4.fwd', 'NCHW'),
    'bn1_bn2_NCHW_backward_full': ('bn1,bn2.bwd', 'NCHW'), 'bn3_bn4_NCHW_backward_full': ('bn3,bn4.bwd', 'NCHW'),
    'bn5_NC_forward': ('bn5.fwd', 'NC'), 'bn5_NC_backward_full': ('bn5.bwd', 'NC'),
    'fc1_fwd': ('fc1.fwd', 'NC'), 'fc1_dweights': ('fc1.dW', 'NC'),
    'fc2_fwd': ('fc2.fwd', 'NC'), 'fc2_dweights': ('fc2.dW', 'NC'),
}
for x in sel:
    case = x['case']
    if x['family'] == 'conv_dw':  # NCHW dW implementations: direct_gather / packed_*
        lay = case.split('_nchw_dweights_')[0]
        impl = case.split('_nchw_dweights_')[1]
        if impl == 'direct':
            continue  # duplicate of direct_gather_tiled
        add(f'{lay}.dW', 'NCHW', x['architecture'], x['cycles'], x['status'],
            f'{impl}:' + Path(x['source']).parent.name, x['source'], 'conv_dw ' + impl,
            tiled='untiled' not in impl)
        continue
    if case not in CASEMAP:
        continue
    slot, lay = CASEMAP[case]
    name = Path(x['source']).parent.name if x['source'].endswith(('rvv.c', 'kernel.c')) else Path(x['source']).stem
    add(slot, lay, x['architecture'], x['cycles'], x['status'], name, x['source'], 'SELECTION(best tiled)')
for c in cmp_:
    case = c['case']
    if case in CASEMAP and c.get('untiled_cycles') and not c.get('already_untiled'):
        slot, lay = CASEMAP[case]
        add(slot, lay, c['architecture'], c['untiled_cycles'], c['untiled_result'],
            'untiled(same unroll)', c['source'], 'untiled_comparison', tiled=False)

# 2. conv1_2 / conv2_2 dInput and dW exhaustive (totals incl. pad/compaction); numerical FAIL eligible
for kind, f in (('dIn', 'results/patched_pluto_flow/conv/fpga/dinput_n32_exhaustive/measurements_total.csv'),
                ('dW', 'results/patched_pluto_flow/conv/fpga/dweights_n32_exhaustive/measurements_total.csv')):
    for r in csv.DictReader(open(W / f)):
        if r.get('implementation', 'direct') not in ('', 'direct'):
            continue  # im2col excluded
        lay = {'flat': 'FLAT', 'nchw': 'NCHW', 'nhwc': 'NHWC'}[r['layout']]
        add(f"{r['layer']}.{kind}", lay, r['tag'], r['cycles'], r['status'], r['name'], r['metadata'],
            f'{kind}_n32_exhaustive')

# 3. untiled N=32 twins of conv1_2/conv2_2 legacy winners.
#    Forward twins with no source change ("changes": []) are the per-image winner in an N=32
#    harness: same code, one call, measured directly -> canonical forward candidate (tiled=True).
legacy_plan = {x['comparison_id']: x for x in
               json.loads((W / 'experiments/untiled_comparison_20261118/LEGACY_PLAN.json').read_text())}
fwd_twins = set()
for c in cmp_:
    lp = legacy_plan.get(c.get('comparison_id'))
    if not lp or not c['case'].endswith('_fwd') or lp.get('changes') or not c.get('untiled_cycles'):
        continue
    layer = '_'.join(c['case'].split('_')[:2])
    lay = {'flat': 'FLAT', 'nchw': 'NCHW', 'nhwc': 'NHWC'}[c['case'].split('_')[2]]
    variant = lp['row']['variant']
    fwd_twins.add((layer, lay, c['architecture'], variant))
    add(f'{layer}.fwd', lay, c['architecture'], c['untiled_cycles'], c['untiled_result'],
        f'{variant} (N32)', c['source'], 'untiled_comparison legacy N32, identical code')
for c in cmp_:  # dInput / dW twins (tiled cache loop removed): genuinely untiled
    if c['case'].endswith('_fwd') and c.get('comparison_id') in legacy_plan:
        continue  # handled above
    if c['family'] != 'legacy_conv' and not c['case'].startswith(('conv1_2_', 'conv2_2_')):
        continue
    case = c['case'].replace('_untiled', '')
    parts = case.split('_')
    layer = parts[0] + '_' + parts[1]
    lay = {'flat': 'FLAT', 'nchw': 'NCHW', 'nhwc': 'NHWC'}.get(parts[2])
    op = {'fwd': 'fwd', 'dinput': 'dIn', 'dweights': 'dW'}.get(parts[3])
    if not lay or not op:
        continue
    if c.get('untiled_cycles'):
        add(f'{layer}.{op}', lay, c['architecture'], c['untiled_cycles'], c['untiled_result'],
            'untiled N32 of legacy winner', c['source'], 'untiled_comparison', tiled=False)

# 4. conv1_2 / conv2_2 forward: per-image totals inside vggnet_fwd network x 32
#    (only where no measured N=32 twin of the same kernel exists)
for r in csv.DictReader(open(W / 'results/pluto_unroll_flow/conv/vggnet_fwd/results/network_fwd.csv')):
    lay = {'flat': 'FLAT', 'nchw': 'NCHW', 'nhwc': 'NHWC'}[r['layout']]
    if (r['layer'], lay, r['bitstream'], r['kernel']) in fwd_twins:
        continue
    status = 'PASS' if r['verify'] == 'PASS' else 'NUMERICAL_FAIL'
    add(f"{r['layer']}.fwd", lay, r['bitstream'], 32 * int(r['network_total_median']), status,
        r['kernel'] + ' (N=1 x32)', 'results/pluto_unroll_flow/conv/vggnet_fwd/results/network_fwd.csv', 'vggnet_fwd per-image x32')

# 5. FC1 dInput (+ReLU5 backward), non-transposed only
for r in csv.DictReader(open(W / 'results/tilemind_flow/fc/fc1_dinput_relu_fpga/measurements.csv')):
    if r['layout'] == 'nontransposed':
        add('fc1.dIn', 'NC', r['bitstream'], r['cycles'], r['result'], r['kernel'],
            'fc/tilemind_flow/minivggnet/history/fc1/dinput_relu/nontransposed', 'fc1_dinput_relu_fpga')

# 6. BN NHWC: only the 2026-11-17 register sweep (simple); backward timed out
for r in csv.DictReader(open(W / 'experiments/tilemind_flow/operators/fpga_register_sweep_20261117/board_simple/measurements.csv')):
    m = {'bn1_NHWC_training': 'bn1,bn2.fwd', 'bn3_NHWC_training': 'bn3,bn4.fwd',
         'bn1_NHWC_backward_full': 'bn1,bn2.bwd', 'bn3_NHWC_backward_full': 'bn3,bn4.bwd'}.get(r['layer'])
    if m:
        add(m, 'NHWC', r['bitstream'], r['cycles'], r['result'], 'simple(v%s_m1)' % r['bitstream'][-4:],
            'operators/tilemind_flow/minivggnet/history/register_sweep_20261117/' + r['layer'], 'register_sweep simple')

# 7. softmax + CE (handwritten simple.c), FPGA_RESULTS of softmax_manual_20261117
for arch, cyc in (('L2_V1024', 694820), ('L4_V2048', 650932)):
    add('softmax_ce', 'NC', arch, cyc, 'PASS', 'simple.c', 'operators/handwritten/minivggnet/softmax/fwd/NC/rvv/manual.c', 'softmax_manual')


def pick(xs):
    tiled = [c for c in xs if c['tiled']]
    bt = min(tiled, key=lambda c: c['cycles']) if tiled else None
    bu = min([c for c in xs if not c['tiled']], key=lambda c: c['cycles'], default=None)
    if bt and bu and bu['cycles'] < 0.99 * bt['cycles']:
        return bu, bt
    return (bt or bu), None


def best(slot, layouts, arch):
    xs = [c for c in cands if c['slot'] == slot and c['layout'] in layouts and c['arch'] == arch]
    if not xs:
        return None
    c, alt = pick(xs)
    passing = [x for x in xs if x['status'] == 'PASS']
    pass_alt = pick(passing)[0] if c['status'] != 'PASS' and passing else None
    return c, alt, pass_alt


SLOTS = ['conv1_1.fwd', 'bn1,bn2.fwd', 'conv1_2.fwd', 'pool1.fwd', 'conv2_1.fwd', 'bn3,bn4.fwd', 'conv2_2.fwd',
         'pool2.fwd', 'fc1.fwd', 'bn5.fwd', 'fc2.fwd', 'softmax_ce',
         'fc2.dW', 'fc2.dIn', 'bn5.bwd', 'fc1.dIn', 'fc1.dW', 'pool2.bwd', 'bn3,bn4.bwd', 'conv2_2.dIn',
         'conv2_2.dW', 'conv2_1.dIn', 'conv2_1.dW', 'pool1.bwd', 'bn1,bn2.bwd', 'conv1_2.dIn', 'conv1_2.dW',
         'conv1_1.dW']
VERS = {
    'NCHW': lambda s: ['NCHW', 'FLAT'] if s.startswith('conv') else ['NCHW', 'NC'],
    'NHWC': lambda s: ['NHWC', 'NC'],
    'MIX': lambda s: (['NCHW->NHWC'] if s == 'pool1.fwd' else ['NHWC->NCHW'] if s == 'pool1.bwd' else
                      (['NCHW', 'FLAT'] if s.startswith('conv') else ['NCHW']) if s.split('.')[0] in
                      ('conv1_1', 'conv1_2', 'bn1,bn2') else ['NHWC', 'NC']),
}
out = []
for arch in ARCHS:
    for ver, lays in VERS.items():
        for s in SLOTS:
            b = best(s, lays(s), arch)
            if b is None:
                out.append((arch, ver, s, '-', 'MISSING', '', '', '', '', '', ''))
                continue
            c, alt, pa = b
            out.append((arch, ver, s, c['layout'], c['kernel'], round(c['cycles'] / 1e6, 2), c['status'],
                        'tiled' if c['tiled'] else 'untiled', c['source'],
                        f"{alt['kernel']} {alt['cycles']/1e6:.2f}M" if alt else '',
                        f"{pa['layout']} {pa['kernel']} {pa['cycles']/1e6:.2f}M" if pa else ''))
w = csv.writer(sys.stdout)
w.writerow(['arch', 'version', 'slot', 'layout', 'kernel', 'Mcycles', 'board', 'tiling', 'source',
            'tiled_alternative', 'pass_alternative'])
w.writerows(out)

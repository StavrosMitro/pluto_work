#!/usr/bin/env python3
"""Kernel selection for the end-to-end MiniVGGNet (batch 32), from measured board data.

Plan: todo/e2e_minivggnet.md (step 1). Writes selection.json (+ selection.csv) next to this file:
    python3 networks/minivggnet_e2e/select_kernels.py
Every pick is resolved to a real source file with sha256; if one cannot be found the next best
measured candidate of the same slot is taken and `fallback_reason` records why.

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


def add(slot, layout, arch, cycles, status, kernel, source, origin, tiled=True, rec_sha=None, extra=None):
    if arch not in ARCHS or cycles in (None, '', 'None'):
        return
    if status not in OK:
        return
    cands.append(dict(slot=slot, layout=layout, arch=arch, cycles=int(float(cycles)),
                      status=status, kernel=kernel, source=str(source), origin=origin, tiled=tiled, rec_sha=rec_sha,
                      extra=extra or {}))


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
            tiled='untiled' not in impl, rec_sha=(x.get('row') or {}).get('rvv_sha256'))
        continue
    if case not in CASEMAP:
        continue
    slot, lay = CASEMAP[case]
    name = Path(x['source']).parent.name if x['source'].endswith(('rvv.c', 'kernel.c')) else Path(x['source']).stem
    add(slot, lay, x['architecture'], x['cycles'], x['status'], name, x['source'], 'SELECTION(best tiled)',
        rec_sha=(x.get('row') or {}).get('rvv_sha256') or (x.get('row') or {}).get('source_sha256'))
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
            f'{kind}_n32_exhaustive', extra=dict(suite=f"{'dinput' if kind == 'dIn' else 'dweights'}_n32_exhaustive",
                                                 group=r['group'], layer=r['layer'], layout=lay, op=kind))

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




# ---------------------------------------------------------------- source resolution
import hashlib, subprocess, re, glob, os

SCR = Path(os.environ.get('E2E_SCRATCH', '/tmp/e2e_select_scratch'))
OBJDUMP = Path.home() / 'ara/install/riscv-llvm/bin/llvm-objdump'
_images = {}


def sha(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()


def images(suite):
    if suite not in _images:
        d = json.loads(next(p for p in (W / f'experiments/{flow}/fpga/{suite}/images.json' for flow in ('patched_pluto_flow', 'pluto_unroll_flow')) if p.is_file()).read_text())
        _images[suite] = {(x['group'], x['name']): x for x in (d if isinstance(d, list) else d.get('images', d))}
    return _images[suite]


def text_of(obj):
    out = subprocess.run([str(OBJDUMP), '-d', '-r', '--no-show-raw-insn', str(obj)], capture_output=True, text=True).stdout
    return [re.sub(r'^\s*[0-9a-f]+:\s*', '', l) for l in out.splitlines() if re.match(r'^\s*[0-9a-f]+:', l)]


def rebuild_matches(img, src, ref_obj):
    SCR.mkdir(parents=True, exist_ok=True)
    o = SCR / (hashlib.md5(str(src).encode()).hexdigest() + '.o')
    r = subprocess.run([img['compiler']] + img['flags'] + ['-c', str(src), '-o', str(o)], capture_output=True, text=True)
    return r.returncode == 0 and text_of(o) == text_of(ref_obj)


def conv_candidates(layer, op, layout, name):
    op_dir = {'dIn': 'dInput', 'dW': 'dWeights', 'fwd': 'fwd'}[op]
    out = []
    for flow in ('tilemind_flow', 'patched_pluto_flow', 'pluto_unroll_flow'):
        base = W / 'conv' / flow / 'minivggnet' / layer / op_dir / layout
        for f in ('rvv.c', 'kernel.c'):
            out += [Path(p) for p in glob.glob(f'{base}/**/{name}/{f}', recursive=True)]
            out += [Path(p) for p in glob.glob(f'{base}/**/{name}.c', recursive=True)]
    return sorted(set(out))


def resolve(c):
    """-> dict(file, sha256, proof) or (None, reason)."""
    src, k, o = c['source'], c['kernel'], c['origin']
    p = W / src
    if src.endswith('.c') and p.is_file():
        s = sha(p)
        if c.get('rec_sha'):
            if s != c['rec_sha']:
                return None, f'recorded sha256 {c["rec_sha"][:8]} != file {s[:8]}'
            return dict(file=src, sha256=s, proof='recorded sha256 matches'), None
        return dict(file=src, sha256=s, proof='path recorded by the measurement (no hash on record)'), None
    if o.endswith('_n32_exhaustive'):
        e = c['extra']
        img = images(e['suite']).get((e['group'], k))
        bd = W / 'artifacts/conv/fpga' / e['suite'] / 'build' / e['group'] / k
        ref = next(iter([p for p in (bd / f'{k}.o', bd / 'kernel.o') if p.is_file()]), None)
        cs = conv_candidates(e['layer'], e['op'], e['layout'], k)
        if not cs:
            return None, 'no candidate source file found'
        if len({sha(x) for x in cs}) == 1:
            how = 'all %d candidate files identical' % len(cs)
            if img and ref and rebuild_matches(img, cs[0], ref):
                how += ' + rebuild-compare .text matches measured kernel.o'
            return dict(file=str(cs[0].relative_to(W)), sha256=sha(cs[0]), proof=how), None
        if not (img and ref):
            return None, 'several different candidates and no measured object to compare'
        ok = [x for x in cs if rebuild_matches(img, x, ref)]
        if ok:
            return dict(file=str(ok[0].relative_to(W)), sha256=sha(ok[0]),
                        proof=f'rebuild-compare .text matches measured {ref.name} ({len(ok)}/{len(cs)} candidates)'), None
        return None, 'no candidate rebuilds to the measured object'
    if o == 'vggnet_fwd per-image x32':
        lay = {'FLAT': 'FLAT', 'NCHW': 'NCHW', 'NHWC': 'NHWC'}[c['layout']]
        layer = c['slot'].split('.')[0]
        cs = conv_candidates(layer, 'fwd', lay, k.split(' ')[0])
        if cs and len({sha(x) for x in cs}) == 1:
            return dict(file=str(cs[0].relative_to(W)), sha256=sha(cs[0]), proof='unique candidate by name (N=1 measured, code same)'), None
        return None, 'fwd kernel source not unique/found'
    if o == 'fc1_dinput_relu_fpga':
        q = W / src / 'unrolls' / (k + '.c')
        if q.is_file():
            return dict(file=str(q.relative_to(W)), sha256=sha(q), proof='kernel name under dinput_relu/nontransposed/unrolls'), None
    if o == 'register_sweep simple':
        m = re.match(r'simple\(v(\d+)_m1\)', k)
        q = W / src / f'v{m.group(1)}_m1/simple/simple.c' if m else None
        if q and q.is_file():
            return dict(file=str(q.relative_to(W)), sha256=sha(q), proof='register_sweep simple of that bitstream'), None
    return None, f'unresolved source {src!r}'


def ranked(xs):
    tiled = sorted([c for c in xs if c['tiled']], key=lambda c: c['cycles'])
    untiled = sorted([c for c in xs if not c['tiled']], key=lambda c: c['cycles'])
    order = []
    if untiled and (not tiled or untiled[0]['cycles'] < 0.99 * tiled[0]['cycles']):
        order.append(untiled[0])
    order += tiled + untiled
    seen, res = set(), []
    for c in order:
        if id(c) not in seen:
            seen.add(id(c)); res.append(c)
    return res


SLOTS = ['conv1_1.fwd', 'bn1,bn2.fwd', 'conv1_2.fwd', 'pool1.fwd', 'conv2_1.fwd', 'bn3,bn4.fwd', 'conv2_2.fwd',
         'pool2.fwd', 'fc1.fwd', 'bn5.fwd', 'fc2.fwd', 'softmax_ce',
         'fc2.dW', 'fc2.dIn', 'bn5.bwd', 'fc1.dIn', 'fc1.dW', 'pool2.bwd', 'bn3,bn4.bwd', 'conv2_2.dIn',
         'conv2_2.dW', 'conv2_1.dIn', 'conv2_1.dW', 'pool1.bwd', 'bn1,bn2.bwd', 'conv1_2.dIn', 'conv1_2.dW',
         'conv1_1.dW']   # conv1_1.dIn omitted: decision A1
VERS = {
    'NCHW': lambda s: ['NCHW', 'FLAT'] if s.startswith('conv') else ['NCHW', 'NC'],
    'NHWC': lambda s: ['NHWC', 'NC'],
    'MIX': lambda s: (['NCHW->NHWC'] if s == 'pool1.fwd' else ['NHWC->NCHW'] if s == 'pool1.bwd' else
                      (['NCHW', 'FLAT'] if s.startswith('conv') else ['NCHW']) if s.split('.')[0] in
                      ('conv1_1', 'conv1_2', 'bn1,bn2') else ['NHWC', 'NC']),
}


def standin(slot, arch, version):
    """Spike-only stand-ins for slots with no board-completed kernel (decision A5)."""
    vl = arch.split('_V')[1]
    if slot in ('bn1,bn2.bwd', 'bn3,bn4.bwd') and (version == 'NHWC' or (version == 'MIX' and slot == 'bn3,bn4.bwd')):
        layer = 'bn1' if slot.startswith('bn1') else 'bn3'
        q = W / f'operators/tilemind_flow/minivggnet/history/register_sweep_20261117/{layer}_NHWC_backward_full/v{vl}_m1/simple/simple.c'
        if q.is_file():
            return dict(layout='NHWC', kernel=f'simple(v{vl}_m1)', file=str(q.relative_to(W)), sha256=sha(q),
                        reason='no BN NHWC backward completed on the board (TIMEOUT); Spike-only stand-in (G1)')
    if slot == 'fc2.dIn':
        q = W / 'networks/minivggnet_e2e/common/e2e_helpers.h'      # e2e_fc_dinput_standin(): plain RVV loop, not a measured kernel
        return dict(layout='NC', kernel='e2e_fc_dinput_standin (plain RVV, non-transposed, e32; function of common/e2e_helpers.h)',
                    file=str(q.relative_to(W)), sha256=sha(q),
                    reason='no fc2 dInput kernel exists (G2); stand-in = simple RVV loop written for the e2e, NOT a measured/Pluto kernel and not the vggnet fc_op_backward')
    return None


result = {}
csv_rows = []
for arch in ARCHS:
    for ver, lays in VERS.items():
        net = {}
        for s in SLOTS:
            xs = [c for c in cands if c['slot'] == s and c['layout'] in lays(s) and c['arch'] == arch]
            pick_, tried = None, []
            for c in ranked(xs):
                r, why = resolve(c)
                if r:
                    pick_ = (c, r)
                    break
                tried.append(f"{c['layout']} {c['kernel']} {c['cycles']/1e6:.2f}M: {why}")
            ent = dict(slot=s)
            if pick_:
                c, r = pick_
                ent.update(layout=c['layout'], kernel=c['kernel'], cycles=c['cycles'], board=c['status'],
                           tiling='tiled' if c['tiled'] else 'untiled', origin=c['origin'], source=r['file'],
                           sha256=r['sha256'], proof=r['proof'], measurement=c['source'])
                if tried:
                    ent['fallback_reason'] = 'better candidates not resolvable: ' + '; '.join(tried)
                passing = [x for x in xs if x['status'] == 'PASS']
                if c['status'] != 'PASS':
                    for pc in ranked(passing):
                        pr, _ = resolve(pc)
                        if pr:
                            ent['pass_alternative'] = dict(layout=pc['layout'], kernel=pc['kernel'], cycles=pc['cycles'],
                                                           source=pr['file'], sha256=pr['sha256'])
                            break
            else:
                si = standin(s, arch, ver)
                if si:
                    ent.update(layout=si['layout'], kernel=si['kernel'], source=si['file'], sha256=si['sha256'],
                               standin=True, standin_reason=si['reason'], board='none')
                else:
                    ent.update(layout='-', kernel='MISSING', missing=True)
                if tried:
                    ent['fallback_reason'] = '; '.join(tried)
            net[s] = ent
            csv_rows.append((arch, ver, s, ent.get('layout'), ent.get('kernel'),
                             round(ent['cycles'] / 1e6, 2) if 'cycles' in ent else '', ent.get('board', ''),
                             ent.get('tiling', ''), ent.get('source', ''), 'STANDIN' if ent.get('standin') else
                             ('MISSING' if ent.get('missing') else ('FALLBACK' if 'fallback_reason' in ent else ''))))
        result[f'{ver.lower()}_{arch}'] = net
(W / 'networks/minivggnet_e2e/selection.json').write_text(json.dumps(result, indent=1))
with open(W / 'networks/minivggnet_e2e/selection.csv', 'w') as f:
    w = csv.writer(f)
    w.writerow(['arch', 'version', 'slot', 'layout', 'kernel', 'Mcycles', 'board', 'tiling', 'source', 'flag'])
    w.writerows(csv_rows)
nfb = sum(1 for n in result.values() for e in n.values() if 'fallback_reason' in e and not e.get('standin'))
nst = sum(1 for n in result.values() for e in n.values() if e.get('standin'))
nms = sum(1 for n in result.values() for e in n.values() if e.get('missing'))
print(f'{len(result)} networks x {len(SLOTS)} slots; fallbacks={nfb} standins={nst} missing={nms}', file=sys.stderr)

#!/usr/bin/env python3
"""Phase 1: MEASUREMENT_SET.json / MEASUREMENT_SET.csv for the cache-counter campaign.

Read-only on every existing experiment. Writes only inside this folder (small .c twins under additions/).
No builds, no board access.

Set = (A) every eligible pair of experiments/untiled_comparison_20261118/COMPARISONS.json
    + (B) what the end-to-end selection rule would pick on these 4 bitstreams but COMPARISONS does not hold
          (numerical-FAIL dW winners, packed dW winners, fc1 dInput non-transposed, softmax+CE),
    + (C) optional candidates that need a user decision (marginal sub-1% differences, BN NHWC `simple`).
The rule and the candidate universe are a copy of networks/minivggnet_e2e/select_kernels.py sections 1-7
(copied into _candidates_body.py, never imported, nothing of the e2e agent is touched).
"""
import sys
sys.dont_write_bytecode = True
import csv, json, re, hashlib, collections
from pathlib import Path

HERE = Path(__file__).resolve().parent
W = HERE
while not (W / '.workspace-root').exists():
    W = W.parent
ROOT = W
UC = ROOT / 'experiments/untiled_comparison_20261118'
ARCHS = ('L2_V1024', 'L4_V2048', 'L4_V4096', 'L2_V4096')        # priority order of the board plan (L2_V4096 last)
OK = {'PASS', 'NUMERICAL_FAIL', 'FAIL'}


def sha(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()


def rel(p):
    return str(Path(p).resolve().relative_to(ROOT))


# ------------------------------------------------------------------ candidate universe (e2e rule copy)
cands = []


def add(slot, layout, arch, cycles, status, kernel, source, origin, tiled=True, rec_sha=None, extra=None):
    if arch not in ARCHS or cycles in (None, '', 'None') or status not in OK:
        return
    cands.append(dict(slot=slot, layout=layout, arch=arch, cycles=int(float(cycles)), status=status, kernel=kernel,
                      source=str(source), origin=origin, tiled=tiled, rec_sha=rec_sha, extra=extra or {}))


exec(compile((HERE / '_candidates_body.py').read_text().replace('(W / ', '(ROOT / ').replace('W / ', 'ROOT / '),
             '_candidates_body.py', 'exec'))

cmp_ = json.loads((UC / 'COMPARISONS.json').read_text())
sel = {x['comparison_id']: x for x in json.loads((UC / 'SELECTION.json').read_text())}
fixed = json.loads((UC / 'LEGACY_FIXED_PLAN.json').read_text())
legacy = {(x['logical_case'], x['architecture'], x['variant']): x for x in fixed}
body = (HERE / '_candidates_body.py').read_text()
CASEMAP = eval(body[body.index('CASEMAP = ') + 10: body.index('for x in sel:')])
CL = lambda l: 'NHWC' if l == 'NHWC' else ('PLANAR' if l in ('NCHW', 'FLAT') else l)


def slotlay(case):
    if case in CASEMAP:
        return CASEMAP[case]
    m = re.match(r'(conv\d_\d)_(flat|nchw|nhwc)_(fwd|dinput|dweights)', case.replace('_untiled', ''))
    if m:
        return f"{m[1]}.{ {'fwd': 'fwd', 'dinput': 'dIn', 'dweights': 'dW'}[m[3]] }", m[2].upper()
    return None


# ------------------------------------------------------------------ operator harness provenance (read-only)
op_jobs = {}
for p in (ROOT / 'experiments/tilemind_flow/operators/fpga_register_sweep_20261117/inputs').glob('jobs*.json'):
    for job in json.loads(p.read_text()):
        for a in job['aliases']:
            op_jobs[a['source']] = dict(job=p.name, image_key=job['image_key'])


def harness_files(d):
    d = ROOT / d
    out = {}
    for n in ('measurement.c', 'source.c', 'source.h', 'driver.c', 'oracle.c', 'expected.S'):
        if (d / n).is_file():
            out[n] = sha(d / n)
    return out


images = []
excluded = []
problems = []


def image(pair, bitstream, case, family, variant, source, ref_cycles, ref_result, origin, harness, harness_status,
          rec_sha=None, note=''):
    p = ROOT / source
    if not p.is_file():
        problems.append(f'{pair} {variant}: source missing {source}')
        return
    s = sha(p)
    if rec_sha and rec_sha != s:
        problems.append(f'{pair} {variant}: recorded sha {rec_sha[:8]} != file {s[:8]}')
    images.append(dict(row_id=f'{pair}|{variant}', pair=pair, bitstream=bitstream, case=case, family=family,
                       variant=variant, source=source, sha256=s, recorded_sha256_matches=(rec_sha == s) if rec_sha else None,
                       ref_cycles=ref_cycles, ref_result=ref_result, ref_no_timeout=ref_result in OK | {'PASS'},
                       origin=origin, harness=harness, harness_status=harness_status, note=note))


# ------------------------------------------------------------------ (A) COMPARISONS
for r in cmp_:
    arch, case, fam = r['architecture'], r['case'], r['family']
    pair = f'{arch}|{case}'
    cid = r['comparison_id']
    ok_t = r['tiled_result'] in ('PASS', 'NUMERICAL_FAIL', 'ALREADY_UNTILED')
    ok_u = r['untiled_result'] in ('PASS', 'NUMERICAL_FAIL', 'ALREADY_UNTILED')
    if not (ok_t and ok_u):
        excluded.append(dict(pair=pair, family=fam, reason=f"tiled={r['tiled_result']} untiled={r['untiled_result']}"))
        continue
    # untiled-side harness
    if fam == 'existing_matched_gather':
        uh = dict(kind='gather_comparison', dir='conv/tilemind_flow/minivggnet/_shared/dweights/gather_comparison',
                  raw_result=r['raw_result'])
        th = uh
        tiled_src = r['source'].replace('/direct_gather_untiled/n32_fp32/kernels/', '/direct_gather/n32_fp32/unrolls/') \
            .replace('_gather_untiled/rvv.c', '_gather/rvv.c')
        tsha = None
        hs_t = hs_u = 'PAIRED_EXISTING (both images built by the same gather_comparison flow)'
    elif fam == 'legacy_conv':
        uh = dict(kind='dense_sources', dir=f'experiments/untiled_comparison_20261118/dense_sources/{cid}',
                  files=harness_files(f'experiments/untiled_comparison_20261118/dense_sources/{cid}'))
        ent = legacy.get((case, arch, 'tiled_control'))
        if r['already_untiled'] or not ent:
            th, tiled_src, tsha = None, None, None
        else:
            th = dict(kind='dense_sources', dir=ent['directory'], files=harness_files(ent['directory']))
            tiled_src, tsha = ent['untiled_source'], ent['untiled_sha256']
        hs_t = hs_u = 'PAIRED_EXISTING (untiled + tiled_control built by the same untiled_comparison flow)'
    elif fam in ('bn', 'pool_forward', 'pool_backward'):
        s = sel[cid]
        uh = dict(kind='operator_image_inputs', clone_of=op_jobs.get(s['source']), kernel_swapped=True)
        th = dict(kind='operator_image_inputs', **(op_jobs.get(s['source']) or {}))
        tiled_src, tsha = s['source'], (s.get('row') or {}).get('rvv_sha256')
        hs_t = hs_u = 'PAIRED_EXISTING (untiled image = clone of the tiled image inputs, kernel.c replaced)'
    else:  # conv dense, fc
        s = sel[cid]
        dd = f'experiments/untiled_comparison_20261118/dense_sources/{cid}'
        uh = dict(kind='dense_sources', dir=dd, files=harness_files(dd)) if (ROOT / dd).is_dir() else dict(kind='sources_dir', dir=rel(Path(r['source']).parent))
        th = dict(uh, kernel_from=s['source'])
        tiled_src, tsha = s['source'], (s.get('row') or {}).get('rvv_sha256')
        hs_t = 'DERIVED (untiled harness + tiled kernel source; validate on Spike and by pilot cycles +-3 %)'
        hs_u = 'PAIRED_EXISTING (image built by untiled_comparison)'
    if r['already_untiled']:
        image(pair, arch, case, fam, 'single', r['source'], r['untiled_cycles'] or r['tiled_cycles'],
              r['untiled_result'] if r['untiled_result'] in ('PASS', 'NUMERICAL_FAIL') else r['tiled_result'], 'COMPARISONS', uh,
              'EXISTING (tiled == untiled, one image)', note='ALREADY_UNTILED: one image serves both columns')
        continue
    image(pair, arch, case, fam, 'tiled', tiled_src or '', r['tiled_cycles'], r['tiled_result'], 'COMPARISONS', th, hs_t, rec_sha=tsha)
    image(pair, arch, case, fam, 'untiled', r['source'], r['untiled_cycles'], r['untiled_result'], 'COMPARISONS', uh, hs_u)


# ------------------------------------------------------------------ (B)/(C) additions from the e2e rule universe
def tiled_names(arch, slot, cl):
    out = set()
    for r in cmp_:
        sl = slotlay(r['case'])
        if r['architecture'] == arch and sl and sl[0] == slot and CL(sl[1]) == cl:
            if r['comparison_id'] in sel:
                out.add(Path(sel[r['comparison_id']]['source']).parent.name)
            if r['family'] == 'existing_matched_gather':
                out.add(Path(r['source']).parent.name.replace('_untiled', ''))
            e = legacy.get((r['case'], arch, 'tiled_control')) or legacy.get((r['case'], arch, 'untiled'))
            if e:
                out.add(e['row']['variant'])
    return out


def cmp_tiled_best(arch, slot, cl):
    xs = []
    for r in cmp_:
        sl = slotlay(r['case'])
        if r['architecture'] == arch and sl and sl[0] == slot and CL(sl[1]) == cl:
            c = r['tiled_cycles'] if r['tiled_cycles'] else r['untiled_cycles']
            if c and r['tiled_result'] in OK | {'ALREADY_UNTILED'}:
                xs.append(c)
    return min(xs) if xs else None


def candidate_source(c):
    """-> (path, proof) or (None, reason). No rebuild: name-unique candidates only."""
    o, k, s = c['origin'], c['kernel'], c['source']
    if s.endswith('.c') and (ROOT / s).is_file():
        return s, 'path recorded by the measurement'
    if o.endswith('_n32_exhaustive'):
        e = c['extra']
        op_dir = {'dIn': 'dInput', 'dW': 'dWeights'}[e['op']]
        base = ROOT / 'conv/patched_pluto_flow/minivggnet' / e['layer'] / op_dir / e['layout']
        cs = sorted({p for p in base.glob(f'**/{k}/rvv.c')} | {p for p in base.glob(f'**/{k}/kernel.c')})
        if len({sha(p) for p in cs}) > 1:                # batch variants n16/n32/n64 exist: the suite is the N=32 one
            cs = [p for p in cs if '/n32_' in str(p)]
        if cs and len({sha(p) for p in cs}) == 1:
            return rel(cs[0]), 'unique by name in the n32 batch directory; rebuild-compare vs measured kernel.o deferred to the coroni build'
        return None, 'not unique / not found'
    if o == 'fc1_dinput_relu_fpga':
        q = ROOT / s / 'unrolls' / (k + '.c')
        return (rel(q), 'kernel name under dinput_relu/nontransposed/unrolls') if q.is_file() else (None, 'not found')
    if o == 'softmax_manual':
        return s, 'handwritten simple.c'
    if o == 'register_sweep simple':
        m = re.match(r'simple\(v(\d+)_m1\)', k)
        q = ROOT / s / f'v{m[1]}_m1/simple/simple.c' if m else None
        return (rel(q), 'register_sweep simple of that bitstream') if q and q.is_file() else (None, 'not found')
    return None, 'unresolved origin ' + o


def untiled_twin(c, src):
    """Same rules/scripts as untiled_comparison (legacy.untile). -> (path|None, note)."""
    sys.path.insert(0, str(UC))
    import legacy as L
    code = (ROOT / src).read_text()
    if c['extra'].get('op') == 'dW' or 'packed' in c['kernel']:
        try:
            new, changes = L.untile(code, 'dweights')
        except AssertionError as e:
            return None, f'untiled: δεν υπάρχει — legacy.untile(dweights) assertion {e!r}'
        if not changes:
            return None, 'untiled: δεν υπάρχει — legacy.untile(dweights) found no N-cache loop / DW_TN'
        d = HERE / 'additions' / re.sub(r'[^A-Za-z0-9_.-]+', '_', f"{c['arch']}_{c['slot']}_{c['layout']}_{c['kernel']}")
        d.mkdir(parents=True, exist_ok=True)
        (d / 'tiled_kernel.c').write_text(code)
        (d / 'untiled_kernel.c').write_text(new)
        return rel(d / 'untiled_kernel.c'), '; '.join(changes)
    return None, 'untiled: δεν υπάρχει — no existing untiled_comparison script handles this operation'


groups = collections.defaultdict(list)
for c in cands:
    groups[(c['arch'], c['slot'], CL(c['layout']))].append(c)

adds = []
for (arch, slot, cl), xs in sorted(groups.items()):
    t = [c for c in xs if c['tiled']]
    if not t:
        continue
    best = min(t, key=lambda c: c['cycles'])
    cm = cmp_tiled_best(arch, slot, cl)
    if best['origin'] in ('SELECTION(best tiled)', 'untiled_comparison', 'untiled_comparison legacy N32, identical code'):
        continue                                      # already represented by COMPARISONS
    if cm is None:
        cat = 'B_NOT_IN_COMPARISONS'                  # fc1 dIn, softmax, BN NHWC ... whole slot missing from COMPARISONS
        if slot.startswith('bn') and best['layout'] == 'NHWC':
            cat = 'C_OPTIONAL_BN_NHWC'
    elif best['cycles'] >= cm:
        continue
    elif best['kernel'].split(':')[-1] in tiled_names(arch, slot, cl):
        continue                                      # same kernel, different harness/run: not an addition
    elif best['status'] != 'PASS':
        cat = 'B_FAIL_WINNER'
    elif best['cycles'] < 0.99 * cm:
        cat = 'B_FASTER_KERNEL_GT1PCT'
    else:
        cat = 'C_OPTIONAL_MARGINAL_LT1PCT'
    src, proof = candidate_source(best)
    adds.append((cat, arch, slot, cl, best, cm, src, proof))

for cat, arch, slot, cl, c, cm, src, proof in adds:
    pair = f"{arch}|ADD:{slot}:{c['layout']}"
    if not src:
        problems.append(f'{pair}: no source ({proof})')
        continue
    tw, note = (None, 'untiled: δεν υπάρχει — single implementation (no Pluto tiling in this kernel)')
    if cat in ('B_FAIL_WINNER', 'B_FASTER_KERNEL_GT1PCT'):
        tw, note = untiled_twin(c, src)
    elif slot == 'fc1.dIn':
        note = ('untiled: δεν υπάρχει — fc1 dInput has a jt tile loop (JT from tile.sizes) but no untiled_comparison '
                'script handles fc dInput (fcgen covers fwd/dW only)')
    h = dict(kind='best_effort_hint', origin=c['origin'], measurement=c['source'])
    image(pair, arch, f"{slot}:{c['layout']}:{c['kernel']}", 'addition', 'tiled', src, c['cycles'], c['status'], cat, h,
          'TO_LOCATE_IN_PHASE_2 (harness of the original measurement; instrumented copy will be made there)',
          note=f"{proof}; COMPARISONS tiled best for the slot: {cm}")
    if tw:
        image(pair, arch, f"{slot}:{c['layout']}:{c['kernel']}", 'addition', 'untiled', tw, None, None,
              cat, h, 'TO_BUILD (same harness as the tiled addition, untiled kernel from legacy.untile)', note=note)
    else:
        images.append(dict(row_id=f'{pair}|untiled', pair=pair, bitstream=arch, variant='untiled', source=None, origin=cat,
                           note=note, harness_status='NO_TWIN'))

# ------------------------------------------------------------------ coverage gaps (e2e slots x layout class)
SLOTS = ['conv1_1.fwd', 'bn1,bn2.fwd', 'conv1_2.fwd', 'pool1.fwd', 'conv2_1.fwd', 'bn3,bn4.fwd', 'conv2_2.fwd', 'pool2.fwd',
         'fc1.fwd', 'bn5.fwd', 'fc2.fwd', 'softmax_ce', 'fc2.dW', 'bn5.bwd', 'fc1.dIn', 'fc1.dW', 'pool2.bwd', 'bn3,bn4.bwd',
         'conv2_2.dIn', 'conv2_2.dW', 'conv2_1.dIn', 'conv2_1.dW', 'pool1.bwd', 'bn1,bn2.bwd', 'conv1_2.dIn', 'conv1_2.dW',
         'conv1_1.dW']
have = collections.defaultdict(set)
for im in images:
    if im.get('source') and im['family'] != 'addition':
        r = next((x for x in cmp_ if x['architecture'] == im['bitstream'] and x['case'] == im['case']), None)
        sl = slotlay(im['case']) if r else None
        if sl:
            have[(im['bitstream'], sl[0])].add(CL(sl[1]))
for cat, arch, slot, cl, c, cm, src, proof in adds:
    if cat.startswith('B'):
        have[(arch, slot)].add(cl)
gaps = {a: [] for a in ARCHS}
for a in ARCHS:
    for s in SLOTS:
        want = {'NC'} if s.split('.')[0] in ('fc1', 'fc2', 'softmax_ce', 'bn5') else {'PLANAR', 'NHWC'}
        if s.startswith('conv1_1') and s.endswith('fwd'):
            want = {'PLANAR', 'NHWC'}
        missing = sorted(want - have[(a, s)])
        # 'NC' slots covered by classes recorded as NC; planar slots may be covered by NCHW/FLAT
        if missing:
            gaps[a].append(dict(slot=s, missing_classes=missing))

# ------------------------------------------------------------------ summary + outputs
img = [i for i in images if i.get('source')]
summary = dict(generated='2026-11-19', bitstreams=list(ARCHS))
per = {}
for a in ARCHS:
    xs = [i for i in img if i['bitstream'] == a]
    per[a] = dict(
        comparisons_pairs=len({i['pair'] for i in xs if i['origin'] == 'COMPARISONS'}),
        comparisons_images=sum(1 for i in xs if i['origin'] == 'COMPARISONS'),
        **{f'images_{k}': sum(1 for i in xs if i['origin'] == k) for k in sorted({i['origin'] for i in xs if i['origin'] != 'COMPARISONS'})},
        images_total_without_optional=sum(1 for i in xs if not i['origin'].startswith('C_')),
        images_total_with_optional=len(xs))
summary['per_bitstream'] = per
summary['excluded_timeout'] = excluded
summary['problems'] = problems
(HERE / 'MEASUREMENT_SET.json').write_text(json.dumps(dict(summary=summary, gaps=gaps, images=images), indent=1) + '\n')
with (HERE / 'MEASUREMENT_SET.csv').open('w', newline='') as f:
    w = csv.writer(f)
    w.writerow(['row_id', 'bitstream', 'origin', 'family', 'case', 'variant', 'source', 'sha256', 'ref_cycles', 'ref_result',
                'harness_status', 'note'])
    for i in images:
        w.writerow([i['row_id'], i['bitstream'], i['origin'], i.get('family', ''), i.get('case', ''), i['variant'], i.get('source') or '',
                    i.get('sha256', ''), i.get('ref_cycles', ''), i.get('ref_result', ''), i['harness_status'], i.get('note', '')])
print(json.dumps(summary, indent=1))
print('gaps:', {a: len(g) for a, g in gaps.items()})

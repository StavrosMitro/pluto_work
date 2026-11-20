#!/usr/bin/env python3
"""Final report of the end-to-end MiniVGGNet runs: per network x op, kernel / layout / source / isolated board cycles /
Spike in-network count and the Spike comparison (rel-L2 against the host fp32 reference).
  python3 report.py            -> RESULTS.md, results.csv (next to this file)
Reads selection.json and build/logs/<net>.log (written by run_spike.sh)."""
import csv, json, re
from pathlib import Path

HERE = Path(__file__).resolve().parent
sel = json.loads((HERE / 'selection.json').read_text())
OPS = {  # slot -> op names of the step that are exactly that slot (everything else of the step is glue)
    'conv1_1.fwd': ['conv1_1.fwd'], 'bn1,bn2.fwd': ['bn1', 'bn2'], 'conv1_2.fwd': ['conv1_2.fwd'], 'pool1.fwd': ['pool1.fwd'],
    'conv2_1.fwd': ['conv2_1.fwd'], 'bn3,bn4.fwd': ['bn3', 'bn4'], 'conv2_2.fwd': ['conv2_2.fwd'], 'pool2.fwd': ['pool2.fwd'],
    'fc1.fwd': ['fc1.fwd'], 'bn5.fwd': ['bn5'], 'fc2.fwd': ['fc2.fwd'], 'softmax_ce': ['softmax_ce'],
    'fc2.dW': ['fc2.dW'], 'fc2.dIn': ['fc2.dIn(standin)'], 'bn5.bwd': ['bn5.bwd'], 'fc1.dIn': ['relu5.bwd+fc1.dIn'],
    'fc1.dW': ['fc1.dW'], 'pool2.bwd': ['pool2.bwd'], 'bn3,bn4.bwd': ['bn4.bwd', 'bn3.bwd'], 'conv2_2.dIn': ['conv2_2.dIn'],
    'conv2_2.dW': ['conv2_2.dW'], 'conv2_1.dIn': ['conv2_1.dIn'], 'conv2_1.dW': ['conv2_1.dW'], 'pool1.bwd': ['pool1.bwd'],
    'bn1,bn2.bwd': ['bn2.bwd', 'bn1.bwd'], 'conv1_2.dIn': ['conv1_2.dIn'], 'conv1_2.dW': ['conv1_2.dW'], 'conv1_1.dW': ['conv1_1.dW']}


def parse(net, sub=''):
    f = HERE / 'build/logs' / sub / f'{net}.log'
    if not f.exists():
        return None
    ops, cmp_, loss, res = [], {}, None, None
    for l in f.read_text(errors='replace').splitlines():
        m = re.match(r'E2E_OP \d+ (\S.*) (\d) (\d+)$', l)
        if m:
            ops.append((m.group(1), int(m.group(2)), int(m.group(3))))
        m = re.match(r'CMP (\S+)\s+rel_l2=([\d.]+) (\w+)', l)
        if m:
            cmp_[m.group(1)] = (float(m.group(2)), m.group(3))
        m = re.match(r'E2E_LOSS (\S+) \(ref (\S+)\)', l)
        if m:
            loss = (m.group(1), m.group(2))
        if l.startswith('E2E_RESULT'):
            res = l
    return dict(ops=ops, cmp=cmp_, loss=loss, result=res)


md = ['# End-to-end MiniVGGNet, batch 32: Spike results', '', 'FPGA flavor, code comparison and timeout estimate: [FPGA_BUILD.md](FPGA_BUILD.md).', '',
      'Spike "cycles" are retired instructions of the Spike ISA simulator: a sanity measure, **not** an Ara estimate. '
      'Board cycles are the isolated measurements of the selected kernel (same scope as its harness).',
      'Verdict: rel-L2 of every tensor against the host fp32 scalar reference (`ref/ref_step.c`); PASS <= 1e-3, WARN <= 1e-2.', '']
rows = []
for net in sel:
    run = parse(net)
    md += [f'## {net}', '']
    if run is None:
        md += ['not run yet', '']
        continue
    ops = run['ops']
    tot = {0: 0, 1: 0, 2: 0}
    for n, p, c in ops:
        tot[p] += c
    slotops = {n for v in OPS.values() for n in v}
    glue = sum(c for n, p, c in ops if p < 2 and n not in slotops)
    gmax = max((v[0] for v in run['cmp'].values()), default=0.0)
    md += [f"loss {run['loss'][0]} (reference {run['loss'][1]}); {len(run['cmp'])} tensors compared, worst rel-L2 {gmax:.2e}; "
           f"Spike total fwd {tot[0]/1e6:.1f} M, bwd {tot[1]/1e6:.1f} M (of which glue ops {glue/1e6:.1f} M), prep (not in totals) {tot[2]/1e6:.2f} M. "
           f"`{(run['result'] or '').strip()}`", '',
           '| slot | layout | kernel | tiling | board | source | isolated board Mcycles | Spike Minstr | note |', '|---|---|---|---|---|---|---|---|---|']
    byname = {n: c for n, p, c in ops}
    for slot, e in sel[net].items():
        sp = sum(byname.get(n, 0) for n in OPS[slot]) / 1e6
        note = []
        if e.get('standin'):
            note.append('**STAND-IN (Spike only)**: ' + e['standin_reason'])
        if 'fallback_reason' in e and not e.get('standin'):
            note.append('FALLBACK: ' + e['fallback_reason'])
        if e.get('board') in ('FAIL', 'NUMERICAL_FAIL'):
            pa = e.get('pass_alternative')
            note.append('board numerical FAIL' + (f"; PASS alternative {pa['layout']} {pa['kernel']} {pa['cycles']/1e6:.2f} M" if pa else ''))
        cyc = f"{e['cycles']/1e6:.2f}" if 'cycles' in e else ''
        md.append(f"| {slot} | {e['layout']} | {e['kernel']} | {e.get('tiling', '')} | {e.get('board', '')} | `{e['source']}` | {cyc} | {sp:.2f} | {'; '.join(note)} |")
        rows.append([net, slot, e['layout'], e['kernel'], e.get('tiling', ''), e.get('board', ''), e['source'], cyc, f'{sp:.3f}',
                     'standin' if e.get('standin') else ('fallback' if 'fallback_reason' in e else '')])
    md += ['', '| tensor | rel-L2 | verdict |', '|---|---|---|']
    md += [f'| {k} | {v[0]:.2e} | {v[1]} |' for k, v in run['cmp'].items()]
    md += ['', '| glue / other op | phase | Spike Minstr |', '|---|---|---|']
    md += [f"| {n} | {'fwd' if p == 0 else 'bwd' if p == 1 else 'prep'} | {c/1e6:.3f} |" for n, p, c in ops if n not in slotops]
    md.append('')


def category(n):
    if n.startswith('relu') and '+' not in n:
        return 'ReLU'
    if n.startswith('drop'):
        return 'dropout'
    if n.endswith('.db'):
        return 'bias gradients'
    if n.endswith('.in') or n.endswith('.out') or '.in' == n[-3:]:
        return 'copies in/out of kernel globals'
    if 'standin' in n:
        return 'fc2 dIn stand-in'
    return None


md += ['## Glue ανά δίκτυο: πριν και μετά τις διορθώσεις (dropout masks στο prep, RVV bias gradients, RVV fc2 dIn stand-in)', '',
       'Spike εντολές σε M. "πριν" = οι logs της πρώτης έκδοσης (`build/logs/before/`): scalar dropout με παραγωγή μάσκας μέσα στο step, scalar bias gradients, scalar fc2 dIn.', '',
       '| δίκτυο | κατηγορία | πριν | μετά |', '|---|---|---|---|']
for net in sel:
    a, b = parse(net, 'before'), parse(net)
    if not a or not b:
        continue
    cats = {}
    for tag, run in (('a', a), ('b', b)):
        for n, p, c in run['ops']:
            k = category(n) if p < 2 else None
            if k:
                cats.setdefault(k, {'a': 0, 'b': 0})[tag] += c
    for k, v in sorted(cats.items()):
        md.append(f"| {net} | {k} | {v['a']/1e6:.2f} | {v['b']/1e6:.2f} |")
    ta = sum(v['a'] for v in cats.values()); tb = sum(v['b'] for v in cats.values())
    fa = sum(c for n, p, c in a['ops'] if p == 0); fb = sum(c for n, p, c in b['ops'] if p == 0)
    ba = sum(c for n, p, c in a['ops'] if p == 1); bb = sum(c for n, p, c in b['ops'] if p == 1)
    pa = sum(c for n, p, c in a['ops'] if p == 2); pb = sum(c for n, p, c in b['ops'] if p == 2)
    md.append(f"| **{net}** | **glue σύνολο** | **{ta/1e6:.2f}** | **{tb/1e6:.2f}** |")
    md.append(f"| {net} | fwd σύνολο / bwd σύνολο | {fa/1e6:.1f} / {ba/1e6:.1f} | {fb/1e6:.1f} / {bb/1e6:.1f} |")
    md.append(f"| {net} | prep (εκτός συνόλων) | {pa/1e6:.2f} | {pb/1e6:.2f} |")
md.append('')
(HERE / 'RESULTS.md').write_text('\n'.join(md) + '\n')
with open(HERE / 'results.csv', 'w') as f:
    w = csv.writer(f)
    w.writerow(['net', 'slot', 'layout', 'kernel', 'tiling', 'board', 'source', 'board_Mcycles', 'spike_Minstr', 'flag'])
    w.writerows(rows)
print('RESULTS.md, results.csv written')

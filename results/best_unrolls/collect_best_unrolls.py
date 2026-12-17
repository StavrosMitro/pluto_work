#!/usr/bin/env python3
"""Best measured unroll (RVV kernel source) per layer, kernel, layout, flow and bitstream (2026-12-16, user request).

Layout of the output: <layer>/<pass>/<layout>/<flow>/<bitstreams>__[<form>__][NF__]<variant>.c
  pass     fwd, dInput, dWeights, fwd_fused_conv_relu
  form     only where one flow has two kernels for one pass/layout: dWeights NCHW of the Pluto flows has
           "output_lanes" (dWeights_pluto_order/NCHW) and "horizontal" (dWeights_reduction_NCHW);
           dWeights FLAT of the Pluto flows is horizontal (dWeights_reduction_flat)
  bitstreams  L2_V1024, L4_V2048, or L2_V1024+L4_V2048 when one variant is best on both
  NF__     the fastest variant overall is a NUMERICAL_FAIL (bitwise board check); kept next to the best PASS one
Best = fewest cycles among PASS and NO_CHECK (NO_CHECK: horizontal dW and timing twins, checked on Spike), on
L2_V1024 and L4_V2048. Cycles are each flow's own metric (index.csv column metric): pluto_flow, coalesced v1/v2 =
total with packing; tilemind_flow, batch_tiling_flow, pluto_unroll_flow = the cycles column of their
measurements.csv. Use them to rank inside a flow; across flows compare only equal metrics.
Every copied file is checked against the sha256 recorded for the board run where one exists (coalesced v1/v2:
status.json; tilemind: rvv/SOURCES.csv); a mismatch stops the script.
"""
import csv
import hashlib
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = Path(__file__).resolve().parent
DATA = OUT / 'data'
LAYERS = ('conv1_1', 'conv1_2', 'conv2_1', 'conv2_2')
TAGS = ('L2_V1024', 'L4_V2048')
OK = ('PASS', 'NO_CHECK')
REMOTE = {'pluto_coalesced_flow': 'pluto_work_runs/pluto_coalesced_audit_20261210/src',
          'pluto_coalesced_v2_flow': 'pluto_work_runs/pluto_coalesced_v2_20261214/src'}


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def split_cell(cell):
    """Pluto-flow cell -> (pass, layout, form)."""
    if cell == 'dWeights_reduction_NCHW':
        return 'dWeights', 'NCHW', 'horizontal'
    if cell == 'dWeights_reduction_flat':
        return 'dWeights', 'FLAT', 'horizontal'
    if cell == 'dWeights_pluto_order/NCHW':
        return 'dWeights', 'NCHW', 'output_lanes'
    if cell == 'dWeights_pluto_order/NHWC':
        return 'dWeights', 'NHWC', ''
    p, layout = cell.split('/')
    return p, layout, ''


def rows_pluto_flow():
    for layer in LAYERS:
        for r in csv.DictReader((ROOT / 'results/pluto_flow' / layer / 'fpga_measurements.csv').open()):
            if r['arch'] not in TAGS:
                continue
            value = r['total_with_packing_cycles'] or r['cycles']
            cell_dir = ROOT / 'conv/pluto_flow/minivggnet' / layer / r['cell']
            src = cell_dir / ('simple.c' if r['variant'] == 'simple' else 'rvv/%s.c' % r['variant'])
            yield dict(flow='pluto_flow', layer=layer, cell=r['cell'], bitstream=r['arch'], variant=r['variant'],
                       status=r['status'], cycles=int(float(value)) if value else None,
                       metric='total_with_packing (timing_scope %s)' % (r['timing_scope'] or 'default'),
                       source=src, sha256='', evidence=r['evidence'], batch=r['batch'] or '32')


def rows_coalesced(flow):
    files = sorted(DATA.glob(flow + '_status_*.csv'))
    for r in csv.DictReader(files[-1].open()):
        value = r['total_with_packing'] if r['total_with_packing'] not in ('', 'None') else r['total']
        cell_dir = ROOT / 'conv' / flow / 'minivggnet' / r['layer'] / r['cell']
        yield dict(flow=flow, layer=r['layer'], cell=r['cell'], bitstream=r['bitstream'], variant=r['variant'],
                   status=r['result'], cycles=int(value) if value not in ('', 'None') else None,
                   metric='total_with_packing', source=cell_dir / r['source'], sha256=r['source_sha256'], batch='32',
                   evidence='%s (%s)' % (files[-1].name, REMOTE[flow].replace('/src', '/runs')),
                   remote='%s/%s/%s/%s' % (REMOTE[flow], r['layer'], r['cell'], r['source']))


def rows_measurements(flow):
    for path in sorted((ROOT / 'conv' / flow / 'minivggnet').glob('conv*/*/*/measurements.csv')):
        layer, p, layout = path.parts[-4:-1]
        if layer not in LAYERS:
            continue
        cell_dir = path.parent
        hashes = {}
        if (cell_dir / 'rvv/SOURCES.csv').is_file():
            hashes = {s['variant']: (s['file'], s['sha256']) for s in csv.DictReader((cell_dir / 'rvv/SOURCES.csv').open())}
        for r in csv.DictReader(path.open()):
            if r['arch'] not in TAGS:
                continue
            per_vlen = '%s__v%s' % (r['variant'], r['arch'].split('_V')[1])     # tilemind: one file per VLEN
            if r['variant'] in hashes:
                name, digest = hashes[r['variant']]
            elif per_vlen in hashes:
                name, digest = hashes[per_vlen]
            elif (cell_dir / 'rvv' / (per_vlen + '.c')).is_file():
                name, digest = per_vlen + '.c', ''
            else:
                name, digest = r['variant'] + '.c', ''
            yield dict(flow=flow, layer=layer, cell='%s/%s' % (p, layout), bitstream=r['arch'], variant=r['variant'],
                       status=r['status'], cycles=int(float(r['cycles'])) if r['cycles'] else None,
                       metric='cycles (%s measurements.csv)' % flow, source=cell_dir / 'rvv' / name,
                       sha256=digest, evidence=r['evidence'], batch=r['batch'])


def candidates():
    yield from rows_pluto_flow()
    yield from rows_coalesced('pluto_coalesced_flow')
    yield from rows_coalesced('pluto_coalesced_v2_flow')
    for flow in ('tilemind_flow', 'batch_tiling_flow', 'pluto_unroll_flow'):
        yield from rows_measurements(flow)


def resolve(row, archive):
    """Local file whose sha256 matches the measured one; coalesced v2 grouped_alt sources replaced by the lean
    ones live in investigation/grouped_alt_before_lean; otherwise fetch from the coroni run root."""
    src = Path(row['source'])
    if not row['sha256'] or (src.is_file() and sha(src) == row['sha256']):
        if not src.is_file():
            raise FileNotFoundError(src)
        return src
    old = ROOT / 'conv/pluto_coalesced_v2_flow/investigation/grouped_alt_before_lean' / row['layer'] / row['cell'] / src.name
    for alt in (old, *(p for p in archive.rglob(src.name) if p.parent.name == row['cell'].replace('/', '__'))):
        if alt.is_file() and sha(alt) == row['sha256']:
            return alt
    if 'remote' in row:
        dest = archive / row['layer'] / row['cell'].replace('/', '__') / src.name
        dest.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run(['scp', '-q', 'coroni:' + row['remote'], str(dest)], check=True, timeout=120)
        if sha(dest) == row['sha256']:
            return dest
    raise RuntimeError('no source with the measured sha256 for %s %s %s %s' % (
        row['flow'], row['layer'], row['cell'], row['variant']))


def main():
    best = {}
    for row in candidates():
        if row['cycles'] is None:
            continue
        p, layout, form = split_cell(row['cell']) if row['flow'] in REMOTE or row['flow'] == 'pluto_flow' \
            else (*row['cell'].split('/'), '')
        key = (row['layer'], p, layout, form, row['flow'], row['bitstream'])
        slot = 'ok' if row['status'] in OK else 'nf' if row['status'] == 'NUMERICAL_FAIL' else None
        if slot and (slot not in best.setdefault(key, {}) or row['cycles'] < best[key][slot]['cycles']):
            best[key][slot] = dict(row, pass_=p, layout=layout, form=form)
    picks = []
    for key, b in best.items():
        if 'ok' in b:
            picks.append(dict(b['ok'], kind='best'))
        if 'nf' in b and ('ok' not in b or b['nf']['cycles'] < b['ok']['cycles']):
            picks.append(dict(b['nf'], kind='faster NUMERICAL_FAIL'))
    # one file per (cell slot, variant, kind); bitstreams joined when the same variant is best on both
    files = {}
    for r in picks:
        k = (r['layer'], r['pass_'], r['layout'], r['form'], r['flow'], r['variant'], r['kind'], str(r['source']))
        files.setdefault(k, []).append(r)
    for layer in LAYERS:
        if (OUT / layer).is_dir():
            shutil.rmtree(OUT / layer)
    archive = DATA / 'fetched_sources'
    index = []
    for k, rows in sorted(files.items()):
        layer, p, layout, form, flow, variant, kind, _ = k
        rows.sort(key=lambda r: r['bitstream'])
        tags = '+'.join(r['bitstream'] for r in rows)
        src = resolve(rows[0], archive)
        if any(r['sha256'] and r['sha256'] != rows[0]['sha256'] for r in rows):
            raise RuntimeError('one variant name, two sources: %s' % (k,))
        name = '%s__%s%s%s%s' % (tags, form + '__' if form else '', 'NF__' if kind != 'best' else '', variant,
                                 src.suffix)
        dest = OUT / layer / p / layout / flow / name
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(src, dest)
        for r in rows:
            index.append(dict(layer=layer, kernel=p, layout=layout, form=form, flow=flow, bitstream=r['bitstream'],
                              kind=kind, variant=variant, status=r['status'], cycles=r['cycles'], batch=r['batch'],
                              metric=r['metric'],
                              file=str(dest.relative_to(OUT)), source=str(src.relative_to(ROOT)) if ROOT in src.parents
                              else str(src), sha256=sha(dest), evidence=r['evidence']))
    index.sort(key=lambda r: (r['layer'], r['kernel'], r['layout'], r['form'], r['flow'], r['bitstream'], r['kind']))
    with (OUT / 'index.csv').open('w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=list(index[0]))
        w.writeheader()
        w.writerows(index)
    readme(index)
    print('%d files, %d index rows' % (len(files), len(index)))


FLOWS = ('pluto_flow', 'pluto_coalesced_flow', 'pluto_coalesced_v2_flow', 'tilemind_flow', 'batch_tiling_flow',
         'pluto_unroll_flow')
SHORT = {'pluto_flow': 'pluto_flow', 'pluto_coalesced_flow': 'coalesced v1', 'pluto_coalesced_v2_flow': 'coalesced v2',
         'tilemind_flow': 'TileMind', 'batch_tiling_flow': 'batch tiling', 'pluto_unroll_flow': 'pluto_unroll (batch 1)'}


def readme(index):
    lines = [
        '# Καλύτερα unrolls ανά layer, kernel, layout και flow',
        '',
        'Το πιο γρήγορο μετρημένο RVV kernel (source) κάθε flow, ανά layer, πέρασμα (kernel) και layout, στα '
        'L2_V1024 και L4_V2048. Τα αρχεία βγαίνουν από το `collect_best_unrolls.py` (εκεί και οι κανόνες).',
        '',
        '- **Δομή:** `<layer>/<kernel>/<layout>/<flow>/<bitstreams>__[<μορφή>__][NF__]<variant>.c`.',
        '- **bitstreams:** `L2_V1024`, `L4_V2048`, ή `L2_V1024+L4_V2048` όταν το ίδιο variant είναι το καλύτερο και '
        'στα δύο.',
        '- **μορφή:** στα Pluto flows το dWeights NCHW έχει δύο kernels: `output_lanes` (lanes στην έξοδο) και '
        '`horizontal` (lanes στην αναγωγή). Το dWeights FLAT τους είναι horizontal.',
        '- **Καλύτερο:** οι λιγότεροι κύκλοι από τα PASS και NO_CHECK. NO_CHECK έχουν τα horizontal dW, που '
        'ελέγχονται στο Spike.',
        '- **`NF__`:** όταν ένα NUMERICAL_FAIL είναι πιο γρήγορο από το καλύτερο PASS, μπαίνει δίπλα του. Ο έλεγχος '
        'στο board είναι bitwise.',
        '- **Κύκλοι:** μετρική κάθε flow, στη στήλη `metric` του `index.csv`. pluto_flow και coalesced v1/v2: '
        'συνολικός χρόνος με packing. TileMind, batch tiling, pluto_unroll: η στήλη `cycles` του `measurements.csv` '
        'τους. Οι κύκλοι κατατάσσουν μέσα σε ένα flow· μεταξύ flows συγκρίνονται μόνο ίδιες μετρικές.',
        '- **Batch:** όλα τα flows μετρήθηκαν με batch 32, εκτός από το pluto_unroll (batch 1, μόνο fwd στα conv1_2 και '
        'conv2_2). Οι κύκλοι του δεν συγκρίνονται με των άλλων (στήλη `batch` του `index.csv`).',
        '- **Έλεγχος:** κάθε αρχείο ελέγχεται με το sha256 της μέτρησης όπου υπάρχει (coalesced v1/v2: '
        '`status.json` του run· TileMind: `rvv/SOURCES.csv`). Το pluto_flow, το batch tiling και το pluto_unroll '
        'δεν κρατούν sha256 source· τα αρχεία τους είναι τα τρέχοντα του flow.',
        '- **Includes:** τα αρχεία είναι αντίγραφα, οπότε τα σχετικά `#include` (π.χ. `../../memcpy_vec.h`) δείχνουν '
        'στο αρχικό κελί· η στήλη `source` του `index.csv` λέει ποιο.',
        '- **Δεδομένα:** coalesced v1 και v2 από τα `status.json` του coroni (`data/`). Τα υπόλοιπα από τα '
        '`measurements.csv` κάθε flow και το `results/pluto_flow/<layer>/fpga_measurements.csv`.',
        '',
        'Στους πίνακες: εκατομμύρια κύκλοι, `L2_V1024 / L4_V2048`. Με `*` όπου υπάρχει πιο γρήγορο NUMERICAL_FAIL '
        '(το νούμερο είναι του καλύτερου PASS). Το variant κάθε τιμής είναι στο `index.csv`.',
    ]
    for layer in LAYERS:
        rows = sorted({(r['kernel'], r['layout'], r['form']) for r in index if r['layer'] == layer})
        flows = [f for f in FLOWS if any(r['layer'] == layer and r['flow'] == f for r in index)]
        lines += ['', '## ' + layer, '',
                  '| Kernel | Layout | Μορφή | ' + ' | '.join(SHORT[f] for f in flows) + ' |',
                  '|---|---|---|' + '---:|' * len(flows)]
        for kernel, layout, form in rows:
            cells = []
            for f in flows:
                vals = []
                for tag in TAGS:
                    hit = [r for r in index if (r['layer'], r['kernel'], r['layout'], r['form'], r['flow'],
                                                r['bitstream']) == (layer, kernel, layout, form, f, tag)]
                    best = [r for r in hit if r['kind'] == 'best']
                    star = '*' if any(r['kind'] != 'best' for r in hit) else ''
                    vals.append(('%.1f' % (int(best[0]['cycles']) / 1e6)).replace('.', ',') + star if best
                                else ('NF' if star else '—'))
                cells.append('' if vals == ['—', '—'] else ' / '.join(vals))
            lines.append('| %s | %s | %s | %s |' % (kernel, layout, form.replace('_', ' '), ' | '.join(cells)))
    (OUT / 'README.md').write_text('\n'.join(lines) + '\n')


if __name__ == '__main__':
    sys.exit(main())

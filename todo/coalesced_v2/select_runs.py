#!/usr/bin/env python3
"""Λίστες runs του v2 από τα board αποτελέσματα του v1. Οι κανόνες είναι στο README.md.

Γράφει στο runs/:
  nchw_within5.tsv          fwd/NCHW, dInput/NCHW: ό,τι απέχει ≤ 5% από τον νικητή του v1
  top3_dinput_flat_dw_nhwc.tsv  dInput/FLAT, dWeights_pluto_order/NHWC: top-3 (rank 1 = top-1)
  fwd_flat_top5.tsv         fwd/FLAT: top-5 της δοκιμής kb=16, να ξαναβγούν με το schedule του Pluto
  nhwc_groups.tsv           fwd/NHWC, dInput/NHWC: τα db σχήματα που ισχύουν σε κάθε VLEN, με ομάδα και rank του v1
  summary.tsv               runs ανά κανόνα

Η τελική λίστα NHWC βγαίνει μετά τον στατικό έλεγχο των v2 kernels (στήλη static_instr_per_fma).
Τα horizontal dWeights τρέχουν όλα, άρα δεν έχουν λίστα εδώ.
"""
import collections
import csv
import os
import re

HERE = os.path.dirname(os.path.abspath(__file__))
V2 = os.path.normpath(os.path.join(HERE, '../../conv/pluto_coalesced_v2_flow/minivggnet'))
ARCHES = ('L2_V1024', 'L4_V2048')
OK = ('PASS', 'NO_CHECK')
NHWC_MAX = 15  # σχήματα ανά κελί και bitstream


def load(name):
    with open(os.path.join(HERE, 'data', name)) as f:
        return [r for r in csv.DictReader(f) if r['arch'] in ARCHES and r['status'] in OK]


def ranked(rows):
    """{(layer, cell, arch): [rows sorted by total]}"""
    g = collections.defaultdict(list)
    for r in rows:
        g[(r['layer'], r['cell'], r['arch'])].append(r)
    return {k: sorted(v, key=lambda r: int(r['total'])) for k, v in sorted(g.items())}


def write(name, header, rows):
    with open(os.path.join(HERE, 'runs', name), 'w', newline='') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow(header)
        w.writerows(rows)
    return len(rows)


def main():
    v1 = ranked(load('v1_board_results.csv'))
    ffr = ranked(load('flat_full_reduction_results.csv'))
    counts = []
    head = ['layer', 'cell', 'arch', 'variant', 'lmul', 'v1_rank', 'v1_total', 'ratio_to_best']

    out = []
    for (layer, cell, arch), v in v1.items():
        if cell not in ('fwd/NCHW', 'dInput/NCHW'):
            continue
        best = int(v[0]['total'])
        for i, r in enumerate(v, 1):
            if int(r['total']) <= 1.05 * best:
                out.append([layer, cell, arch, r['variant'], r['lmul'], i, r['total'], f"{int(r['total']) / best:.3f}"])
    counts.append(['fwd/NCHW + dInput/NCHW', '≤ 5% του νικητή v1', write('nchw_within5.tsv', head, out)])

    out = []
    for (layer, cell, arch), v in v1.items():
        if cell not in ('dInput/FLAT', 'dWeights_pluto_order/NHWC'):
            continue
        best = int(v[0]['total'])
        for i, r in enumerate(v[:3], 1):
            out.append([layer, cell, arch, r['variant'], r['lmul'], i, r['total'], f"{int(r['total']) / best:.3f}"])
    n3 = write('top3_dinput_flat_dw_nhwc.tsv', head, out)
    counts.append(['dInput/FLAT + dW NHWC', 'top-1', sum(1 for r in out if r[5] == 1)])
    counts.append(['dInput/FLAT + dW NHWC', 'top-3', n3])

    out = []
    for (layer, cell, arch), v in ffr.items():
        best = int(v[0]['total'])
        for i, r in enumerate(v[:5], 1):
            out.append([layer, cell, arch, r['variant'], r['lmul'], i, r['total'], f"{int(r['total']) / best:.3f}"])
    head_f = ['layer', 'cell', 'arch', 'variant', 'lmul', 'kb16_rank', 'kb16_total', 'ratio_to_best']
    write('fwd_flat_top5.tsv', head_f, out)
    counts.append(['fwd/FLAT (schedule του Pluto)', 'top-3', sum(1 for r in out if r[5] <= 3)])
    counts.append(['fwd/FLAT (schedule του Pluto)', 'top-5', len(out)])

    out = []
    nhwc = collections.Counter()
    vlen = {'L2_V1024': '1024', 'L4_V2048': '2048'}
    for layer in sorted(os.listdir(V2)):
        for cell in ('fwd/NHWC', 'dInput/NHWC'):
            path = os.path.join(V2, layer, cell, 'measurements.csv')
            if not os.path.exists(path):
                continue
            with open(path) as f:
                shapes = [r for r in csv.DictReader(f) if r['variant'].endswith('_db')]
            for arch in ARCHES:
                valid = [r for r in shapes if vlen[arch] in r['maximal_vlens'].split()]
                rank = {r['variant']: (i, r['total'])
                        for i, r in enumerate(v1.get((layer, cell, arch), []), 1)}
                rule = 'all' if len(valid) <= NHWC_MAX else f'select {NHWC_MAX}'
                for r in valid:
                    up, uw, uv = int(r['up']), int(r['uw']), int(r['uv'])
                    aspect = 'up' if up >= 2 * uw else ('uw' if uw >= 2 * up else 'square')
                    i, total = rank.get(r['variant'], ('', ''))
                    out.append([layer, cell, arch, r['variant'], r['lmul'], up, uw, uv,
                                f"m{r['lmul']}/{aspect}/{'uv1' if uv == 1 else 'uv>1'}",
                                i, total, rule, ''])
                nhwc[(layer, cell, arch)] = min(len(valid), NHWC_MAX)
    head_n = ['layer', 'cell', 'arch', 'variant', 'lmul', 'up', 'uw', 'uv', 'group',
              'v1_rank', 'v1_total', 'rule', 'static_instr_per_fma']
    write('nhwc_groups.tsv', head_n, out)
    counts.append(['fwd/NHWC + dInput/NHWC', f'σχήματα db (όλα αν ≤ {NHWC_MAX}, αλλιώς {NHWC_MAX})',
                   sum(nhwc.values())])
    counts.append(['fwd/NHWC + dInput/NHWC', 'και τα δύο taps στο σχήμα-νικητή του v1', len(nhwc)])

    write('summary.tsv', ['cells', 'rule', 'runs'], counts)
    for c in counts:
        print(*c, sep='\t')


if __name__ == '__main__':
    main()

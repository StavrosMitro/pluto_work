#!/usr/bin/env python3
"""Pick the conv variants for the L2_V2048 / L4_V4096 board runs (2026-12-07, user).

    python3 experiments/pluto_flow/conv2_2_board/newbits_select.py [--top 40] [--out newbits_selection.json]

User rule: not an exhaustive sweep. In every cell (<layer>/<pass>/<layout>), take the best --top variants of EACH of
the measured bitstreams (L2_V1024, L4_V2048, L2_V4096). The union is run once per new bitstream, so a variant that
is in the top of several bitstreams runs only once. Ranking: 'cycles' of results/pluto_flow/<layer>/fpga_measurements.csv
(the same timed scope as the tables). Only measured rows count (PASS, or NO_CHECK for the grouped reductions).
`simple` is added as the baseline where it was measured before (not in dWeights_pluto_order/NCHW, which ran only its
Spike top 10). The fused cell is left out (user). Reductions: only simple and *_grouped_sp, the final rule of the first
sweep (conv2_2 L2_V1024 also holds older grouped/plain runs from before that rule; they are not picked).
A variant runs on a new bitstream only if that VLEN is in its maximal_vlens, the same rule as the first sweep:
VLEN 2048 for L2_V2048 (as L4_V2048), VLEN 4096 for L4_V4096 (as L2_V4096).
The binary md5 measured before is stored: the rebuilt binaries must be identical (checked on coroni).
"""
import argparse, csv, json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
LAYERS = ['conv2_2', 'conv2_1', 'conv1_2', 'conv1_1']
MEASURED = ['L2_V1024', 'L4_V2048', 'L2_V4096']
NEW = {'L2_V2048': '2048', 'L4_V4096': '4096'}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--top', type=int, default=40)
    ap.add_argument('--out', type=Path, default=Path(__file__).resolve().parent / 'newbits_selection.json')
    a = ap.parse_args()
    sel = {}
    for layer in LAYERS:
        rows = list(csv.DictReader((ROOT / 'results/pluto_flow' / layer / 'fpga_measurements.csv').open()))
        md5 = {}
        for r in rows:
            if r['binary_md5']:
                old = md5.setdefault((r['cell'], r['variant']), r['binary_md5'])
                assert old == r['binary_md5'], ('one variant, two binaries', layer, r['cell'], r['variant'])
        ok = [r for r in rows if r['status'] in ('PASS', 'NO_CHECK') and r['cycles'] and not r['cell'].startswith('fwd_fused')
              and (not r['cell'].startswith('dWeights_reduction') or r['variant'] == 'simple' or r['variant'].endswith('_grouped_sp'))]
        sel[layer] = {}
        for cell in sorted({r['cell'] for r in ok}):
            vl = {x['variant']: (x.get('maximal_vlens') or '512 1024 2048 4096').split()
                  for x in csv.DictReader((ROOT / 'conv/pluto_flow/minivggnet' / layer / cell / 'measurements.csv').open())}
            pick = {'simple'} if (cell, 'simple') in md5 else set()   # baseline, where it was measured before
            why = {}
            for arch in MEASURED:
                rs = sorted((r for r in ok if r['cell'] == cell and r['arch'] == arch), key=lambda r: int(r['cycles']))
                for i, r in enumerate(rs[:a.top]):
                    pick.add(r['variant']); why.setdefault(r['variant'], []).append('%s#%d' % (arch, i + 1))
            sel[layer][cell] = {v: dict(md5=md5.get((cell, v)), tags=[t for t, x in NEW.items() if x in vl[v]],
                                        rank=why.get(v, ['baseline'])) for v in sorted(pick)}
    a.out.write_text(json.dumps(sel, indent=1, sort_keys=True))
    for layer in LAYERS:
        n = {t: sum(t in v['tags'] for c in sel[layer].values() for v in c.values()) for t in NEW}
        print(layer, 'variants', sum(len(c) for c in sel[layer].values()), 'tasks', n)
    missing = [(l, c, v) for l in sel for c in sel[l] for v, x in sel[l][c].items() if not x['md5']]
    print('variants without a measured md5:', missing)
    write_md(sel, a.top, a.out.with_name('NEWBITS.md'))


def write_md(sel, top, path):
    """NEWBITS.md: which kernels run on L2_V2048 / L4_V4096 and how many per layer (user, 2026-12-07)."""
    def origin(x):
        return {arch: any(r.startswith(arch + '#') for r in x['rank']) for arch in MEASURED}
    L = ['# L2_V2048 και L4_V4096: ποια kernels τρέχουν', '',
         'Παράγεται από `newbits_select.py` (μην το αλλάζεις με το χέρι). Επιλογή 2026-12-07 (χρήστης):', '',
         '- Όχι εξαντλητικά. Σε κάθε κελί (`<layer>/<pass>/<layout>`) παίρνουμε τα %d καλύτερα (cycles, PASS ή NO_CHECK) '
         'από **κάθε** μετρημένο bitstream (L2_V1024, L4_V2048, L2_V4096). Τρέχει η **ένωσή** τους, κάθε variant μία φορά '
         'ανά νέο bitstream.' % top,
         '- Το `simple` μπαίνει πάντα ως baseline, όπου είχε μετρηθεί (όχι στο dWeights_pluto_order/NCHW, που έτρεξε μόνο '
         'το top 10 του Spike).',
         '- Reductions: μόνο `simple` και `*_grouped_sp`, όπως ο τελικός κανόνας της πρώτης σάρωσης. Το fused κελί λείπει.',
         '- Ένα variant τρέχει σε νέο bitstream μόνο αν το VLEN του είναι στα `maximal_vlens` του (ίδιος κανόνας με πριν): '
         'L2_V2048 ⇔ VLEN 2048 (όπως το L4_V2048), L4_V4096 ⇔ VLEN 4096 (όπως το L2_V4096).',
         '- Bitstreams: τα builds LLC 2 MiB, FP32, χωρίς probes, της 2026-12-02 '
         '(`cheshire_top_xilinx_L2_V2048_..._noprobes_20261202.bit`, `..._L4_V4096_..._noprobes_20261202.bit`). '
         'Δεν υπάρχει build του L2_V2048 από τον Οκτώβριο, όπως τα άλλα τρία.',
         '- Τα conv binaries ξαναχτίζονται από τη ρίζα κάθε layer και πρέπει να έχουν **το ίδιο md5** με αυτά που μετρήθηκαν. '
         'Τα operators χρησιμοποιούν τα binaries της σάρωσης ops όπως είναι.',
         '- Timeouts όπως πριν: 30 s, dWeights_pluto_order/NCHW 300 s, reductions simple 300 s, grouped_sp 35 s '
         '(us=1 TIMEOUT ξανά με 75 s), operators 30 s.',
         '- Ρίζα στο coroni: `~/pluto_work_runs/pluto_flow_newbits_20261207/<layer>/`, αλυσίδα `chain_newbits.sh`.', '',
         '## Πόσα kernels ανά layer', '',
         '| Layer | Kernels που τρέχουν | Runs L2_V2048 | Runs L4_V4096 | Σύνολο runs | Στην ένωση αλλά εκτός (maximal μόνο σε VLEN 1024) |',
         '|---|---:|---:|---:|---:|---:|']
    T = [0, 0, 0, 0]
    for layer in LAYERS:
        vs = [x for c in sel[layer].values() for x in c.values()]
        n = [sum(bool(x['tags']) for x in vs), sum('L2_V2048' in x['tags'] for x in vs), sum('L4_V4096' in x['tags'] for x in vs),
             sum(not x['tags'] for x in vs)]
        T = [t + k for t, k in zip(T, n)]
        L.append('| %s | %d | %d | %d | %d | %d |' % (layer, n[0], n[1], n[2], n[1] + n[2], n[3]))
    L += ['| **conv σύνολο** | **%d** | **%d** | **%d** | **%d** | %d |' % (T[0], T[1], T[2], T[1] + T[2], T[3]), '',
          'Η ένωση των top %d μπορεί να έχει variants που είναι maximal μόνο σε VLEN 1024 (μπήκαν από το top του L2_V1024). '
          'Αυτά δεν τρέχουν σε κανένα νέο bitstream, γιατί κανένα δεν έχει VLEN 1024 (κανόνας maximal_vlens).' % top, '',
          'Operators (batchnorm, max pooling): η λίστα βγαίνει όταν τελειώσει η σάρωση ops '
          '(`operators/selection.json` στο coroni), με τον ίδιο κανόνα (kernel cycles, PASS). Όλα τα κελιά τους έχουν '
          '≤ 37 variants ανά bitstream, οπότε τρέχει κάθε variant που πέρασε σε τουλάχιστον ένα από τα τρία, συν το `simple`.', '',
          '## Ανά κελί', '',
          'Στήλες «από top %d»: πόσα από τα επιλεγμένα είναι στο top %d κάθε μετρημένου bitstream. «Και στα 3»: κοινά.' % (top, top), '']
    for layer in LAYERS:
        L += ['### %s' % layer, '', '| Κελί | Τρέχουν | L2_V2048 | L4_V4096 | Εκτός (VLEN 1024) | από L2_V1024 | από L4_V2048 | από L2_V4096 | Και στα 3 |',
              '|---|---:|---:|---:|---:|---:|---:|---:|---:|']
        for cell, vs in sel[layer].items():
            o = [origin(x) for x in vs.values()]
            L.append('| %s | %d | %d | %d | %d | %d | %d | %d | %d |' % (
                cell, sum(bool(x['tags']) for x in vs.values()), sum('L2_V2048' in x['tags'] for x in vs.values()),
                sum('L4_V4096' in x['tags'] for x in vs.values()), sum(not x['tags'] for x in vs.values()),
                sum(x['L2_V1024'] for x in o), sum(x['L4_V2048'] for x in o), sum(x['L2_V4096'] for x in o), sum(all(x.values()) for x in o)))
        L.append('')
    L += ['## Όλα τα kernels', '', 'Θέση = κατάταξη στο bitstream όπου μετρήθηκε (π.χ. `L4_V2048#3`). '
          '«baseline» = `simple` που μπήκε ως αναφορά χωρίς να είναι στο top.', '']
    for layer in LAYERS:
        L += ['### %s' % layer, '']
        for cell, vs in sel[layer].items():
            L += ['<details><summary>%s/%s: %d kernels (%d τρέχουν)</summary>' % (layer, cell, len(vs), sum(bool(x['tags']) for x in vs.values())), '',
                  '| Variant | L2_V2048 | L4_V4096 | Θέση |', '|---|:-:|:-:|---|']
            for v, x in sorted(vs.items()):
                L.append('| `%s` | %s | %s | %s |' % (v, '✓' if 'L2_V2048' in x['tags'] else '–',
                                                    '✓' if 'L4_V4096' in x['tags'] else '–', ', '.join(x['rank'])))
            L += ['', '</details>', '']
    path.write_text('\n'.join(L) + '\n')
    print('wrote', path)


if __name__ == '__main__':
    main()

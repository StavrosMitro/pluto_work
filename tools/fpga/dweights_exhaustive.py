#!/usr/bin/env python3
"""dW batch 32: exhaustive register-blocking search with the pruning rules of dinput_exhaustive.py.

Harness, build, package and board protocol are those of dweights_total.py, with the time taken as ONE
interval: padding (dense X -> padded I; Flat also dense dO -> stream G) + dweight() + compaction (none),
with no cycle reads in between. Old measurements are not reused.

Four implementations: Flat and NCHW spatial SIMD + reduction, NHWC k SIMD (RSCK dW, the forward weight
layout; one shared dO vector, X scalars, output stationary), and im2col + GEMM (FP32, NCHW only). In dW
k, c, r, s all index outputs, so every one of them adds accumulators; the batch n is the reduction
(Un = 1). Unroll axes: Flat/NCHW k, c, r with Us = 3 slides; NHWC c, r, s. Sources come from
dweights/rvv_unrolled (every fitting block is there); nothing is generated.

  1. Useful LMUL: m runs on a bitstream only if m/2 does not already cover the vector axis
     (Flat stream P*(Q+2), NCHW w, NHWC k).
  2. One factor per pass count: per axis only the smallest factor giving each number of passes.
  3. Maximal blocks per LMUL and schedule: a block is dropped when a block of the same LMUL and schedule
     that contains it fits the 32 registers. Schedules have different fixed registers and are compared
     separately: Flat/NCHW one input stream (compact slides) vs four-buffer pipeline; NHWC has one form
     (one dO vector buffer).
Only sl, plus the NHWC loads (its only form); the Flat m8 loads fallback stays out. im2col + GEMM has no
register-blocking choice (copied m1 16-row FC GEMM): one FP32 kernel per layer, on every bitstream.

  prepare | validate | build | run [--tags ...] | summarize
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/fpga'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import collections
import concurrent.futures
import csv
import json
import math
import re
from workspace_paths import subprocess

import dinput_sweep as sweep
import dinput_total as dt
import dweights_total as dw

ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dweights_n32_exhaustive')
SUBDIR = 'dweights_n32_exhaustive'
CATALOGUE = _ws.resource(_workspace_root / 'results/conv/dweights/rvv_unrolled/kernels.csv')
IM2COL = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/im2col_gemm')
AXES = {'flat': ('k', 'c', 'r'), 'nchw': ('k', 'c', 'r'), 'nhwc': ('c', 'r', 's')}
SCHEDULE = {('flat', '1'): 'sl', ('flat', '4'): 'sl_pipe', ('nchw', '1'): 'sl', ('nchw', '4'): 'sl_pipe',
            ('nhwc', '1'): 'ld'}
IM2COL_LAYOUTS = ('nchw',)


def vector_extent(layout, shape):
    return {'flat': shape['P'] * (shape['Q'] + 2), 'nchw': shape['Q'], 'nhwc': shape['K']}[layout]


def factors(extent):
    """Smallest factor for each pass count over one whole axis (only n is cache-tiled in dW)."""
    best = {}
    for f in range(1, extent + 1):
        best.setdefault(math.ceil(extent / f), f)
    return set(best.values())


def useful_tags(lmul, avl):
    return [t for t in sweep.TAGS if lmul == 1 or int(re.search(r'_V(\d+)$', t)[1]) // 32 * (lmul // 2) < avl]


def space(rows, layout, layer):
    """Rules 1-3 for one layout and layer over the catalogue rows (N = 32, Un = 1)."""
    shape = sweep.base.LAYERS[layer]
    extent = dict(k=shape['K'], c=shape['C'], r=3, s=3)
    allowed = {a: factors(extent[a]) for a in extent}
    avl = vector_extent(layout, shape)
    candidates = []
    for r in rows:
        if r['layout'] != layout or r['layer'] != layer or (r['name'].endswith('_ld') and layout != 'nhwc'):
            continue
        f = {a: int(r['U' + a]) for a in 'kcrs'}
        tags = useful_tags(int(r['LMUL']), avl)
        if tags and all(f[a] in allowed[a] for a in f):
            candidates.append((r, f, tags, (r['LMUL'], SCHEDULE[layout, r['input_buffers']])))
    kept = []
    for r, f, tags, family in candidates:
        if not any(g is not f and other == family and all(g[a] >= f[a] for a in f) for _, g, _, other in candidates):
            kept.append((r, f, tags, family[1]))
    return kept


def direct_row(r, f, tags, schedule):
    source = _ws.resource(ROOT / r['source'])
    return dict(group=r['group'], name=r['name'], layout=r['layout'], layer=r['layer'], batch=32,
                implementation='direct', lmul=int(r['LMUL']), mode=r['name'].split('_')[-1], schedule=schedule,
                factors=dict(n=1, **f), accumulators=int(r['accumulators']), G_vectors=int(r['G_vectors']),
                input_buffers=int(r['input_buffers']), registers=int(r['registers']),
                main_coverage=float(r['main_coverage']), origin='exhaustive_maximal', function='dweight',
                production_source=r['source'], source_sha256=sweep.sha(source), eligible_tags=tags)


def im2col_row(layout, layer):
    meta = json.loads((_ws.resource(IM2COL / f'{layout}_{layer}_n32/e32/metadata.json')).read_text())
    gemm = meta['gemm']
    return dict(group=f'{layout}_{layer}_n32', name='im2col_gemm_e32', layout=layout, layer=layer, batch=32,
                implementation='im2col_gemm', lmul=1, mode='gemm', schedule='gemm', factors=None,
                accumulators=None, registers=None, batch_tile=meta['batch_tile'], workspace_bytes=meta['workspace']['total'],
                origin='im2col_gemm', function='dweight', production_source=meta['source'],
                source_sha256=sweep.sha(_ws.resource(ROOT / meta['source'])), include_dirs=['dweights'], extra_sources=[gemm],
                extra_sha256={gemm: sweep.sha(_ws.resource(ROOT / gemm))}, eligible_tags=list(sweep.TAGS))


def prepare():
    OUT.mkdir(exist_ok=True)
    catalogue = [r for r in csv.DictReader(CATALOGUE.open()) if r['N'] == '32' and r['Un'] == '1']
    rows = []
    for layout in ('flat', 'nchw', 'nhwc'):
        for layer in sweep.base.LAYERS:
            rows += [direct_row(*k) for k in space(catalogue, layout, layer)]
            if layout in IM2COL_LAYOUTS:
                rows.append(im2col_row(layout, layer))
    rows.sort(key=lambda r: (r['group'], r['implementation'] != 'direct', r['lmul'], r['schedule'], r['name']))
    executions = sum(len(r['eligible_tags']) for r in rows)
    result = dict(created=sweep.now(), protocol=sweep.PROTOCOL, execution_limit_seconds=sweep.EXECUTION_SECONDS,
                  batch=32, datasets=1, kernels_per_binary=1, unique_sources=len(rows),
                  timing='one interval: padding (X -> padded I; Flat also dO -> stream G) + dweight() + compaction (none)',
                  policy='output-axis register blocking; useful LMUL; one factor per pass count; maximal per LMUL and '
                         'schedule; Un=1, Flat/NCHW Us=3 slides; sl plus NHWC k-SIMD loads; im2col+GEMM FP32 NCHW; '
                         'every kernel on every useful bitstream; nothing reused',
                  kernels=len(rows), by_group=dict(collections.Counter(r['group'] for r in rows)),
                  by_schedule=dict(collections.Counter(f'{r["layout"]}_{r["schedule"]}' for r in rows)),
                  by_tag={t: sum(t in r['eligible_tags'] for r in rows) for t in sweep.TAGS},
                  executions=executions, catalogue_sha256=sweep.sha(CATALOGUE), rows=rows)
    sweep.save(_ws.resource(OUT / 'selection.json'), result)
    sweep.save(_ws.resource(OUT / 'execution_policy.json'), dict(excluded_lmuls=[], reason='eligible_tags already apply rule 1'))
    readme(result)
    print('PREPARED', len(rows), 'kernels,', executions, 'executions', json.dumps(result['by_tag']), flush=True)


def readme(selection):
    rows = selection['rows']
    groups = sorted(selection['by_group'])
    lines = ['# dW batch 32: εξαντλητική αναζήτηση με τους κανόνες του dInput', '',
             'Παράγεται από το `fpga/dweights_exhaustive.py prepare`. Αντικαθιστά την επιλογή του '
             '[`dweights_n32_total`](../dweights_n32_total/README.md) (28–32 registers, κάλυψη ≥ 75%, baselines).', '',
             '## Μέτρηση', '',
             '- **Ένας αριθμός για όλο το layer:** padding (πυκνό X → padded I· στο Flat και πυκνό dO → stream G) + '
             '`dweight()` + compaction (κανένα: όλα γράφουν πυκνό dW), με μία ανάγνωση κύκλων στην αρχή και μία στο τέλος.',
             '- **Έλεγχος:** όλο το dW με την integer scatter αναφορά του `dweights/check.c`. Πριν από κάθε run, I, G (Flat) '
             'και dW γεμίζουν με λάθος τιμές.',
             '- Οι παλιές μετρήσεις δεν επαναχρησιμοποιούνται.', '',
             '## Υλοποιήσεις', '',
             '| Υλοποίηση | Vector άξονας | Άξονες unroll (έξοδοι) | Schedules |', '|---|---|---|---|',
             '| Flat, spatial SIMD + reduction | stream P·(Q+2) | k, c, r (s = 3 με slides) | sl: ένα input stream · sl_pipe: 4 buffers |',
             '| NCHW, spatial SIMD + reduction | w | k, c, r (s = 3 με slides) | sl · sl_pipe |',
             '| NHWC, k SIMD (dW σε RSCK, όπως τα βάρη του forward) | k | c, r, s | ld: ένα κοινό dO vector, X scalars |',
             '| im2col + GEMM (FP32), μόνο NCHW | στήλες του GEMM | καμία επιλογή (copied FC GEMM m1, 16 γραμμές) | gemm |', '',
             'Στο dW οι k, c, r, s είναι όλοι έξοδοι, άρα κάθε unroll τους προσθέτει accumulators. Η μόνη reduction είναι '
             'το n (μαζί με h, w), άρα Un = 1. Οι registers είναι (accumulators + G vectors + input buffers) · LMUL, '
             'με G vectors = Uk στα Flat/NCHW. Στο NHWC το ένα buffer κρατά το κοινό dO vector.', '',
             '## Κανόνες (ίδιοι με του dInput)', '',
             '1. **Χρήσιμο LMUL:** το m τρέχει σε ένα bitstream μόνο αν το m/2 δεν καλύπτει ήδη τον vector άξονα.',
             '2. **Ένας factor ανά αριθμό περασμάτων:** για 32 μόνο {1,2,3,4,5,6,7,8,11,16,32}, για 64 '
             '{1,…,8,10,11,13,16,22,32,64}, για τα taps {1,2,3}.',
             '3. **Μέγιστο block ανά LMUL και schedule:** ένα block φεύγει αν χωρά στους 32 registers ένα μεγαλύτερο block '
             'του ίδιου LMUL και schedule που το περιέχει. Τα schedules έχουν διαφορετικούς σταθερούς registers, οπότε '
             'συγκρίνονται χωριστά και μετριέται το trade-off «pipeline ή περισσότεροι accumulators».',
             '4. **Χωρίς κάτω όριο registers** και χωρίς κανόνα κάλυψης.',
             '5. **Μόνο sl**, συν τα NHWC `ld` (η μόνη μορφή τους). Το Flat m8 `ld` μένει έξω.',
             '6. Κάθε kernel τρέχει σε **κάθε** bitstream που επιτρέπει ο κανόνας 1.', '',
             f'## Σύνολο: {len(rows)} kernels, {selection["executions"]} runs', '',
             '| Bitstream | ' + ' | '.join(g.replace('_n32', '') for g in groups) + ' | Σύνολο |',
             '|---|' + '---:|' * (len(groups) + 1)]
    for tag in sweep.TAGS:
        counts = [sum(r['group'] == g and tag in r['eligible_tags'] for r in rows) for g in groups]
        lines.append(f'| {tag} | ' + ' | '.join(map(str, counts)) + f' | **{sum(counts)}** |')
    for g in groups:
        chosen = [r for r in rows if r['group'] == g]
        lines += ['', f'<details><summary><b>{g}</b>: {len(chosen)} kernels, '
                      f'{sum(len(r["eligible_tags"]) for r in chosen)} runs</summary>', '',
                  '| Kernel | LMUL | schedule | accumulators | registers | bitstreams |', '|---|---:|---|---:|---:|---|']
        for r in chosen:
            lines.append(f'| `{r["name"]}` | m{r["lmul"]} | {r["schedule"]} | {r["accumulators"] or "–"} | '
                         f'{r["registers"] or "–"} | {", ".join(r["eligible_tags"])} |')
        lines += ['', '</details>']
    lines += ['', 'Δεν έγινε πρόσβαση στο FPGA κατά την επιλογή.']
    (_ws.resource(OUT / 'README.md')).write_text('\n'.join(lines) + '\n')


def configure():
    dw.OUT, dw.SUBDIR, dw.WHOLE = OUT, SUBDIR, True
    dw.configure()


def validate():
    """Spike: per layout and layer the largest block of each schedule, and im2col + GEMM."""
    import spike_smoke as spike
    configure()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    chosen = {}
    for r in selection['rows']:
        key = (r['group'], r['schedule'])
        if key not in chosen or (r['registers'] or 0, r['name']) > (chosen[key]['registers'] or 0, chosen[key]['name']):
            chosen[key] = r
    directory = _ws.resource(OUT / 'validation/spike')
    directory.mkdir(parents=True, exist_ok=True)
    spike.OUT = directory
    rt = spike.runtime()
    for layer in sweep.base.LAYERS:
        dw.reference(layer)

    def check(row):
        d = _ws.resource(_ws.resource(directory / row['group']) / row['name'])
        d.mkdir(parents=True, exist_ok=True)
        asm = _ws.resource(d / 'reference.S')
        asm.write_text('.section .rodata\n.balign 4\n.global dw_expected\ndw_expected:\n.incbin "'
                       + str(dw.reference(row['layer'])) + '"\n')
        source = _ws.resource(d / 'main.c')
        source.write_text(dw.driver(row))
        objects = [spike.compile_one(source, _ws.resource(d / 'main.o'), dw.defines(row)), spike.compile_one(asm, _ws.resource(d / 'reference.o')),
                   spike.compile_one(_ws.resource(ROOT / row['production_source']), _ws.resource(d / 'kernel.o'),
                                     ['-I' + str(_ws.resource(ROOT / i)) for i in row.get('include_dirs', ())])]
        objects += [spike.compile_one(_ws.resource(ROOT / s), _ws.resource(d / _ws.resource((_ws.resource(ROOT / s)).with_suffix('.o')).name)) for s in row.get('extra_sources', ())]
        elf = _ws.resource(d / 'study.elf')
        subprocess.run([str(spike.CC), *spike.FLAGS, '-o', str(elf), *map(str, rt + objects), '-static', '-nostdlib',
                        '-Wl,--gc-sections', '-T' + str(_ws.resource(spike.ARA / 'apps/riscv-tests/benchmarks/common/test.ld'))],
                       check=True, capture_output=True, timeout=120)
        vlen = 256 if row['lmul'] < 8 else 512
        log = _ws.resource(d / f'spike_v{vlen}.log')
        with log.open('w') as f:
            rc = subprocess.run([str(spike.SPIKE), '-m64', '--isa=rv64imafcv', f'--varch=vlen:{vlen},elen:64', str(elf)],
                                stdout=f, stderr=subprocess.STDOUT, timeout=3600).returncode
        text = log.read_text()
        case, whole = sweep.CASE.search(text), dt.WHOLE.search(text)
        ok = bool(rc == 0 and case and case[2] == 'PASS' and int(case[5]) == 0 and whole
                  and 'COMPLETE 1 kernels failures=0' in text)
        print('SPIKE', 'PASS' if ok else 'FAIL', row['group'], row['name'], whole[2] if whole else None, flush=True)
        return dict(group=row['group'], name=row['name'], schedule=row['schedule'], vlen=vlen, passed=ok,
                    whole=int(whole[2]) if whole else None, log=str(_ws.relative(log, ROOT)),
                    source_sha256=row['source_sha256'], log_sha256=sweep.sha(log))

    with concurrent.futures.ThreadPoolExecutor(2) as workers:
        results = list(workers.map(check, sorted(chosen.values(), key=lambda r: (r['group'], r['schedule']))))
    sweep.save(_ws.resource(OUT / 'validation.json'), dict(complete=all(r['passed'] for r in results), sampled=True,
                                            kernels=len(results), results=results,
                                            selection_sha256=sweep.sha(_ws.resource(OUT / 'selection.json')),
                                            layout_header_sha256=sweep.sha(_ws.resource(dw.DW / 'dweights.h'))))
    assert all(r['passed'] for r in results)


def build():
    configure()
    dw.build()
    (_ws.resource(OUT / 'sd_card/README.txt')).write_text(
        f'dW batch-32 exhaustive suite: exactly one linked kernel per binary. Files belong in /conv/{SUBDIR}/.\n'
        'Verify there: md5sum -c md5sums.txt. Each run has a 10-second program deadline from reset release.\n'
        'Run: PYTHONDONTWRITEBYTECODE=1 python3 -u fpga/dweights_exhaustive.py run\n')


def run(tags):
    configure()
    # .bin without .l2 can end 12 bytes short of 16-byte alignment: the aligned loader pads a temporary copy.
    sweep.Runner.PREP_SCRIPT = '/mnt/sd/conv/k4_app_prep_aligned.sh'
    policy = _ws.resource(OUT / 'programming_policy.json')
    dw.Runner.PROGRAM_EVERY = json.loads(policy.read_text())['reprogram_every_binaries'] if policy.exists() else 1
    dw.run(tags)


def summarize():
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    rows = {(r['group'], r['name']): r for r in selection['rows']}
    out = []
    for path in sorted(_ws.glob_paths(_ws.resource(OUT / 'runs'), '*/dose_*/metadata.json')):
        record = json.loads(path.read_text())
        r = rows[record['group'], record['names'][0]]
        m = dict(status=record['status'].upper(), cycles=None)
        if record.get('status') == 'complete':
            raw = _ws.resource(path.with_name('result.txt')).read_text()
            assert sweep.sha(_ws.resource(path.with_name('result.txt'))) == record['result_sha256']
            name, cycles = dt.WHOLE.search(raw).groups()
            assert int(cycles) == record['results'][0]['cycles']
            m = dict(status=record['results'][0]['status'], cycles=int(cycles))
        elif record.get('status') not in ('timeout', 'trap'):
            continue
        f = r['factors'] or {}
        out.append(dict(tag=record['tag'], group=r['group'], name=r['name'], layout=r['layout'], layer=r['layer'],
                        reprogram_every_binaries=record.get('reprogram_every_binaries', 1),
                        pl_reprogrammed=record.get('pl_reprogrammed', True),
                        implementation=r['implementation'], lmul=r['lmul'], schedule=r['schedule'],
                        Uk=f.get('k'), Uc=f.get('c'), Ur=f.get('r'), Us=f.get('s'), registers=r['registers'],
                        status=m['status'], cycles=m['cycles'], milliseconds=m['cycles'] / 50e3 if m['cycles'] else None,
                        metadata=str(_ws.relative(path, ROOT))))
    if out:
        with (_ws.resource(OUT / 'measurements_total.csv')).open('w', newline='') as f:
            writer = csv.DictWriter(f, fieldnames=list(out[0]))
            writer.writeheader()
            writer.writerows(out)
    best = {}
    for m in out:
        key = (m['tag'], m['layout'], m['layer'], m['implementation'])
        if m['status'] == 'PASS' and (key not in best or m['cycles'] < best[key]['cycles']):
            best[key] = m
    status = collections.Counter(m['status'] for m in out)
    lines = ['# dW batch 32: padding + kernel + compaction as one operation', '',
             f'Runs: {len(out)} of {selection["executions"]} ({dict(status)}).', '',
             '| Bitstream | Layout / layer | Implementation | Best | LMUL | registers | cycles | ms |',
             '|---|---|---|---|---:|---:|---:|---:|']
    for (tag, layout, layer, impl), m in sorted(best.items()):
        lines.append(f'| {tag} | {layout} / {layer} | {impl} | {m["name"]} | m{m["lmul"]} | {m["registers"] or "–"} | '
                     f'{m["cycles"]:,} | {m["milliseconds"]:.1f} |')
    (_ws.resource(OUT / 'TOTAL.md')).write_text('\n'.join(lines) + '\n')
    print('\n'.join(lines))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('action', choices=('prepare', 'validate', 'build', 'run', 'summarize'))
    ap.add_argument('--tags', nargs='+', choices=sweep.TAGS, default=list(sweep.TAGS))
    args = ap.parse_args()
    if args.action == 'run':
        run(args.tags)
    else:
        globals()[args.action]()


if __name__ == '__main__':
    main()

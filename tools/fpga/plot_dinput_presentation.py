#!/usr/bin/env python3
"""Forward-style dInput figures from verified files; never accesses the FPGA."""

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

from collections import Counter, defaultdict
import csv
import datetime
import hashlib
import json
from workspace_paths import os
from pathlib import Path
import re
import zipfile

os.environ.setdefault('MPLCONFIGDIR', '/tmp/conv_matplotlib')
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.backends.backend_pdf import PdfPages
import numpy as np

ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
SOURCE = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_single')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_single/plots')
TAGS = ('L2_V256', 'L2_V1024', 'L2_V4096', 'L4_V512', 'L4_V2048', 'L4_V8192')
LAYERS = ('conv1_2', 'conv2_2')
LAYOUTS = ('flat', 'nchw', 'nhwc')
NAMES = dict(flat='Flat', nchw='NCHW', nhwc='NHWC')
COLORS = dict(flat='#0072B2', nchw='#D89000', nhwc='#009E73')
PAIRS = ((16, 'L2_V256', 'L4_V512'), (64, 'L2_V1024', 'L4_V2048'),
         (256, 'L2_V4096', 'L4_V8192'))
LMULS = (1, 2, 4, 8)


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def architecture(tag):
    lanes, vlen = map(int, re.fullmatch(r'L(\d+)_V(\d+)', tag).groups())
    return dict(lanes=lanes, vlen_bits=vlen, vector_bytes_per_lane=vlen // (8 * lanes),
                axi_width_bits=lanes * 32)


def write_csv(name, rows):
    assert rows
    with (_ws.resource(OUT / name)).open('w', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)


def best(rows):
    return min(rows, key=lambda r: (r['cycles'], r['name'])) if rows else None


def load_data():
    selection = json.loads((_ws.resource(SOURCE / 'selection.json')).read_text())
    specs = {(r['group'], r['name']): r for r in selection['rows']}
    images = json.loads((_ws.resource(SOURCE / 'images.json')).read_text())['images']
    image_hashes = {(r['group'], r['binary_md5']) for r in images}
    policy = json.loads((_ws.resource(SOURCE / 'execution_policy.json')).read_text())
    raw_paths = set()

    def enabled(lmul, tag):
        return lmul not in policy.get('excluded_lmuls', []) or tag in policy.get('allowed_lmul_tags', {}).get(str(lmul), [])

    rows = []
    seen = set()
    for raw in csv.DictReader((_ws.resource(SOURCE / 'measurements.csv')).open()):
        if raw['status'] != 'PASS':
            continue
        row = dict(raw)
        for field in ('batch', 'cycles', 'checked', 'bad', 'lmul', 'registers', 'Un', 'Uc', 'Uh', 'Uw', 'Uk'):
            row[field] = int(row[field])
        key = row['tag'], row['group'], row['name']
        assert key not in seen
        seen.add(key)
        spec = specs[row['group'], row['name']]
        path = _ws.resource(ROOT / row['metadata'])
        meta = json.loads(path.read_text())
        result = _ws.resource(path.with_name('result.txt'))
        assert digest(result) == meta['result_sha256']
        assert meta['protocol'] == 'single_kernel_10s' and meta['timeout'] == 10
        assert meta['status'] == 'complete' and not meta['trap']
        assert meta['tag'] == row['tag'] and meta['group'] == row['group']
        assert meta['names'] == [row['name']] and len(meta['results']) == 1
        assert (row['group'], row['binary_md5']) in image_hashes
        assert meta['binary_md5'] == row['binary_md5']
        record = meta['results'][0]
        assert all(record[k] == row[k] for k in ('name', 'status', 'cycles', 'checked', 'bad'))
        expected_checked = 32 * (32 * 32 * 32 if row['layer'] == 'conv1_2' else 64 * 16 * 16)
        assert row['batch'] == 32 and row['checked'] == expected_checked and row['bad'] == 0 and row['cycles'] > 0
        assert row['tag'] in spec['eligible_tags']
        assert row['lmul'] == spec['lmul'] and row['registers'] == spec['registers']
        assert all(row['U' + axis] == spec['factors'][axis] for axis in ('n', 'c', 'h', 'w', 'k'))
        text = result.read_text()
        assert f'VLEN={architecture(row["tag"])["vlen_bits"]} ' in text
        assert 'COMPLETE 1 kernels failures=0 datasets=1' in text
        row.update(architecture(row['tag']))
        row.update(active_policy=enabled(row['lmul'], row['tag']),
                   mode_label={'sl': 'slides', 'ld': 'loads', 'db': 'double buffer'}[row['mode']],
                   max_avl=spec['max_avl'])
        rows.append(row)
        raw_paths.update((path, result))

    timeouts = {}
    for path in sorted(_ws.glob_paths(_ws.resource(SOURCE / 'runs'), '*/dose_*/metadata.json')):
        meta = json.loads(path.read_text())
        if ((meta['group'], meta['binary_md5']) not in image_hashes
                or meta.get('protocol') != 'single_kernel_10s' or meta.get('timeout') != 10
                or meta['status'] not in ('timeout', 'trap') or len(meta.get('names', [])) != 1):
            continue
        key = meta['tag'], meta['group'], meta['names'][0]
        if key in seen:
            continue
        result = _ws.resource(path.with_name('result.txt'))
        assert digest(result) == meta['result_sha256']
        timeouts[key] = dict(status=meta['status'], metadata=str(_ws.relative(path, ROOT)))
        raw_paths.update((path, result))
    # Older harnesses contain no additional measured cases; use the current,
    # uniform protocol rather than taking the minimum of repeated timings.
    historical = {}
    for suite in ('dinput_n32', 'dinput_n32_vector_blocks'):
        path = _ws.resource(_ws.resource(SOURCE.parent / suite) / 'measurements.csv')
        old = list(csv.DictReader(path.open()))
        extra = [(r['tag'], r['group'], r['name']) for r in old
                 if (r['tag'], r['group'], r['name']) not in seen]
        assert not extra, (suite, extra)
        historical[suite] = dict(rows=len(old), additional_cases=0, sha256=digest(path))
    coverage = json.loads((_ws.resource(SOURCE / 'coverage.json')).read_text())
    assert len(rows) == coverage['all_recorded_measurements']
    assert sum(r['active_policy'] for r in rows) == coverage['passes']
    return rows, timeouts, selection, policy, raw_paths, historical


def recipe(row):
    factors = ','.join(str(row['U' + axis]) for axis in ('n', 'c', 'h', 'w'))
    return f'U(n,c,h,w)=({factors})'


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    rows, timeouts, selection, policy, raw_paths, historical = load_data()
    groups = defaultdict(list)
    for row in rows:
        groups[row['layer'], row['layout'], row['tag']].append(row)
    specs = defaultdict(list)
    for row in selection['rows']:
        specs[row['layer'], row['layout']].append(row)

    def coverage(layer, layout, tag, lmul=None):
        pool = [r for r in specs[layer, layout] if lmul is None or r['lmul'] == lmul]
        eligible = [r for r in pool if tag in r['eligible_tags']]
        passed = [r for r in groups[layer, layout, tag] if lmul is None or r['lmul'] == lmul]
        timed = [timeouts[tag, r['group'], r['name']] for r in eligible
                 if (tag, r['group'], r['name']) in timeouts]
        missing = len(eligible) - len(passed) - len(timed)
        if passed:
            status = 'PASS'
        elif timed:
            status = 'TIMEOUT' if all(r['status'] == 'timeout' for r in timed) else 'TRAP'
        elif eligible:
            status = 'Not run (policy)'
        elif pool:
            status = 'No VL gain (filtered)'
        else:
            status = 'Not in kernel pool'
        return dict(status=status, passed=len(passed), timeout_or_trap=len(timed),
                    unmeasured=missing, eligible=len(eligible), baseline_only=bool(passed) and
                    all(r['control_reason'] == 'small_baseline' for r in passed))

    def table_record(layer, layout, tag, row, lmul=None):
        c = coverage(layer, layout, tag, lmul)
        return dict(layer=layer, layout=NAMES[layout], bitstream=tag, **architecture(tag), **c,
                    kernel=row['name'] if row else '', lmul=row['lmul'] if row else (lmul or ''),
                    **{key: row[key] if row else '' for key in ('Un', 'Uc', 'Uh', 'Uw', 'Uk', 'registers')},
                    mode=row['mode_label'] if row else '', control_reason=row['control_reason'] if row else '',
                    cycles=row['cycles'] if row else '', milliseconds=row['cycles'] / 50000 if row else '',
                    active_policy=row['active_policy'] if row else '',
                    binary_md5=row['binary_md5'] if row else '', metadata=row['metadata'] if row else '')

    winners = {k: best(v) for k, v in groups.items()}
    best_records = [table_record(layer, layout, tag, winners.get((layer, layout, tag)))
                    for layer in LAYERS for tag in TAGS for layout in LAYOUTS]
    lmul_records = [table_record(layer, layout, tag,
                    best([r for r in groups[layer, layout, tag] if r['lmul'] == m]), m)
                    for layer in LAYERS for layout in LAYOUTS for tag in TAGS for m in LMULS]
    scaling = []
    for kind in ('retuned', 'fixed'):
        for layer in LAYERS:
            for ratio, tag2, tag4 in PAIRS:
                for layout in LAYOUTS:
                    a, b = winners.get((layer, layout, tag2)), winners.get((layer, layout, tag4))
                    unrestricted = a
                    status = 'PASS'
                    if a is None or b is None:
                        status = 'Missing endpoint measurement'
                    elif kind == 'fixed':
                        target = {(r['name'], r['binary_md5']): r for r in groups[layer, layout, tag4]}
                        shared = [r for r in groups[layer, layout, tag2] if (r['name'], r['binary_md5']) in target]
                        a = best(shared)
                        if a is None:
                            b = None
                            status = 'No shared PASS kernel'
                        else:
                            b = target[a['name'], a['binary_md5']]
                            assert a['lmul'] == b['lmul'] and a['mode'] == b['mode']
                    restricted = bool(status == 'PASS' and kind == 'fixed' and a['name'] != unrestricted['name'])
                    scaling.append(dict(layer=layer, layout=NAMES[layout], comparison=kind,
                        vector_bytes_per_lane=ratio, baseline_bitstream=tag2, target_bitstream=tag4,
                        status=status, baseline_kernel=a['name'] if a else '', target_kernel=b['name'] if b else '',
                        baseline_lmul=a['lmul'] if a else '', target_lmul=b['lmul'] if b else '',
                        baseline_cycles=a['cycles'] if a else '', target_cycles=b['cycles'] if b else '',
                        speedup_2_to_4=a['cycles'] / b['cycles'] if status == 'PASS' else '',
                        ideal_speedup=2, efficiency=a['cycles'] / b['cycles'] / 2 if status == 'PASS' else '',
                        restricted_to_shared_kernels=restricted,
                        baseline_only_endpoint=bool(status == 'PASS' and (
                            coverage(layer, layout, tag2)['baseline_only'] or coverage(layer, layout, tag4)['baseline_only'])),
                        baseline_metadata=a['metadata'] if a else '', target_metadata=b['metadata'] if b else ''))

    plt.rcParams.update({'font.family': 'DejaVu Sans', 'font.size': 10,
                         'axes.spines.top': False, 'axes.spines.right': False,
                         'axes.axisbelow': True, 'pdf.fonttype': 42, 'svg.fonttype': 'none'})
    artifacts = []

    def save(fig, stem, category, pdf):
        for ext in ('png', 'pdf', 'svg'):
            fig.savefig(_ws.resource(OUT / f'{stem}.{ext}'), dpi=180, bbox_inches='tight', facecolor='white')
        pdf.savefig(fig, bbox_inches='tight', facecolor='white')
        artifacts.append(dict(stem=stem, category=category, title=fig._suptitle.get_text()))
        plt.close(fig)

    with PdfPages(_ws.resource(OUT / 'DINPUT_PRESENTATION_PLOTS.pdf')) as pdf:
        for layer in LAYERS:
            fig = plt.figure(figsize=(15, 10), layout='constrained')
            grid = fig.add_gridspec(2, 1, height_ratios=(3.5, 1.8))
            ax = fig.add_subplot(grid[0])
            x = np.arange(len(TAGS))
            maximum = max(r['cycles'] for (ly, _, _), r in winners.items() if ly == layer) / 1e6
            for j, layout in enumerate(LAYOUTS):
                for i, tag in enumerate(TAGS):
                    row = winners.get((layer, layout, tag))
                    pos = x[i] + (j - 1) * .25
                    c = coverage(layer, layout, tag)
                    if row:
                        value = row['cycles'] / 1e6
                        ax.bar(pos, value, width=.235, color=COLORS[layout], label=NAMES[layout] if i == 0 else None)
                        mark = ('*' if c['timeout_or_trap'] or c['unmeasured'] else '') + ('†' if c['baseline_only'] else '')
                        ax.text(pos, value + maximum * .014, f'{value:.2f}{mark}', ha='center', fontsize=8.5)
                    else:
                        ax.text(pos, maximum * .035, 'Not run', rotation=90, color='.45', ha='center', va='bottom', fontsize=9)
            ax.set_xticks(x, [f'{architecture(t)["lanes"]} lanes\nVLEN {architecture(t)["vlen_bits"]} bits' for t in TAGS])
            ax.set_ylabel('Kernel cycles (millions; lower is better)')
            ax.set_ylim(0, maximum * 1.18)
            ax.axvline(2.5, color='.6', linestyle=':', linewidth=1)
            ax.grid(axis='y', color='.9')
            ax.legend(ncol=3, frameon=False)
            table_ax = fig.add_subplot(grid[1]); table_ax.axis('off')
            texts = []
            for tag in TAGS:
                texts.append([winners[layer, layout, tag]['name'] if (layer, layout, tag) in winners else 'Not run: m1 skipped'
                              for layout in LAYOUTS])
            table = table_ax.table(cellText=texts, rowLabels=[t.replace('_', ' / ') for t in TAGS],
                                  colLabels=[NAMES[f] + ' winner' for f in LAYOUTS],
                                  loc='center', cellLoc='left', colWidths=[.31] * 3)
            table.auto_set_font_size(False); table.set_fontsize(8); table.scale(1, 1.7)
            for (i, _), cell in table.get_celld().items():
                cell.set_edgecolor('#dddddd')
                if i == 0: cell.set_facecolor('#edf2f5')
            fig.suptitle(f'dInput: best measured kernel by architecture — {layer}', fontsize=17)
            fig.supxlabel('FP32 · batch 32 · one dataset · kernel-only cycles; preparation excluded.\n'
                          '* Timeouts or unrun candidates in the eligible pool. † Only the small baseline control passed.\n'
                          'Includes the five earlier valid m1/V512 measurements; missing bars are not zero cycles.', fontsize=9)
            save(fig, f'01_best_kernel_{layer}', 'Best kernel by architecture', pdf)

        for kind in ('retuned', 'fixed'):
            for layer in LAYERS:
                fig, axes = plt.subplots(1, 3, figsize=(15, 6.1), sharey=True, layout='constrained')
                max_speed = 2.2
                for ax, (ratio, tag2, tag4) in zip(axes, PAIRS):
                    subset = [r for r in scaling if r['comparison'] == kind and r['layer'] == layer and r['vector_bytes_per_lane'] == ratio]
                    available = []
                    for record in subset:
                        layout = next(k for k, v in NAMES.items() if v == record['layout'])
                        if record['status'] != 'PASS':
                            continue
                        speed = record['speedup_2_to_4']; max_speed = max(max_speed, speed * 1.18)
                        mark = (' †' if record['restricted_to_shared_kernels'] else '') + (' ‡' if record['baseline_only_endpoint'] else '')
                        ax.plot([2, 4], [1, speed], color=COLORS[layout], marker='o', linewidth=2.2, label=record['layout'] + mark)
                        available.append((speed, layout, mark))
                    positions = []
                    ordered = sorted(available)
                    for speed, _, _ in ordered:
                        positions.append(max(speed, positions[-1] + .10) if positions else speed)
                    shift = sum(y - item[0] for y, item in zip(positions, ordered)) / max(1, len(ordered))
                    for y, (speed, layout, mark) in zip(positions, ordered):
                        ax.annotate(f'{speed:.2f}×{mark}', (4, speed), xytext=(4.08, y - shift), textcoords='data',
                                    color=COLORS[layout], fontsize=9, va='center',
                                    arrowprops=dict(arrowstyle='-', color=COLORS[layout], linewidth=.65))
                    missing = [r['layout'] + ': ' + ('no shared PASS kernel' if r['status'] == 'No shared PASS kernel' else 'no measured endpoint')
                               for r in subset if r['status'] != 'PASS']
                    if missing:
                        ax.text(.03, .03, '\n'.join(missing), transform=ax.transAxes, fontsize=8, va='bottom', color='.4')
                    ax.plot([2, 4], [1, 2], '--', color='.55', linewidth=1.3, label='Ideal (2×)')
                    ax.set_title(f'{ratio} vector bytes / lane\n{tag2} → {tag4}', fontsize=11)
                    ax.set_xticks([2, 4]); ax.set_xlim(1.8, 4.65); ax.set_xlabel('Number of lanes')
                    ax.grid(color='.9'); ax.legend(frameon=False, fontsize=8, loc='upper left')
                for ax in axes: ax.set_ylim(0, max_speed)
                axes[0].set_ylabel('Speedup relative to 2 lanes (higher is better)')
                title = 'Best-per-architecture scaling' if kind == 'retuned' else 'Fixed-kernel scaling (best shared kernel on 2 lanes)'
                fig.suptitle(f'dInput: {title} — {layer}', fontsize=15)
                note = ('Kernel and LMUL may change between architectures.' if kind == 'retuned' else
                        'Same binary, kernel and LMUL at both points. † Best 2-lane kernel with PASS on both endpoints.')
                fig.supxlabel(note + '\n‡ One endpoint has only a passing small baseline control; optimized candidates timed out.\n'
                              'VLEN / (8 × lanes) is constant. VLEN and AXI width also scale; lane effects are not isolated. FP32 · batch 32.', fontsize=9)
                save(fig, f'02_scaling_{kind}_{layer}', 'Scaling at constant vector bytes per lane', pdf)

        for layer in LAYERS:
            for layout in LAYOUTS:
                fig, axes = plt.subplots(2, 3, figsize=(18, 10.2), layout='constrained')
                subset = [r for r in lmul_records if r['layer'] == layer and r['layout'] == NAMES[layout]]
                limit = max(r['cycles'] for r in subset if r['cycles'] != '') / 1e6 * 1.15
                for ax, tag in zip(axes.flat, TAGS):
                    for y, m in enumerate(LMULS):
                        record = next(r for r in subset if r['bitstream'] == tag and r['lmul'] == m)
                        row = best([r for r in groups[layer, layout, tag] if r['lmul'] == m])
                        if row:
                            value = row['cycles'] / 1e6
                            ax.barh(y, value, height=.76, color=COLORS[layout], alpha=.22)
                            note = ' · baseline control' if record['baseline_only'] else ''
                            text = recipe(row) + f'\n{row["mode_label"]} · {row["registers"]} VR · {value:.2f} M cycles' + note
                            if record['timeout_or_trap']:
                                text += f' · {record["timeout_or_trap"]} timeout'
                            ax.text(.025 * limit, y, text, ha='left', va='center', fontsize=8.5, linespacing=1.5)
                        else:
                            label = record['status']
                            if record['timeout_or_trap']: label += f' ({record["timeout_or_trap"]})'
                            ax.text(.025 * limit, y, label, color='.45', va='center', fontsize=9)
                    ax.set_title(tag.replace('_', ' / '), fontsize=12)
                    ax.set_yticks(range(4), ['m1', 'm2', 'm4', 'm8'])
                    ax.set_xlim(0, limit); ax.set_ylim(3.65, -.65)
                    ax.set_xlabel('Kernel cycles (millions; lower is better)'); ax.grid(axis='x', color='.9')
                fig.suptitle(f'dInput: best unroll configuration per LMUL — {NAMES[layout]} — {layer}', fontsize=16)
                fig.supxlabel('U(n,c,h,w): explicit batch / output-channel / spatial unroll factors. Uk=1; 3×3 filter expansion is fixed.\n'
                              'VR: physical vector registers. Highest-performance valid PASS in each measured LMUL; controls are identified.\n'
                              'No VL gain: eligibility filter. Not run: excluded by execution policy. Includes earlier valid m1/V512 results. FP32 · batch 32.', fontsize=9)
                save(fig, f'03_best_unroll_{layout}_{layer}', 'Best unroll configuration per LMUL', pdf)

    write_csv('best_kernel_by_architecture.csv', best_records)
    write_csv('best_unroll_per_lmul.csv', lmul_records)
    write_csv('scaling_comparisons.csv', scaling)
    top5 = []
    for layer in LAYERS:
        for layout in LAYOUTS:
            for tag in TAGS:
                for rank, row in enumerate(sorted(groups[layer, layout, tag], key=lambda r: (r['cycles'], r['name']))[:5], 1):
                    top5.append(dict(rank=rank, **table_record(layer, layout, tag, row)))
    write_csv('top5_kernel_measurements.csv', top5)
    write_csv('all_valid_measurements.csv', rows)
    input_paths = [_ws.resource(SOURCE / filename) for filename in ('measurements.csv', 'selection.json', 'images.json', 'execution_policy.json', 'coverage.json')]
    manifest = dict(generated=datetime.datetime.now().astimezone().isoformat(timespec='seconds'),
                    generator=str(_ws.relative(_ws.resource(Path(__file__)), ROOT)), generator_sha256=digest(_ws.resource(Path(__file__))),
                    input_hashes={str(_ws.relative(p, ROOT)): digest(p) for p in input_paths},
                    evidence_hashes={str(_ws.relative(p, ROOT)): digest(p) for p in sorted(raw_paths)},
                    batch=32, datasets=1, precision='FP32', clock_hz=50000000,
                    cycle_metric='kernel-only hardware cycles; setup and packing excluded',
                    pass_measurements=len(rows), active_policy_passes=sum(r['active_policy'] for r in rows),
                    retained_policy_excluded_passes=sum(not r['active_policy'] for r in rows),
                    isolated_timeouts_or_traps=len(timeouts),
                    measured_architecture_layout_layer_groups=sum(r['status'] == 'PASS' for r in best_records),
                    possible_architecture_layout_layer_groups=len(best_records),
                    historical_duplicate_suites=historical, policy=policy,
                    architectures={t: architecture(t) for t in TAGS}, core_plot_count=len(artifacts), artifacts=artifacts)
    assert len(artifacts) == 12 and len(best_records) == 36 and len(lmul_records) == 144 and len(scaling) == 36
    (_ws.resource(OUT / 'manifest.json')).write_text(json.dumps(manifest, indent=2) + '\n')
    write_tables(best_records, lmul_records, scaling, rows, timeouts)
    lines = ['# dInput FPGA presentation plots', '',
             '[All 12 plots (PDF)](DINPUT_PRESENTATION_PLOTS.pdf) · [Tables](TABLES.md) · [Download bundle](DINPUT_PRESENTATION.zip)', '',
             'FP32 · batch 32 · one dataset · 50 MHz · kernel-only hardware cycles. English labels throughout.', '',
             f'Uses all **{len(rows)} verified PASS measurements** from the single-kernel protocol, including the five earlier m1/V512 results.',
             'All measured cases in older harnesses are duplicates; current single-kernel timings supersede them. No FPGA access is performed.', '',
             '## Interpretation', '',
             '- Best kernels are the fastest measured PASS, not proven exhaustive optima.',
             '- The active suite has 350 PASS and 16 timeouts. Historical excluded m1/V512 adds five PASS and 21 timeouts; it is included here.',
             '- Four architecture/layout/layer cells at V8192 have no measured kernel: NCHW and NHWC in both layers. Missing bars are not zeros.',
             '- NCHW conv2_2 on L4/V512 and L4/V2048 has only a passing small baseline control. V512 has three timeouts and 11 unrun optimized m1 candidates; V2048 has 14 timeouts.',
             '- Unroll factors U(n,c,h,w) describe vector register blocking; Uk=1 and the filter expansion are fixed.',
             '- Constant vector bytes per lane = VLEN / (8 × lanes): paired ratios are 16, 64 and 256 bytes/lane.',
             '- Retuned scaling selects each endpoint independently. Fixed scaling uses the fastest 2-lane kernel having PASS on both endpoints, holding its binary and LMUL fixed.',
             '- Scaling is cycles(2 lanes) / cycles(4 lanes), with an ideal reference of 2×. VLEN and AXI width also scale, so lane effects are not isolated.',
             '- Fixed-kernel NCHW conv2_2 scaling at 16 bytes/lane is unavailable: the endpoints have no shared passing kernel.',
             '- A timeout is a missing timing under the 10-second program limit, not an assigned kernel time or a numerical FAIL.', '',
             '## Figures', '', '| Category | Plot | PNG | PDF | SVG |', '|---|---|---|---|---|']
    for a in artifacts:
        s = a['stem']; lines.append(f'| {a["category"]} | {a["title"]} | [PNG]({s}.png) | [PDF]({s}.pdf) | [SVG]({s}.svg) |')
    lines += ['', '## Data and reproduction', '',
              '- [36 architecture/layout/layer cells](best_kernel_by_architecture.csv)',
              '- [144 architecture/layout/layer/LMUL cells](best_unroll_per_lmul.csv)',
              '- [36 retuned/fixed scaling comparisons](scaling_comparisons.csv)',
              '- [Top five passing kernels per cell](top5_kernel_measurements.csv)',
              '- [All 355 valid measurements used](all_valid_measurements.csv)',
              '- [Source hashes, verified evidence and figure inventory](manifest.json)', '',
              'Reproduce from the repository root:', '', '```sh',
              'PYTHONDONTWRITEBYTECODE=1 python fpga/plot_dinput_presentation.py', '```', '']
    (_ws.resource(OUT / 'README.md')).write_text('\n'.join(lines))
    with zipfile.ZipFile(_ws.resource(OUT / 'DINPUT_PRESENTATION.zip'), 'w', compression=zipfile.ZIP_DEFLATED) as bundle:
        for path in sorted(_ws.iterdir(OUT)):
            if path.is_file() and path.suffix in ('.pdf', '.png', '.svg', '.csv', '.json', '.md'):
                bundle.write(path, arcname=path.name)
        bundle.write(_ws.resource(Path(__file__)), arcname='plot_dinput_presentation.py')
    print(json.dumps({k: manifest[k] for k in ('pass_measurements', 'retained_policy_excluded_passes',
          'isolated_timeouts_or_traps', 'measured_architecture_layout_layer_groups', 'core_plot_count')}, indent=2))
    print('Wrote', OUT)


def write_tables(best_records, lmul_records, scaling, rows, timeouts):
    lines = ['# dInput FPGA result tables', '',
             'FP32 · batch 32 · one dataset · 50 MHz. Kernel-only cycles; lower is better.',
             'Includes all valid single-kernel measurements, including the five earlier m1/V512 results.', '',
             '## Measurement coverage (all recorded cases)', '',
             '| Architecture | PASS | Timeout / trap | Not run | Eligible inventory |',
             '|---|---:|---:|---:|---:|']
    for tag in TAGS:
        subset = [r for r in best_records if r['bitstream'] == tag]
        lines.append(f'| {tag} | {sum(r["passed"] for r in subset)} | '
                     f'{sum(r["timeout_or_trap"] for r in subset)} | {sum(r["unmeasured"] for r in subset)} | '
                     f'{sum(r["eligible"] for r in subset)} |')
    lines += ['', '## Best measured kernel by architecture and layout', '',
              '* = eligible candidates timed out or were not run. † = only a small baseline control passed.', '']
    for layer in LAYERS:
        lines += [f'### {layer}', '', '| Architecture | Layout | Best kernel | LMUL | Registers | Cycles | Kernel ms | PASS candidates |',
                  '|---|---|---|---:|---:|---:|---:|---:|']
        for r in best_records:
            if r['layer'] != layer: continue
            mark = ('*' if r['timeout_or_trap'] or r['unmeasured'] else '') + ('†' if r['baseline_only'] else '')
            cycles = f'{r["cycles"]:,}{mark}' if r['cycles'] != '' else r['status']
            ms = f'{r["milliseconds"]:.3f}' if r['milliseconds'] != '' else '—'
            lines.append(f'| {r["bitstream"]} | {r["layout"]} | {r["kernel"] or "—"} | {r["lmul"] or "—"} | '
                         f'{r["registers"] or "—"} | {cycles} | {ms} | {r["passed"]} |')
        lines.append('')
    for kind in ('retuned', 'fixed'):
        lines += [f'## {"Best-per-architecture" if kind == "retuned" else "Fixed-kernel"} scaling', '',
                  '| Layer | Bytes / lane | Layout | 2-lane kernel | 4-lane kernel | Speedup | Note |',
                  '|---|---:|---|---|---|---:|---|']
        for r in scaling:
            if r['comparison'] != kind: continue
            speed = f'{r["speedup_2_to_4"]:.3f}×' if r['status'] == 'PASS' else '—'
            note = r['status'] if r['status'] != 'PASS' else '; '.join(
                text for flag, text in [(r['restricted_to_shared_kernels'], 'best shared kernel'),
                                       (r['baseline_only_endpoint'], 'baseline-only endpoint')] if flag)
            lines.append(f'| {r["layer"]} | {r["vector_bytes_per_lane"]} | {r["layout"]} | '
                         f'{r["baseline_kernel"] or "—"} | {r["target_kernel"] or "—"} | {speed} | {note} |')
        lines.append('')
    lines += ['## Best unroll per LMUL', '', 'U = (n,c,h,w), Uk=1. VR = physical vector registers.', '']
    for layer in LAYERS:
        for layout in NAMES.values():
            lines += [f'### {layout} / {layer}', '', '| Architecture | LMUL | Unroll U | Mode | VR | Cycles | PASS | Timeout / trap | Status |',
                      '|---|---:|---|---|---:|---:|---:|---:|---|']
            for r in lmul_records:
                if r['layer'] != layer or r['layout'] != layout: continue
                factors = '(' + ','.join(str(r['U' + a]) for a in ('n', 'c', 'h', 'w')) + ')' if r['kernel'] else '—'
                cycles = f'{r["cycles"]:,}' if r['cycles'] != '' else '—'
                note = r['status'] + ('; baseline control only' if r['baseline_only'] else '')
                lines.append(f'| {r["bitstream"]} | {r["lmul"]} | {factors} | {r["mode"] or "—"} | '
                             f'{r["registers"] or "—"} | {cycles} | {r["passed"]} | {r["timeout_or_trap"]} | {note} |')
            lines.append('')
    lines += ['[Plots and methodology](README.md) · [Top-five tables as CSV](top5_kernel_measurements.csv)', '']
    (_ws.resource(OUT / 'TABLES.md')).write_text('\n'.join(lines))


if __name__ == '__main__':
    # Default report now uses the completed whole-layer sweep. The historical
    # kernel-only functions above are retained for interpreting older artifacts.
    from plot_backward_presentation import Report
    Report('dinput').generate()

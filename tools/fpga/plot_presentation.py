#!/usr/bin/env python3
"""Presentation plots from captured FPGA data; never accesses the board."""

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

from collections import defaultdict
import csv
import hashlib
import json
from workspace_paths import os
from pathlib import Path
import re

os.environ.setdefault('MPLCONFIGDIR', '/tmp/conv_matplotlib')
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.backends.backend_pdf import PdfPages
import numpy as np

HERE = _ws.resource(_workspace_root / 'tools/fpga')
SOURCE = _ws.resource(_workspace_root / 'results/conv/fpga/results/latest_kernel_measurements.csv')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/results/plots')
LAYERS = ('conv1_2', 'conv2_2')
FAMILIES = ('flat', 'nchw', 'nchwc')
NAMES = dict(flat='Flat', nchw='NCHW', nchwc='NCHWc')
COLORS = dict(flat='#0072B2', nchw='#D89000', nchwc='#009E73')
TAGS = ('L2_V256', 'L2_V1024', 'L2_V4096', 'L4_V512', 'L4_V2048', 'L4_V8192')
PAIRS = ((16, 'L2_V256', 'L4_V512'), (64, 'L2_V1024', 'L4_V2048'),
         (256, 'L2_V4096', 'L4_V8192'))


def write_csv(name, rows):
    with (_ws.resource(OUT / name)).open('w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]))
        w.writeheader()
        w.writerows(rows)


def architecture(tag):
    lanes, vlen = map(int, re.fullmatch(r'L(\d+)_V(\d+)', tag).groups())
    return dict(lanes=lanes, vlen_bits=vlen, vector_bytes_per_lane=vlen // (8 * lanes),
                axi_width_bits=32 * lanes)


def enrich(row):
    name = row['kernel']
    lmul = int(re.search(r'_m([1248])(?:_|$)', name)[1])
    family = row['family']
    block = ''
    if family == 'nchwc':
        b, p, q = re.search(r'_B(\d+)_p(\d+)q(\d+)_', name).groups()
        block = int(b)
        mode = 'double buffer' if name.endswith('_db') else 'single buffer'
        recipe = f'B={b}; block(p,q)=({p},{q})\n{mode}'
    else:
        mode = 'slides' if name.endswith('_sl') else 'loads'
        if name.startswith('g_'):
            dims = ('k', 'c', 'r', 's') if family == 'flat' else ('k', 'p', 'c')
            values = [re.search(r'_' + d + r'(\d+)', name)[1] for d in dims]
            recipe = f'G: U({",".join(dims)})=({",".join(values)})\n{mode}'
        else:
            dims = ('k', 'c') if family == 'flat' else ('k', 'p', 'c')
            u = re.search(r'_u(\d+)_', name)
            if u:
                values = [re.search(r'_' + d + r'(\d+)', name)[1] for d in dims]
                schedule = 'identity' if name.startswith('p_id_') else 'scheduled'
                recipe = f'P: {schedule}; tile({",".join(dims)})=({",".join(values)}); u={u[1]}\n{mode}'
            else:
                recipe = f'P: {name.removeprefix("p_")}\n{mode}'
    return dict(row, **architecture(row['bitstream']), lmul=lmul, block=block,
                origin='Pluto' if name.startswith('p_') else 'Generated',
                mode=mode, recipe=recipe, cycles=int(row['cycles_data0']))


def winner(rows):
    return min(rows, key=lambda r: (r['cycles'], r['kernel']))


def record(row, **extra):
    return dict(layer=row['layer'], layout=NAMES[row['family']], bitstream=row['bitstream'],
                lanes=row['lanes'], vlen_bits=row['vlen_bits'],
                vector_bytes_per_lane=row['vector_bytes_per_lane'], axi_width_bits=row['axi_width_bits'],
                lmul=row['lmul'], block=row['block'], kernel=row['kernel'], origin=row['origin'],
                mode=row['mode'], recipe=row['recipe'].replace('\n', '; '),
                cycles_data0=row['cycles'], binary_md5=row['binary_md5'],
                source_file=row['source_file'], **extra)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    rows = [enrich(r) for r in csv.DictReader(SOURCE.open())]
    passed = [r for r in rows if r['result'] == 'PASS' and r['reference'] == 'ok'
              and r['benchmark_timing'] == 'True' and r['cycles'] > 0
              and r['measurement_kind'] in ('benchmark', 'dose_aggregate', 'dose_partial')]
    groups, all_groups = defaultdict(list), defaultdict(list)
    for r in rows:
        all_groups[r['layer'], r['family'], r['bitstream']].append(r)
    for r in passed:
        groups[r['layer'], r['family'], r['bitstream']].append(r)
    assert len(groups) == 36
    best = {k: winner(v) for k, v in groups.items()}
    timeouts = list(csv.DictReader((_ws.resource(_workspace_root / 'results/conv/fpga/results/kernel_timeouts.csv')).open()))
    coverage = list(csv.DictReader((_ws.resource(_workspace_root / 'results/conv/fpga/results/dose_coverage.csv')).open()))
    incomplete = {(r['tag'], r['binary']) for r in coverage
                  if r['status'] in ('partial', 'selected_complete')}
    artifacts, lmul_records, scaling_records = [], [], []
    plt.rcParams.update({'font.family': 'DejaVu Sans', 'font.size': 10,
                         'axes.spines.top': False, 'axes.spines.right': False,
                         'axes.axisbelow': True, 'pdf.fonttype': 42, 'svg.fonttype': 'none'})

    def save(fig, stem, category, pdf):
        for ext in ('png', 'pdf', 'svg'):
            fig.savefig(_ws.resource(OUT / f'{stem}.{ext}'), dpi=180, bbox_inches='tight', facecolor='white')
        pdf.savefig(fig, bbox_inches='tight', facecolor='white')
        artifacts.append(dict(stem=stem, category=category, title=fig._suptitle.get_text()))
        plt.close(fig)

    with PdfPages(_ws.resource(OUT / 'FPGA_PRESENTATION_PLOTS.pdf')) as pdf:
        for layer in LAYERS:
            fig = plt.figure(figsize=(15, 9.4), layout='constrained')
            grid = fig.add_gridspec(2, 1, height_ratios=(3.5, 1.7))
            ax = fig.add_subplot(grid[0])
            x = np.arange(len(TAGS))
            for j, family in enumerate(FAMILIES):
                selected = [best[layer, family, t] for t in TAGS]
                bars = ax.bar(x + (j - 1) * .25, [r['cycles'] / 1e6 for r in selected],
                              width=.235, label=NAMES[family], color=COLORS[family])
                labels = [f'{r["cycles"]/1e6:.3f}' + ('*' if any(
                    (t, q['variant']) in incomplete for q in all_groups[layer, family, t]) else '')
                          for t, r in zip(TAGS, selected)]
                ax.bar_label(bars, labels=labels, padding=4, fontsize=9)
            ax.set_xticks(x, [f'{architecture(t)["lanes"]} lanes\nVLEN {architecture(t)["vlen_bits"]} bits' for t in TAGS])
            ax.set_ylabel('Kernel cycles (millions; lower is better)')
            ax.set_ylim(0, max(best[layer, f, t]['cycles'] / 1e6 for f in FAMILIES for t in TAGS) * 1.19)
            ax.axvline(2.5, color='.6', linestyle=':', linewidth=1)
            ax.grid(axis='y', color='.9')
            ax.legend(ncol=3, frameon=False, loc='upper right')
            table_ax = fig.add_subplot(grid[1]); table_ax.axis('off')
            table = table_ax.table(cellText=[[best[layer, f, t]['kernel'] for f in FAMILIES] for t in TAGS],
                                  rowLabels=[t.replace('_', ' / ') for t in TAGS],
                                  colLabels=[NAMES[f] + ' winner' for f in FAMILIES],
                                  loc='center', cellLoc='left', colWidths=[.31] * 3)
            table.auto_set_font_size(False); table.set_fontsize(8); table.scale(1, 1.65)
            for (i, j), cell in table.get_celld().items():
                cell.set_edgecolor('#dddddd')
                if i == 0:cell.set_facecolor('#edf2f5')
            fig.suptitle(f'Best measured kernel by architecture — {layer}', fontsize=17)
            fig.supxlabel('FP32 · dataset 0 · kernel-only cycles; packing/compaction excluded.\n'
                          '* Original candidate table has timeouts or intentionally omitted single-buffer variants.', fontsize=9)
            save(fig, f'01_best_kernel_{layer}', 'Best kernel by architecture', pdf)

        for kind in ('retuned', 'fixed'):
            for layer in LAYERS:
                fig, axes = plt.subplots(1, 3, figsize=(14, 5.4), sharey=True, layout='constrained')
                max_speed = 2.2
                for ax, (ratio, tag2, tag4) in zip(axes, PAIRS):
                    endpoint_labels = []
                    for family in FAMILIES:
                        base, target = best[layer, family, tag2], best[layer, family, tag4]
                        unrestricted_base = base
                        shared_restriction = False
                        if kind == 'fixed':
                            target_map = {r['kernel']: r for r in groups[layer, family, tag4]}
                            shared = [r for r in groups[layer, family, tag2] if r['kernel'] in target_map]
                            assert shared
                            base = winner(shared); target = target_map[base['kernel']]
                            shared_restriction = base['kernel'] != unrestricted_base['kernel']
                            assert base['kernel'] == target['kernel'] and base['lmul'] == target['lmul']
                        speed = base['cycles'] / target['cycles']; max_speed = max(max_speed, speed * 1.18)
                        ax.plot([2, 4], [1, speed], color=COLORS[family], marker='o', linewidth=2.2,
                                label=NAMES[family] + (' †' if shared_restriction else ''))
                        endpoint_labels.append((speed, family))
                        scaling_records.append(dict(layer=layer, layout=NAMES[family], comparison=kind,
                            vector_bytes_per_lane=ratio, baseline_bitstream=tag2, target_bitstream=tag4,
                            baseline_kernel=base['kernel'], target_kernel=target['kernel'],
                            baseline_lmul=base['lmul'], target_lmul=target['lmul'],
                            baseline_cycles=base['cycles'], target_cycles=target['cycles'],
                            speedup_2_to_4=speed, ideal_speedup=2, efficiency=_ws.resource(speed / 2),
                            restricted_to_shared_kernels=shared_restriction,
                            unrestricted_baseline_winner=unrestricted_base['kernel']))
                    ordered = sorted(endpoint_labels)
                    positions = []
                    for speed, _ in ordered:
                        positions.append(max(speed, positions[-1] + .075) if positions else speed)
                    shift = sum(y - item[0] for y, item in zip(positions, ordered)) / len(ordered)
                    for y, (speed, family) in zip(positions, ordered):
                        y -= shift
                        ax.annotate(f'{speed:.2f}×', (4, speed), xytext=(4.08, y), textcoords='data',
                                    color=COLORS[family], fontsize=9, va='center',
                                    arrowprops=dict(arrowstyle='-', color=COLORS[family], linewidth=.65)
                                    if abs(y - speed) > .012 else None)
                    ax.plot([2, 4], [1, 2], '--', color='.55', linewidth=1.3, label='Ideal (2×)')
                    ax.set_title(f'{ratio} vector bytes / lane\n{tag2} → {tag4}', fontsize=11)
                    ax.set_xticks([2, 4]); ax.set_xlim(1.8, 4.55); ax.set_xlabel('Number of lanes')
                    ax.grid(color='.9'); ax.legend(frameon=False, fontsize=8, loc='upper left')
                for ax in axes:ax.set_ylim(.75, max_speed)
                axes[0].set_ylabel('Speedup relative to 2 lanes (higher is better)')
                title = 'Best-per-architecture scaling' if kind == 'retuned' else 'Fixed-kernel scaling (best shared kernel on 2 lanes)'
                fig.suptitle(f'{title} — {layer}', fontsize=15)
                note = ('Kernel and LMUL may change between architectures.' if kind == 'retuned' else
                        'Same kernel and LMUL at both points. † Fastest 2-lane winner is not eligible on 4 lanes; best shared kernel used.')
                fig.supxlabel(note + '\nVector bytes / lane = VLEN / (8 × lanes). VLEN and AXI width scale with lanes. FP32 · dataset 0.', fontsize=9)
                save(fig, f'02_scaling_{kind}_{layer}', 'Scaling at constant vector bytes per lane', pdf)

        def lmul_plot(layer, family, pdf, block=None):
            fig, axes = plt.subplots(2, 3, figsize=(18, 9.5), layout='constrained')
            candidates = {t: [r for r in groups[layer, family, t] if block is None or r['block'] == block] for t in TAGS}
            winners = {(t, m): winner([r for r in candidates[t] if r['lmul'] == m])
                       for t in TAGS for m in (1, 2, 4, 8) if any(r['lmul'] == m for r in candidates[t])}
            limit = max(r['cycles'] / 1e6 for r in winners.values()) * 1.26
            for ax, tag in zip(axes.flat, TAGS):
                for y, m in enumerate((1, 2, 4, 8)):
                    row = winners.get((tag, m))
                    if row:
                        value = row['cycles'] / 1e6
                        ax.barh(y, value, height=.73, color=COLORS[family], alpha=.22)
                        ax.text(.025 * limit, y, row['recipe'], ha='left', va='center', fontsize=8.5,
                                bbox=dict(facecolor='white', edgecolor='none', alpha=.8, pad=1))
                        ax.text(value + .018 * limit, y - .29, f'{value:.3f} M', fontsize=9, weight='bold', va='center')
                        if block is None:lmul_records.append(record(row, comparison='best per LMUL'))
                    else:
                        observed = [r for r in all_groups[layer, family, tag] if r['lmul'] == m and (block is None or r['block'] == block)]
                        timed = [r for r in timeouts if r['bitstream'] == tag and r['binary'].startswith(f'{family}_{layer}')
                                 and int(re.search(r'_m([1248])(?:_|$)', r['kernel'])[1]) == m]
                        label = 'SKIP: no VL gain' if observed and all(r['result'] == 'SKIP' for r in observed) and family == 'nchwc' else 'No measured candidate'
                        if timed:label = 'TIMEOUT: no valid cycle measurement'
                        if not observed and not timed:label = 'Not in measured selection'
                        ax.text(.03 * limit, y, label, color='.45', va='center', fontsize=9)
                ax.set_title(tag.replace('_', ' / '), fontsize=12)
                ax.set_yticks(range(4), ['m1', 'm2', 'm4', 'm8']); ax.invert_yaxis()
                ax.set_xlim(0, limit); ax.set_ylim(3.65, -.65)
                ax.set_xlabel('Kernel cycles (millions; lower is better)'); ax.grid(axis='x', color='.9')
            suffix = f' · B={block}' if block else ' · best B may vary with LMUL' if family == 'nchwc' else ''
            fig.suptitle(f'Best unroll configuration per LMUL — {NAMES[family]} — {layer}{suffix}', fontsize=16)
            fig.supxlabel('G: explicit unroll factors. P: Pluto tile/unroll recipe (u = --ufactor); tile sizes are not actual unroll counts.\n'
                          'NCHWc: B and spatial register block shown. FP32 · dataset 0 · valid PASS candidates only.', fontsize=9)
            stem = f'03_best_unroll_{family}_{layer}' + (f'_B{block}' if block else '')
            save(fig, stem, 'NCHWc block-size appendix' if block else 'Best unroll configuration per LMUL', pdf)

        for layer in LAYERS:
            for family in FAMILIES:lmul_plot(layer, family, pdf)

    with PdfPages(_ws.resource(OUT / 'NCHWC_BLOCK_SIZE_APPENDIX.pdf')) as appendix:
        for layer in LAYERS:
            for block in ((8, 16, 32) if layer == 'conv1_2' else (8, 16, 32, 64)):
                lmul_plot(layer, 'nchwc', appendix, block)

    write_csv('best_kernel_by_architecture.csv', [record(best[k]) for k in sorted(best)])
    write_csv('best_unroll_per_lmul.csv', lmul_records)
    write_csv('scaling_comparisons.csv', scaling_records)
    input_hashes = {str(_ws.relative(p, HERE.parent)): hashlib.sha256(p.read_bytes()).hexdigest()
                    for p in (SOURCE, _ws.resource(_workspace_root / 'results/conv/fpga/results/kernel_timeouts.csv'), _ws.resource(_workspace_root / 'results/conv/fpga/results/dose_coverage.csv'))}
    manifest = dict(source=str(_ws.relative(SOURCE, HERE.parent)), source_sha256=hashlib.sha256(SOURCE.read_bytes()).hexdigest(),
                    input_hashes=input_hashes, generator_sha256=hashlib.sha256(_ws.resource(Path(__file__)).read_bytes()).hexdigest(),
                    dataset=0, cycle_metric='kernel-only hardware cycles', architectures={t: architecture(t) for t in TAGS},
                    core_plot_count=12, appendix_plot_count=7, artifacts=artifacts)
    (_ws.resource(OUT / 'manifest.json')).write_text(json.dumps(manifest, indent=2) + '\n')
    lines = ['# FPGA convolution presentation plots', '',
             '[All 12 main plots (PDF)](FPGA_PRESENTATION_PLOTS.pdf) · [NCHWc block-size appendix (7 pages)](NCHWC_BLOCK_SIZE_APPENDIX.pdf)', '',
             'All labels are in English. FP32, dataset 0, hardware cycles; lower cycles are better. No new board runs were started.',
             'Only PASS results with a valid reference are used. Packing and compaction are excluded. These are best measured kernels, not an exhaustive optimum.', '',
             '## Definitions', '',
             '- **Architecture:** lane count, VLEN in bits, and AXI width (64 bits for 2 lanes; 128 bits for 4 lanes).',
             '- **Constant vector bytes per lane:** VLEN / (8 × lanes). The available pairs are 16, 64 and 256 bytes/lane.',
             '- **Best-per-architecture scaling:** independently select the fastest measured kernel on each architecture. Both kernel and LMUL can change.',
             '- **Fixed-kernel scaling:** select the fastest 2-lane kernel among those with PASS on both paired architectures, then hold its kernel, LMUL, mode and block size fixed.',
             '  Two NCHWc pairs need this shared-kernel restriction because the unrestricted 2-lane winner becomes SKIP under the no-VL-gain policy on 4 lanes. They are marked †.',
             '- Scaling is cycle(2 lanes) / cycle(4 lanes); the ideal reference is 2×. VLEN and AXI width also scale, so this is architecture scaling rather than an isolated lane-count effect.',
             '- **Unroll comparison:** reselect the best configuration inside each LMUL and architecture. NCHWc main plots also optimize B; the appendix holds B fixed.',
             '- **Pluto labels:** tile choices and --ufactor describe the recipe. A tile factor is not automatically an actual unroll factor; different bodies/tails can have different unrolling.',
             '- Timeout, SKIP, and unselected configurations have no invented cycle values. Missing bars explain why.',
             '- NCHWc uses the latest bias-copy measurements, including already collected single-buffer variants; remaining single-buffer variants were intentionally omitted.',
             '- The new scheduler NCHWc kernels have no FPGA measurements and are excluded. Conv2_2 Flat/NCHW use the 100 recipes transferred from conv1_2.', '',
             '## Plot files', '', '| Category | Plot | PNG | PDF | SVG |', '|---|---|---|---|---|']
    for a in artifacts:
        s = a['stem']; lines.append(f'| {a["category"]} | {a["title"]} | [PNG]({s}.png) | [PDF]({s}.pdf) | [SVG]({s}.svg) |')
    lines += ['', '## Exact plotted data and provenance', '',
              '- [36 architecture/layout/layer winners](best_kernel_by_architecture.csv)',
              '- [Best configuration within each measured LMUL](best_unroll_per_lmul.csv)',
              '- [36 scaling comparisons, chosen kernels and speedups](scaling_comparisons.csv)',
              '- [Input hash, architecture definitions and figure inventory](manifest.json)', '']
    (_ws.resource(OUT / 'README.md')).write_text('\n'.join(lines))
    print(f'Wrote {len(artifacts)} figures in PNG/PDF/SVG, 2 PDF collections, and plotted CSV data to {OUT}')


if __name__ == '__main__':
    main()

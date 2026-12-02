#!/usr/bin/env python3
"""Plot recorded forward kernel cycles inside training vs standalone harness."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'networks/pluto_unroll_flow/minivggnet'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import csv
import hashlib
import json
from workspace_paths import os
from pathlib import Path

os.environ.setdefault('MPLCONFIGDIR', '/tmp/conv_matplotlib')
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Patch
import numpy as np

HERE = _ws.resource(_workspace_root / 'networks/minivggnet')
SOURCE = _ws.resource(_workspace_root / 'networks/minivggnet/results')
OUT = _ws.resource(_workspace_root / 'networks/minivggnet/results/plots')
TAGS = ('L2_V256', 'L2_V1024', 'L4_V512', 'L4_V2048')
LAYOUTS = ('flat', 'nchw', 'nhwc')
LAYERS = ('conv1_2', 'conv2_2')
NAMES = dict(flat='Flat', nchw='NCHW', nhwc='NHWC')


def main():
    OUT.mkdir(exist_ok=True)
    calls_path = _ws.resource(SOURCE / 'network_fwd_calls.csv')
    summary_path = _ws.resource(SOURCE / 'network_fwd.csv')
    calls = {(r['bitstream'], r['layout'], r['layer']): r for r in csv.DictReader(calls_path.open())
             if r['run'] == 'round1' and r['image'] == '1' and r['config'] == 'batch2_he_uniform'}
    summary = {(r['bitstream'], r['layout'], r['layer']): r for r in csv.DictReader(summary_path.open())}
    assert len(calls) == len(summary) == 24
    rows = []
    for layer in LAYERS:
        for tag in TAGS:
            for layout in LAYOUTS:
                call, s = calls[tag, layout, layer], summary[tag, layout, layer]
                initial, training = int(call['isolated_kernel_cycles_data0']), int(call['kernel_cycles'])
                assert call['kernel'] == s['kernel'] and initial == int(s['isolated_cycles_data0'])
                assert s['code_identical'] == 'True'
                assert int(call['total_cycles']) == training + int(call['pad_cycles']) + int(call['compaction_cycles'] or 0)
                console = _ws.resource(HERE / call['console'])
                assert console.is_file() and call['kernel'] in console.read_text()
                rows.append(dict(bitstream=tag, layout=layout, layer=layer, kernel=call['kernel'],
                     standalone_cycles=initial, training_kernel_cycles=training,
                     delta_percent=100 * (training / initial - 1),
                     training_pad_cycles=int(call['pad_cycles']),
                     training_compaction_cycles=int(call['compaction_cycles'] or 0),
                     training_pad_kernel_compact_cycles=int(call['total_cycles']),
                     verify=s['verify'], max_abs_diff=s['max_abs_diff'],
                     run='round1', batch=2, image=1, machine_code_identical=True,
                     console=str(_ws.relative(console, HERE.parent))))
    with (_ws.resource(OUT / 'forward_training_vs_standalone.csv')).open('w', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=list(rows[0])); writer.writeheader(); writer.writerows(rows)

    plt.rcParams.update({'font.family': 'DejaVu Sans', 'font.size': 10,
                         'axes.spines.top': False, 'axes.spines.right': False,
                         'axes.axisbelow': True, 'pdf.fonttype': 42, 'svg.fonttype': 'none'})
    fig, axes = plt.subplots(2, 1, figsize=(15, 9), layout='constrained')
    x = np.arange(12)
    for ax, layer in zip(axes, LAYERS):
        selected = [r for r in rows if r['layer'] == layer]
        standalone = [r['standalone_cycles'] / 1e6 for r in selected]
        training = [r['training_kernel_cycles'] / 1e6 for r in selected]
        ax.bar(x - .19, standalone, width=.36, color='#0072B2', label='Initial standalone benchmark')
        bars = ax.bar(x + .19, training, width=.36, color='#E69F00', label='Inside MiniVGGNet training (image 1)')
        for bar, row in zip(bars, selected):
            mark = ''
            if row['verify'] != 'PASS':
                bar.set_edgecolor('#B22222'); bar.set_hatch('///'); bar.set_linewidth(1.3); mark = '*'
            ax.text(bar.get_x() + bar.get_width() / 2, bar.get_height() + .045,
                    f'{row["delta_percent"]:+.1f}%{mark}', ha='center', va='bottom', fontsize=8.5)
        ax.set_title(layer, fontsize=13)
        ax.set_ylabel('Kernel cycles (millions)')
        ax.set_xticks(x, [f'{NAMES[r["layout"]]}\n{r["bitstream"].replace("_", " / ")}' for r in selected], fontsize=8.5)
        ax.set_ylim(0, max(standalone + training) * 1.17)
        ax.grid(axis='y', color='.9')
        for boundary in (2.5, 5.5, 8.5): ax.axvline(boundary, color='.65', linewidth=.8, linestyle=':')
    handles, labels = axes[0].get_legend_handles_labels()
    handles.append(Patch(facecolor='#E69F00', edgecolor='#B22222', hatch='///'))
    labels.append('* Run has a layer VERIFY failure (timing only)')
    axes[0].legend(handles, labels, frameon=False, fontsize=9, ncol=3, loc='upper right')
    fig.suptitle('Forward kernel cycles: standalone vs inside MiniVGGNet training', fontsize=17)
    fig.supxlabel('FP32 · 50 MHz · same kernel machine code · cycles per image; labels show change vs standalone.\n'
                  'Kernel calls only: padding, compaction and layout/weight preparation excluded. Training uses image 1 of batch 2.\n'
                  'These are conv1_2 / conv2_2 timings within the network, not total network-forward or full training-step cycles.', fontsize=9)
    for ext in ('png', 'pdf', 'svg'):
        fig.savefig(_ws.resource(OUT / ('FORWARD_TRAINING_VS_STANDALONE.' + ext)), dpi=180, bbox_inches='tight', facecolor='white')
    plt.close(fig)
    hashes = {str(_ws.relative(p, HERE.parent)): hashlib.sha256(p.read_bytes()).hexdigest()
              for p in (calls_path, summary_path, _ws.resource(Path(__file__)))}
    (_ws.resource(OUT / 'forward_training_vs_standalone_manifest.json')).write_text(json.dumps(dict(
        input_hashes=hashes, metric='kernel-only cycles per image', standalone_dataset=0,
        training_run='round1', training_batch=2, training_image=1, rows=len(rows),
        flagged_verify_failures=sum(r['verify'] != 'PASS' for r in rows),
        whole_network_forward_cycles_available=False, full_training_step_cycles_available=False), indent=2) + '\n')
    lines = ['# Forward kernels inside training vs standalone', '',
             '[PNG](FORWARD_TRAINING_VS_STANDALONE.png) · [PDF](FORWARD_TRAINING_VS_STANDALONE.pdf) · [SVG](FORWARD_TRAINING_VS_STANDALONE.svg)', '',
             'The initial measurements are the isolated FPGA harness, dataset 0. The training-context measurements',
             'are the same kernel functions inside MiniVGGNet, round1, image 1 of batch 2, FP32, 50 MHz.',
             'This uses a fixed image index throughout, not the fastest rerun. Machine code is identical in all 24 comparisons.', '',
             'Only the conv1_2 and conv2_2 kernel calls are timed. Padding, compaction, weight packing and layout conversion',
             'are outside this plotted metric. These are not complete network-forward or training-step cycle counts.',
             'The full training step was compiled, but collection stopped after the forward report.', '',
             'Three round1 runs have a layer VERIFY failure. Their timings are explicitly hatched and starred,',
             'and should not be interpreted as validated end-to-end performance. See [the diagnosis](../../VERIFY_FAILURES.md).', '',
             '| Architecture | Layout | Layer | Standalone cycles | Training kernel cycles | Change | VERIFY |',
             '|---|---|---|---:|---:|---:|---|']
    for r in rows:
        lines.append(f'| {r["bitstream"]} | {NAMES[r["layout"]]} | {r["layer"]} | {r["standalone_cycles"]:,} | '
                     f'{r["training_kernel_cycles"]:,} | {r["delta_percent"]:+.2f}% | {r["verify"]} |')
    lines += ['', '[Exact plotted CSV and preprocessing components](forward_training_vs_standalone.csv).',
              'Reproduce: `python vggnet_fwd/plot_training_vs_standalone.py` from the repository root.', '']
    (_ws.resource(OUT / 'TRAINING_VS_STANDALONE.md')).write_text('\n'.join(lines))
    print('Wrote one figure (PNG/PDF/SVG), 24 exact comparisons and a provenance manifest to', OUT)


if __name__ == '__main__': main()

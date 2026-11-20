#!/usr/bin/env python3
"""Plot dInput N32 cycles normalized to 32 identical-size forward convolutions."""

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

import csv
import hashlib
import json
from workspace_paths import os
from pathlib import Path

OUT = _ws.resource(_workspace_root / 'experiments/fpga/dinput_forward_unroll')
TAGS = ('L2_V256', 'L2_V1024', 'L2_V4096', 'L4_V512', 'L4_V2048', 'L4_V8192')
LAYOUTS = ('flat', 'nchw', 'nhwc')
COLORS = dict(flat='#0072B2', nchw='#D89000', nhwc='#009E73')


def main():
    source = _ws.resource(OUT / 'forward_transfer_comparisons.csv')
    signature = hashlib.sha256(source.read_bytes() + _ws.resource(Path(__file__)).read_bytes()).hexdigest()
    record = _ws.resource(OUT / 'batch32_scaling_plot.json')
    if record.exists() and json.loads(record.read_text()).get('signature') == signature:
        return
    rows = list(csv.DictReader(source.open()))
    assert len(rows) == 36
    os.environ.setdefault('MPLCONFIGDIR', '/tmp/conv_matplotlib')
    import matplotlib
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    import numpy as np
    plt.rcParams.update({'font.family': 'DejaVu Sans', 'font.size': 10,
                         'axes.spines.top': False, 'axes.spines.right': False,
                         'axes.axisbelow': True, 'pdf.fonttype': 42, 'svg.fonttype': 'none'})
    fig, axes = plt.subplots(2, 1, figsize=(13, 8.2), layout='constrained')
    x = np.arange(len(TAGS))
    measured = [r for r in rows if r['normalized_batch_ratio']]
    maximum = max([1.0] + [float(r['normalized_batch_ratio']) for r in measured]) * 1.2
    for ax, layer in zip(axes, ('conv1_2', 'conv2_2')):
        for j, layout in enumerate(LAYOUTS):
            label_used = False
            for i, tag in enumerate(TAGS):
                row = next(r for r in rows if (r['tag'],r['layout'],r['layer']) == (tag,layout,layer))
                position = x[i] + (j - 1) * .25
                if row['normalized_batch_ratio']:
                    value = float(row['normalized_batch_ratio'])
                    ax.bar(position, value, width=.235, color=COLORS[layout],
                           label={'flat':'Flat','nchw':'NCHW','nhwc':'NHWC'}[layout] if not label_used else None)
                    label_used = True
                    ax.text(position, value + maximum * .013, f'{value:.3f}', ha='center', fontsize=8.5)
                else:
                    status = 'T' if 'TIMEOUT' in row['status'] else 'F' if 'FAIL' in row['status'] else 'P'
                    ax.text(position, maximum * .02, status, color='.5', ha='center', va='bottom', fontsize=8)
        ax.axhline(1, color='.4', linestyle='--', linewidth=1.2, label='Ideal: 32× total cycles')
        ax.set_title(layer)
        ax.set_ylabel('dInput cycles / (32 × forward cycles)')
        ax.set_xticks(x, [t.replace('_', ' / ') for t in TAGS])
        ax.set_xlim(-.6, len(TAGS)-.4)
        ax.set_ylim(0, maximum); ax.grid(axis='y', color='.9')
        ax.axvline(2.5, color='.6', linestyle=':', linewidth=.8)
        ax.legend(ncol=4, frameon=False, fontsize=8.5, loc='upper left')
    fig.suptitle(f'dInput batch scaling with forward-winner unrolls · {len(measured)}/36 valid comparisons', fontsize=15)
    fig.supxlabel('FP32 · dInput batch 32 vs forward batch 1 · matched dimensions, LMUL and unroll factors · kernel-only cycles.\n'
                  '1.000 = exactly 32× cycles. P = pending; T = timeout; F = numerical failure (no timing plotted).\n'
                  'Factors are transferred to the current dInput schedule; NHWC reduction-loop order differs from forward.', fontsize=8.5)
    for ext in ('png', 'pdf', 'svg'):
        fig.savefig(_ws.resource(OUT / ('BATCH32_SCALING.' + ext)), dpi=180, bbox_inches='tight', facecolor='white')
    plt.close(fig)
    record.write_text(json.dumps(dict(signature=signature, valid_comparisons=len(measured), total=36,
        ideal_normalized_ratio=1, metric='dInput N32 cycles / (32 * forward N1 cycles)',
        source=str(_ws.relative(source, OUT.parent.parent))), indent=2) + '\n')


if __name__ == '__main__': main()

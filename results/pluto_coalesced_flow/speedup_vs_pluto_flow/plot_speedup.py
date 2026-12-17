#!/usr/bin/env python3
"""Speedup of pluto_coalesced_flow (v1) over pluto_flow, every kernel cell of conv1_1, conv1_2, conv2_1, conv2_2.

Both flows run the same polycc command per cell; only scalar.c differs (loop coalescing), so the speedup is the
effect of the coalesced schedule plus its RVV lowering. Speedup = best pluto_flow cycles / best coalesced cycles per
(layer, cell, bitstream), PASS or NO_CHECK (horizontal dW: Spike-checked), board ZCU102, L2_V1024 and L4_V2048.
Cycles: whole-cell total with packing (pluto_flow: total_with_packing_cycles or cycles; coalesced:
total_with_packing, or total where the cell has no packing).

Inputs: ../../pluto_flow/<layer>/fpga_measurements.csv and coalesced_v1_status_20261216.csv (status.json of the
coroni run root ~/pluto_work_runs/pluto_coalesced_audit_20261210, fetched 2026-12-16).
Outputs: speedup_table.csv, overview.{png,pdf}, <layer>.{png,pdf}.
"""
import csv
import math
from pathlib import Path

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.colors import LinearSegmentedColormap, TwoSlopeNorm
from matplotlib.lines import Line2D

HERE = Path(__file__).resolve().parent
RESULTS = HERE.parents[1]
LAYERS = ('conv1_1', 'conv1_2', 'conv2_1', 'conv2_2')
TAGS = ('L2_V1024', 'L4_V2048')
OK = ('PASS', 'NO_CHECK')

# palette (dataviz reference instance; validated: categorical slots 1-2 pass, orange needs visible labels)
SURFACE, TEXT, TEXT2, GRID = '#ffffff', '#191919', '#666666', '#e6e6e6'
SERIES = {'L2_V1024': '#257de0', 'L4_V2048': '#f47230'}
MARKER = {'L2_V1024': 'o', 'L4_V2048': 's'}
DIVERGING = LinearSegmentedColormap.from_list(      # gray exactly at the midpoint (1x)
    'slow_fast', [(0, '#b52a2b'), (0.2, '#ec4647'), (0.38, '#f3a1a1'), (0.5, '#efefef'), (0.62, '#9dc8f7'),
                  (0.78, '#338ced'), (0.9, '#1b64be'), (1, '#0e3d7e')])

ROWS = [
    ('fwd/NHWC', 'fwd NHWC'),
    ('fwd/NCHW', 'fwd NCHW'),
    ('fwd/FLAT', 'fwd FLAT'),
    ('fwd_fused_conv_relu/NHWC', 'fwd conv+ReLU NHWC'),
    ('dInput/NHWC', 'dInput NHWC'),
    ('dInput/NCHW', 'dInput NCHW'),
    ('dInput/FLAT', 'dInput FLAT'),
    ('dWeights_pluto_order/NHWC', 'dW NHWC'),
    ('dWeights_pluto_order/NCHW', 'dW NCHW (lanes στην έξοδο)'),
    ('dWeights_reduction_NCHW', 'dW NCHW horizontal'),
    ('dWeights_reduction_flat', 'dW FLAT horizontal'),
]

# what was coalesced (scalar.c of the coalesced flow; schedule names in conv/pluto_coalesced_flow/minivggnet/
# <layer>/COALESCING_AND_REDUCTION.md: output groups __ reduction groups, letters of one group are one loop)
COALESCING = {
    'fwd/NHWC': 'αναγωγή (r,s,c) → q · έξοδος (n,h)',
    'fwd/NCHW': 'αναγωγή (c,r,s) → q · έξοδος (n,k)',
    'fwd/FLAT': 'καμία συνένωση: ίδιο schedule και κώδικας (έλεγχος)',
    'fwd_fused_conv_relu/NHWC': 'όπως fwd NHWC · μετρήθηκε μόνο το simple',
    'dInput/NHWC': 'αναγωγή (r,s) · έξοδος (n,h)',
    'dInput/NCHW': 'αναγωγή (k,r,s) → q · έξοδος (n,c)',
    'dInput/FLAT': 'έξοδος (n,c) → p · αναγωγή k, r, s χωριστά',
    'dWeights_pluto_order/NHWC': 'έξοδος (r,s) · αναγωγή (n,h,w) → z',
    'dWeights_pluto_order/NCHW': 'έξοδος (k,c) → p, (r,s) → x · ένα k ανά p-tile (uk=1)',
    'dWeights_reduction_NCHW': 'έξοδος (k,c) → p, (r,s) → x',
    'dWeights_reduction_flat': 'έξοδος (k,c) → p, (r,s) → x',
}
OVERRIDE = {
    ('conv2_2', 'dWeights_pluto_order/NHWC'): 'έξοδος (r,s) · αναγωγή (n,h), w χωριστά',
    ('conv1_2', 'dWeights_pluto_order/NCHW'): 'έξοδος (k,c,r) → p, s χωριστά · ένα k ανά p-tile (uk=1)',
    ('conv1_2', 'dWeights_reduction_NCHW'): 'έξοδος (k,c,r) → p, s χωριστά',
    ('conv1_2', 'dWeights_reduction_flat'): 'έξοδος (k,c,r) → p, s χωριστά',
    ('conv1_1', 'dWeights_reduction_flat'): 'έξοδος (k,c,r) → p, s χωριστά',
    ('conv1_1', 'dWeights_pluto_order/NCHW'): 'έξοδος (k,c) → p, (r,s) → x · uk έως 5 (C=3)',
    ('conv1_1', 'fwd/NCHW'): 'αναγωγή (c,r,s) → q · έξοδος (n,k) · 32 output tiles αντί για 4',
}
# reduction passes per output tile, pluto_flow -> coalesced. Non-horizontal cells: COALESCING_AND_REDUCTION.md
# (same Pluto flags as pluto_flow). Horizontal dW: pluto_flow's own tiled.c (--nointratileopt), reduction-tile loop
# iterations (NCHW: upper bound, the skewed tile loops may contain empty iterations).
PASSES = {
    'conv2_2': {'fwd/NHWC': (71, 1), 'fwd/NCHW': (18, 1), 'fwd/FLAT': (18, 18), 'fwd_fused_conv_relu/NHWC': (71, 1),
                'dInput/NHWC': (2, 1), 'dInput/NCHW': (24, 1), 'dInput/FLAT': (24, 1),
                'dWeights_pluto_order/NHWC': (512, 3), 'dWeights_pluto_order/NCHW': (1024, 1),
                'dWeights_reduction_NCHW': ('≤342', 1), 'dWeights_reduction_flat': (115, 1)},
    'conv2_1': {'fwd/NHWC': (35, 1), 'fwd/NCHW': (9, 1), 'fwd/FLAT': (9, 9), 'fwd_fused_conv_relu/NHWC': (35, 1),
                'dInput/NHWC': (2, 1), 'dInput/NCHW': (24, 1), 'dInput/FLAT': (24, 1),
                'dWeights_pluto_order/NHWC': (512, 2), 'dWeights_pluto_order/NCHW': (1024, 1),
                'dWeights_reduction_NCHW': ('≤342', 1), 'dWeights_reduction_flat': (115, 1)},
    'conv1_2': {'fwd/NHWC': (35, 1), 'fwd/NCHW': (9, 1), 'fwd/FLAT': (9, 9), 'fwd_fused_conv_relu/NHWC': (35, 1),
                'dInput/NHWC': (1, 1), 'dInput/NCHW': (12, 1), 'dInput/FLAT': (12, 1),
                'dWeights_pluto_order/NHWC': (2048, 8), 'dWeights_pluto_order/NCHW': (4096, 1),
                'dWeights_reduction_NCHW': ('≤1403', 1), 'dWeights_reduction_flat': (435, 1)},
    'conv1_1': {'fwd/NHWC': (3, 1), 'fwd/NCHW': (1, 1), 'fwd/FLAT': (1, 1), 'fwd_fused_conv_relu/NHWC': (3, 1),
                'dWeights_pluto_order/NHWC': (2048, 8), 'dWeights_pluto_order/NCHW': (4096, 1),
                'dWeights_reduction_NCHW': ('≤1403', 1), 'dWeights_reduction_flat': (435, 1)},
}


# overview rows: one text for all layers, exceptions named
OVERVIEW_TEXT = {
    'fwd/NCHW': 'αναγωγή (c,r,s) → q · έξοδος (n,k) · conv1_1: 32 output tiles αντί για 4',
    'dWeights_pluto_order/NHWC': 'έξοδος (r,s) · αναγωγή (n,h,w) → z (conv2_2: (n,h))',
    'dWeights_pluto_order/NCHW': 'έξοδος (k,c) → p, (r,s) → x (conv1_2: (k,c,r) → p) · uk=1 εκτός conv1_1',
    'dWeights_reduction_NCHW': 'έξοδος (k,c) → p, (r,s) → x (conv1_2: (k,c,r) → p)',
    'dWeights_reduction_flat': 'έξοδος (k,c) → p, (r,s) → x (conv1_x: (k,c,r) → p)',
}


def coalescing(layer, cell):
    return OVERRIDE.get((layer, cell), COALESCING[cell])


def load():
    best = {}

    def keep(key, flow, cycles, variant):
        if cycles and (flow not in best.setdefault(key, {}) or cycles < best[key][flow][0]):
            best[key][flow] = (cycles, variant)

    for layer in LAYERS:
        for r in csv.DictReader((RESULTS / 'pluto_flow' / layer / 'fpga_measurements.csv').open()):
            if r['arch'] in TAGS and r['status'] in OK:
                value = r['total_with_packing_cycles'] or r['cycles']
                keep((layer, r['cell'], r['arch']), 'pluto_flow', int(float(value)) if value else 0, r['variant'])
    for r in csv.DictReader((HERE / 'coalesced_v1_status_20261216.csv').open()):
        if r['bitstream'] in TAGS and r['result'] in OK:
            value = r['total_with_packing'] if r['total_with_packing'] not in ('', 'None') else r['total']
            keep((r['layer'], r['cell'], r['bitstream']), 'coalesced', int(value) if value not in ('', 'None') else 0,
                 r['variant'])
    table = []
    for layer in LAYERS:
        for cell, _ in ROWS:
            for tag in TAGS:
                b = best.get((layer, cell, tag), {})
                if 'pluto_flow' in b and 'coalesced' in b:
                    passes = PASSES[layer].get(cell, ('', ''))
                    table.append(dict(layer=layer, cell=cell, bitstream=tag,
                                      pluto_flow_cycles=b['pluto_flow'][0], pluto_flow_variant=b['pluto_flow'][1],
                                      coalesced_cycles=b['coalesced'][0], coalesced_variant=b['coalesced'][1],
                                      speedup=round(b['pluto_flow'][0] / b['coalesced'][0], 3),
                                      passes_pluto_flow=passes[0], passes_coalesced=passes[1],
                                      coalescing=coalescing(layer, cell)))
    return table


def style():
    plt.rcParams.update({'font.family': 'DejaVu Sans', 'font.size': 10, 'axes.edgecolor': GRID,
                         'axes.labelcolor': TEXT2, 'xtick.color': TEXT2, 'ytick.color': TEXT2,
                         'figure.facecolor': SURFACE, 'axes.facecolor': SURFACE, 'savefig.facecolor': SURFACE})


def fmt(x):
    return ('%.2f×' % x).replace('.', ',')


XTICKS = (0.5, 0.75, 1, 1.5, 2, 3, 4, 6, 8)


def layer_plot(layer, table):
    rows = [(cell, name) for cell, name in ROWS if any(t['layer'] == layer and t['cell'] == cell for t in table)]
    n = len(rows)
    fig = plt.figure(figsize=(13, 1.2 + 0.62 * n))
    ax = fig.add_axes([0.40, 0.11, 0.42, 0.78 - 0.1 / n])
    ax.set_xscale('log')
    ax.set_xlim(0.5, 8)
    ax.set_ylim(n - 0.5, -0.6)
    ax.set_xticks(XTICKS)
    ax.set_xticklabels([('%g×' % x).replace('.', ',') for x in XTICKS])
    ax.xaxis.set_minor_locator(matplotlib.ticker.NullLocator())
    ax.set_yticks([])
    for x in XTICKS:
        ax.axvline(x, color=GRID, lw=0.8, zorder=0)
    ax.axvline(1, color=TEXT2, lw=1.5, ls=(0, (6, 4)), zorder=1)
    ax.text(1, -0.55, 'ίδιο', color=TEXT2, ha='center', va='bottom', fontsize=9)
    for side in ('top', 'right', 'left'):
        ax.spines[side].set_visible(False)
    ax.set_xlabel('επιτάχυνση coalesced έναντι pluto_flow (λογαριθμική κλίμακα)')
    for i, (cell, name) in enumerate(rows):
        if i % 2 == 0:
            ax.axhspan(i - 0.5, i + 0.5, color='#f7f7f7', zorder=0)
        values = {t['bitstream']: t['speedup'] for t in table if t['layer'] == layer and t['cell'] == cell}
        for k, tag in enumerate(TAGS):
            if tag in values:
                ax.plot(values[tag], i + (k - 0.5) * 0.22, MARKER[tag], ms=9, color=SERIES[tag],
                        mec=SURFACE, mew=2, zorder=3)
        p = PASSES[layer].get(cell)
        detail = coalescing(layer, cell) + (' · περάσματα %s → %s' % p if p else '')
        fig.text(0.015, ax.transData.transform((0, i))[1] / fig.dpi / fig.get_figheight() + 0.012,
                 name, fontsize=10.5, fontweight='bold', color=TEXT, va='center')
        fig.text(0.015, ax.transData.transform((0, i))[1] / fig.dpi / fig.get_figheight() - 0.016,
                 detail, fontsize=8.5, color=TEXT2, va='center')
        label = '   '.join('%s %s' % (tag.split('_')[0], fmt(values[tag])) for tag in TAGS if tag in values)
        fig.text(0.835, ax.transData.transform((0, i))[1] / fig.dpi / fig.get_figheight(), label,
                 fontsize=10, color=TEXT, va='center')
    fig.text(0.015, 0.975, '%s: επιτάχυνση του pluto_coalesced_flow έναντι του pluto_flow' % layer,
             fontsize=13, fontweight='bold', color=TEXT, va='top')
    fig.text(0.015, 0.975 - 0.32 / fig.get_figheight(),
             'Ίδια εντολή Pluto, αλλάζει μόνο το scalar.c (συνένωση βρόχων). Λόγος κύκλων pluto_flow / coalesced, '
             'καλύτερο variant κάθε flow, συνολικός χρόνος με packing, board ZCU102.',
             fontsize=9, color=TEXT2, va='top')
    handles = [Line2D([], [], ls='', marker=MARKER[t], ms=9, color=SERIES[t], mec=SURFACE, mew=2, label=t)
               for t in TAGS]
    fig.legend(handles=handles, loc='upper right', bbox_to_anchor=(0.985, 0.995), ncol=2, frameon=False,
               fontsize=9.5, handletextpad=0.3)
    fig.text(0.015, 0.012, 'Περάσματα: reduction tiles ανά output tile (pluto_flow → coalesced). '
             'p, q, x, z: ο ένας βρόχος που αντικαθιστά τους συνενωμένους.', fontsize=8, color=TEXT2)
    for ext in ('png', 'pdf'):
        fig.savefig(HERE / ('%s.%s' % (layer, ext)), dpi=200)
    plt.close(fig)


def overview(table):
    cols = [(layer, tag) for layer in LAYERS for tag in TAGS]
    n = len(ROWS)
    fig = plt.figure(figsize=(14, 1.9 + 0.5 * n))
    ax = fig.add_axes([0.36, 0.08, 0.50, 0.74])
    norm = TwoSlopeNorm(vmin=math.log2(0.5), vcenter=0, vmax=math.log2(8))
    ax.set_xlim(0, len(cols))
    ax.set_ylim(n, 0)
    for i, (cell, name) in enumerate(ROWS):
        for j, (layer, tag) in enumerate(cols):
            match = [t for t in table if t['layer'] == layer and t['cell'] == cell and t['bitstream'] == tag]
            gap = 0.04 + (0.06 if j % 2 == 0 else 0)
            if match:
                s = match[0]['speedup']
                v = math.log2(s)
                face = DIVERGING(norm(v))
                ax.add_patch(plt.Rectangle((j + gap - (0.06 if j % 2 == 0 else 0), i + 0.04), 0.92, 0.92,
                                           color=face, lw=0))
                dark = abs(norm(v) - 0.5) > 0.32
                ax.text(j + 0.5, i + 0.5, fmt(s), ha='center', va='center', fontsize=9.5,
                        color='#ffffff' if dark else TEXT, fontweight='bold' if s >= 1.5 or s < 0.9 else 'normal')
            else:
                ax.text(j + 0.5, i + 0.5, '—', ha='center', va='center', fontsize=10, color=TEXT2)
        y = ax.transData.transform((0, i + 0.5))[1] / fig.dpi / fig.get_figheight()
        fig.text(0.012, y + 0.011, name, fontsize=10, fontweight='bold', color=TEXT, va='center')
        fig.text(0.012, y - 0.013, OVERVIEW_TEXT.get(cell, COALESCING[cell]),
                 fontsize=8, color=TEXT2, va='center')
    ax.axis('off')
    for j, (layer, tag) in enumerate(cols):
        ax.text(j + 0.5, -0.12, tag.split('_')[0], ha='center', va='bottom', fontsize=9, color=TEXT2)
        if j % 2 == 0:
            ax.text(j + 1, -0.55, layer, ha='center', va='bottom', fontsize=11, fontweight='bold', color=TEXT)
    cax = fig.add_axes([0.885, 0.2, 0.014, 0.5])
    sm = plt.cm.ScalarMappable(norm=norm, cmap=DIVERGING)
    cb = fig.colorbar(sm, cax=cax)
    ticks = (0.5, 0.75, 1, 1.5, 2, 4, 8)
    cb.set_ticks([math.log2(t) for t in ticks])
    cb.set_ticklabels([('%g×' % t).replace('.', ',') for t in ticks])
    cb.outline.set_visible(False)
    cb.ax.tick_params(labelsize=9, colors=TEXT2, length=0)
    cax.set_title('coalesced\nταχύτερο ↑', fontsize=8.5, color=TEXT2, pad=6)
    cax.text(0.5, -0.06, 'πιο αργό ↓', transform=cax.transAxes, ha='center', va='top', fontsize=8.5, color=TEXT2)
    fig.text(0.012, 0.975, 'Επιτάχυνση του pluto_coalesced_flow έναντι του pluto_flow, όλα τα kernels και layers',
             fontsize=13, fontweight='bold', color=TEXT, va='top')
    fig.text(0.012, 0.94, 'Ίδια εντολή Pluto, αλλάζει μόνο το scalar.c (συνένωση βρόχων: q, p, x, z είναι ο ένας βρόχος '
             'που αντικαθιστά τους συνενωμένους). Λόγος κύκλων pluto_flow / coalesced,\nκαλύτερο variant κάθε flow '
             'ανά κελί, συνολικός χρόνος με packing, board ZCU102. L2 = L2_V1024, L4 = L4_V2048. '
             '— : το κελί δεν υπάρχει (conv1_1 dInput) ή δεν μετρήθηκε στο pluto_flow.',
             fontsize=8.5, color=TEXT2, va='top')
    for ext in ('png', 'pdf'):
        fig.savefig(HERE / ('overview.%s' % ext), dpi=200)
    plt.close(fig)


def main():
    style()
    table = load()
    with (HERE / 'speedup_table.csv').open('w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=list(table[0]))
        w.writeheader()
        w.writerows(table)
    overview(table)
    for layer in LAYERS:
        layer_plot(layer, table)
    print('%d rows; wrote speedup_table.csv, overview, %s' % (len(table), ', '.join(LAYERS)))


if __name__ == '__main__':
    main()

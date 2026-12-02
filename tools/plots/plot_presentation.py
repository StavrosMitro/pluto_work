#!/usr/bin/env python3
"""Curated presentation set of MiniVGGNet: block 1, block 2, FC, then figures that cut across all layers.

    python3 tools/plots/collect_measurements.py   # (if new board runs) refresh measurements.csv
    python3 tools/plots/plot_presentation.py      # -> results/plots/presentation/*.png|pdf + index.html

Network, block and per-slot figures use networks/minivggnet_e2e/selection_draft.csv: the e2e pick of every slot for
the NCHW (NCHW or FLAT per slot), MIX and NHWC versions on L2_V1024 / L4_V2048, batch 32, untiled twins included.
The other figures use results/plots/layer_comparison/{measurements,tiling_pairs}.csv through plot_layers.
Rules: bn1/bn2 and bn3/bn4 count twice; BN in NHWC parts uses the NCHW BN time (the NHWC BN is not tuned yet, G1);
conv1_1 dInput is not part of the step (image gradient unused); fc2 dInput has no kernel yet (G2) and is left out
of every version alike. Sums of isolated kernel times, not the time of the running network (no glue, other cache state).
"""
import csv, html, math, statistics, sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import plot_layers as PL  # noqa: E402  (loads measurements, same-architectures-per-layer filter)
import memory_model as MM  # noqa: E402

import matplotlib  # noqa: E402
import matplotlib.pyplot as plt  # noqa: E402
from matplotlib.lines import Line2D  # noqa: E402
from matplotlib.patches import Patch  # noqa: E402

W = PL.W
OUT = W / 'results/plots/presentation'
FULL_PAGE = 'https://claude.ai/artifact/3fWwyt9DV6z24k5k3S7Zjm'
SURF, INK, INK2, MUTED, GRID, AXIS = PL.SURF, PL.INK, PL.INK2, PL.MUTED, PL.GRID, PL.AXIS
S, LAYOUT_COLOR, CRITICAL = PL.S, PL.LAYOUT_COLOR, PL.CRITICAL
E2E = ['L2_V1024', 'L4_V2048']
VERSIONS = ['NCHW', 'MIX', 'NHWC']
VER_COLOR = {'NCHW': S[0], 'MIX': S[4], 'NHWC': S[2]}     # MIX = the conversion hue (pink)
KIND_COLOR = {'fwd': '#6250d6', 'dIn': '#eda100', 'dW': '#008300', 'BN': '#898781', 'pool': '#c3c2b7'}
KIND_LABEL = {'fwd': 'conv forward', 'dIn': 'conv dInput', 'dW': 'conv dWeights', 'BN': 'BN (fwd + bwd)',
              'pool': 'MaxPool (fwd + bwd)'}
ARCH_COLOR = {'L2_V1024': '#86b6ef', 'L2_V4096': '#3987e5', 'L4_V2048': '#0d366b'}   # ordinal blue ramp
ARCH_MARK = {'L2_V1024': 'o', 'L2_V4096': 's', 'L4_V2048': 'D'}
SECTIONS = {'Block 1': ['conv1_1', 'bn1,bn2', 'conv1_2', 'pool1'],
            'Block 2': ['conv2_1', 'bn3,bn4', 'conv2_2', 'pool2'],
            'FC': ['fc1', 'bn5', 'fc2', 'softmax_ce']}
SLOT_LABEL = {'bn1,bn2': 'BN1 + BN2', 'bn3,bn4': 'BN3 + BN4', 'bn5': 'BN5', 'pool1': 'MaxPool1', 'pool2': 'MaxPool2',
              'fc1': 'FC1', 'fc2': 'FC2', 'softmax_ce': 'Softmax + CE'}
OPS = ['fwd', 'dIn', 'dW', 'bwd']
OPL = {'fwd': 'forward', 'dIn': 'dInput', 'dW': 'dWeights', 'bwd': 'backward', 'update': 'SGD update'}
PEAK_PER_LANE = 4  # FLOP/cycle/lane: 2 fp32 FMAs per 64-bit lane (assumed; best measured kernel reaches 3.88)

plt.rcParams.update({'font.size': 10, 'axes.titlesize': 11, 'xtick.labelsize': 9, 'ytick.labelsize': 9,
                     'legend.fontsize': 9})
CAP = {}   # figure -> (title for the page, takeaway caption)
EXTRA = {}  # figure -> extra html after it


def al(a):
    return PL.arch_label(a)


def blend(hexc, t):
    """Mix a colour toward the surface by t (0 = unchanged)."""
    c, s = matplotlib.colors.to_rgb(hexc), matplotlib.colors.to_rgb(SURF)
    return tuple(x + (y - x) * t for x, y in zip(c, s))


def save(fig, name):
    OUT.mkdir(parents=True, exist_ok=True)
    fig.savefig(OUT / f'{name}.png', dpi=150, bbox_inches='tight')
    fig.savefig(OUT / f'{name}.pdf', bbox_inches='tight')
    plt.close(fig)
    return f'{name}.png'


def header(fig, title, sub, top_in=0.95):
    h = fig.get_figheight()
    fig.text(0.01, 1 - 0.10 / h, title, ha='left', va='top', fontsize=13, fontweight='bold', color=INK)
    fig.text(0.01, 1 - 0.42 / h, sub, ha='left', va='top', fontsize=9.5, color=INK2)
    fig.subplots_adjust(top=1 - top_in / h)


def ratio_text(a, b, na='NCHW', nb='NHWC'):
    """a, b = times; returns 'NHWC 1.35× faster' style text."""
    return f'{nb} {a / b:.2f}× faster' if b < a else f'{na} {b / a:.2f}× faster'


# --------------------------------------------------------------------------------------------- e2e selection
SEL = {}
for r in csv.DictReader(open(W / 'networks/minivggnet_e2e/selection_draft.csv')):
    layer, op = r['slot'].rsplit('.', 1) if '.' in r['slot'] else (r['slot'], 'fwd')
    SEL[(r['arch'], r['version'], layer, op)] = dict(
        c=float(r['Mcycles']) * 1e6 if r['Mcycles'] else None, layout=r['layout'].replace('->', '→'), kernel=r['kernel'],
        board=r['board'], tiling=r['tiling'], source=r['source'], mult=2 if ',' in layer else 1)


def kind(layer, op):
    return op if layer.startswith('conv') else 'BN' if layer.startswith('bn') else 'pool' if layer.startswith(
        'pool') else 'FC'


def slots(sec, arch=E2E[0]):
    return [(l, o) for l in SECTIONS[sec] for o in ('fwd', 'dIn', 'dW', 'bwd') if (arch, 'NCHW', l, o) in SEL]


def eff(arch, ver, layer, op):
    """(cycles counted in the step, flag): flag 'placeholder' = NCHW BN time used for an NHWC BN slot."""
    s = SEL[(arch, ver, layer, op)]
    if ',' in layer and ver != 'NCHW' and s['layout'] != 'NCHW':
        return SEL[(arch, 'NCHW', layer, op)]['c'] * 2, 'placeholder'
    return (s['c'] * s['mult'], '') if s['c'] is not None else (None, 'missing')


def sec_total(arch, ver, sec):
    return sum(eff(arch, ver, l, o)[0] or 0 for l, o in slots(sec, arch))


def net_total(arch, ver):
    return sum(sec_total(arch, ver, s) for s in SECTIONS)


def ml(layer):  # selection slot name -> measurement layer name
    return {'bn1,bn2': 'bn1_bn2', 'bn3,bn4': 'bn3_bn4', 'softmax_ce': 'softmax'}.get(layer, layer)


# --------------------------------------------------------------------------------------------- P00 time per layer
def fig_time_per_layer():
    layers = [l for s in SECTIONS.values() for l in s]
    fig, axs = plt.subplots(1, 2, figsize=(10.5, 5.6), sharey=True)
    shares = {}
    for ax, a in zip(axs, E2E):
        tot = net_total(a, 'NHWC')
        xmax = max(sum(eff(a, 'NHWC', l, o)[0] or 0 for o in OPS if (a, 'NHWC', l, o) in SEL) for l in layers) / 1e6
        for y, l in enumerate(layers):
            left = 0
            for o in OPS:
                if (a, 'NHWC', l, o) not in SEL:
                    continue
                c, flag = eff(a, 'NHWC', l, o)
                if not c:
                    continue
                k = 'fwd' if o == 'fwd' else 'dW' if o == 'dW' else 'dIn'
                ax.barh(y, c / 1e6, 0.68, left=left, color=KIND_COLOR[k], edgecolor=SURF, linewidth=1.5,
                        hatch='////' if flag else None, zorder=3)
                left += c / 1e6
            ax.annotate(f'{left:.0f}  ({100 * left * 1e6 / tot:.0f}%)' if left >= 1 else f'{left:.1f}',
                        (left, y), xytext=(4, 0), textcoords='offset points', va='center', fontsize=8.5, color=INK)
        y0 = 0
        for sec, ls in SECTIONS.items():
            st = sec_total(a, 'NHWC', sec)
            shares[(a, sec)] = st / tot
            if sec != 'FC':
                ax.axhspan(y0 - 0.5, y0 + len(ls) - 0.5, color='#f1f0ec', zorder=0)
            ax.text(xmax * 1.42, y0 - 0.25, f'{sec}\n{100 * st / tot:.0f}%', ha='right', va='top', fontsize=9.5,
                    fontweight='bold', color=INK)
            y0 += len(ls)
        conv = sum(eff(a, 'NHWC', l, o)[0] or 0 for l in layers if l.startswith('conv') for o in OPS
                   if (a, 'NHWC', l, o) in SEL)
        shares[(a, 'conv')] = conv / tot
        ax.set_xlim(0, xmax * 1.45)
        ax.set_title(f'{al(a)}  ·  step {tot / 1e6:.0f} Mcycles', loc='left')
        ax.set_xlabel('Mcycles, batch 32')
        ax.grid(axis='y', visible=False)
    axs[0].set_yticks(range(len(layers)), [SLOT_LABEL.get(l, l) for l in layers])
    axs[0].set_ylim(len(layers) - 0.5, -0.6)
    axs[1].legend(handles=[Patch(color=KIND_COLOR['fwd'], label='forward'),
                           Patch(color=KIND_COLOR['dIn'], label='dInput / backward'),
                           Patch(color=KIND_COLOR['dW'], label='dWeights'),
                           Patch(facecolor=MUTED, edgecolor=SURF, hatch='////', label='NCHW BN time (NHWC BN pending)')],
                  loc='lower right')
    t = (f'Where the time goes: convolutions take {100 * shares[(E2E[0], "conv")]:.0f}% '
         f'({al(E2E[0])}) and {100 * shares[(E2E[1], "conv")]:.0f}% ({al(E2E[1])}) of a training step')
    header(fig, t, 'NHWC network (the fastest version) · fastest board-measured kernel per slot · BN1–BN4 count twice · '
           'conv1_1 dInput not needed · fc2 dInput not measured yet')
    fig.subplots_adjust(wspace=0.06)
    n = save(fig, 'P00_time_per_layer')
    CAP[n] = ('Where the time goes', f'Per layer, in network order. Block 1 holds {100 * shares[(E2E[0], "Block 1")]:.0f}% / '
              f'{100 * shares[(E2E[1], "Block 1")]:.0f}% of the step, block 2 {100 * shares[(E2E[0], "Block 2")]:.0f}% / '
              f'{100 * shares[(E2E[1], "Block 2")]:.0f}%, the FC part {100 * shares[(E2E[0], "FC")]:.0f}% / '
              f'{100 * shares[(E2E[1], "FC")]:.0f}% ({al(E2E[0])} / {al(E2E[1])}). BN gains share on the larger machine '
              'because it does not speed up with more lanes.')
    return n


# --------------------------------------------------------------------------------------------- P01 networks
def fig_networks():
    fig, ax = plt.subplots(figsize=(10.5, 4.4))
    shade = {'Block 1': 0.0, 'Block 2': 0.38, 'FC': 0.68}
    xmax = max(net_total(a, v) for a in E2E for v in VERSIONS) / 1e6
    y, yt, ylab, notes = 0, [], [], {}
    for gi, a in enumerate(E2E):
        ax.text(-xmax * 0.012, y - 0.62, al(a), ha='right', va='bottom', fontsize=10.5, fontweight='bold', color=INK)
        base = net_total(a, 'NCHW')
        for v in VERSIONS:
            left = 0
            for sec in SECTIONS:
                val = sec_total(a, v, sec) / 1e6
                ax.barh(y, val, 0.72, left=left, color=blend(VER_COLOR[v], shade[sec]), edgecolor=SURF, linewidth=2,
                        zorder=3)
                if val > xmax * 0.06:
                    lab = f'{sec}  {val:.0f}' if (gi == 0 and v == 'NCHW') else f'{val:.0f}'
                    ax.text(left + val / 2, y, lab, ha='center', va='center', fontsize=8.5, color=INK, zorder=4)
                left += val
            tot = left * 1e6
            notes[(a, v)] = base / tot
            ax.annotate(f'{left:.0f}' + (f'   {base / tot:.2f}× vs NCHW' if v != 'NCHW' else ''), (left, y),
                        xytext=(5, 0), textcoords='offset points', va='center', fontsize=9,
                        fontweight='bold' if v != 'NCHW' else 'normal', color=INK)
            yt.append(y)
            ylab.append(v)
            y += 1
        y += 0.9
    ax.set_yticks(yt, ylab)
    ax.set_ylim(y - 0.9 - 0.5, -1.0)
    ax.set_xlim(0, xmax * 1.25)
    ax.set_xlabel('Mcycles per training step, batch 32 (sum of the picked kernels)')
    ax.grid(axis='y', visible=False)
    t = (f'NHWC is the fastest network: {notes[(E2E[0], "NHWC")]:.2f}× over NCHW on {al(E2E[0])}, '
         f'{notes[(E2E[1], "NHWC")]:.2f}× on {al(E2E[1])}')
    header(fig, t, 'NCHW = NCHW or FLAT per slot · MIX = block 1 NCHW, layout change in MaxPool1, rest NHWC · '
           'segments: block 1 | block 2 | FC · BN of NHWC parts = NCHW BN time (G1)')
    n = save(fig, 'P01_networks')
    CAP[n] = ('Three network versions', f'MIX sits between the two: {notes[(E2E[0], "MIX")]:.2f}× / '
              f'{notes[(E2E[1], "MIX")]:.2f}× over NCHW. The FC part is identical in all three; the differences come '
              'from the two conv blocks. These are sums of isolated kernel times, not the time of the running network '
              '(no ReLU/dropout glue, different cache state).')
    return n


# --------------------------------------------------------------------------------------------- P10/P20 block totals
def fig_block(sec, tag):
    kinds = ['fwd', 'dIn', 'dW', 'BN', 'pool']
    fig, ax = plt.subplots(figsize=(10.5, 4.2))
    xmax = max(sec_total(a, v, sec) for a in E2E for v in VERSIONS) / 1e6
    y, yt, ylab, r = 0, [], [], {}
    ph_seen = False
    for a in E2E:
        ax.text(-xmax * 0.012, y - 0.62, al(a), ha='right', va='bottom', fontsize=10.5, fontweight='bold', color=INK)
        base = sec_total(a, 'NCHW', sec)
        for v in VERSIONS:
            left = 0
            for k in kinds:
                parts = [eff(a, v, l, o) for l, o in slots(sec, a) if kind(l, o) == k]
                val = sum(c or 0 for c, _ in parts) / 1e6
                if not val:
                    continue
                ph = any(f == 'placeholder' for _, f in parts)
                ph_seen |= ph
                ax.barh(y, val, 0.72, left=left, color=KIND_COLOR[k], edgecolor=SURF, linewidth=2,
                        hatch='////' if ph else None, zorder=3)
                if val > xmax * 0.07:
                    ax.text(left + val / 2, y, f'{val:.0f}', ha='center', va='center', fontsize=8.5,
                            color='#ffffff' if k in ('fwd', 'dW') else INK, zorder=4)
                left += val
            r[(a, v)] = base / (left * 1e6)
            ax.annotate(f'{left:.0f}' + (f'   {base / left / 1e6:.2f}× vs NCHW' if v != 'NCHW' else ''), (left, y),
                        xytext=(5, 0), textcoords='offset points', va='center', fontsize=9,
                        fontweight='bold' if v != 'NCHW' else 'normal', color=INK)
            yt.append(y)
            ylab.append(v)
            y += 1
        y += 0.9
    ax.set_yticks(yt, ylab)
    ax.set_ylim(y - 0.9 - 0.5, -1.0)
    ax.set_xlim(0, xmax * 1.25)
    ax.set_xlabel('Mcycles, batch 32')
    ax.grid(axis='y', visible=False)
    h = [Patch(color=KIND_COLOR[k], label=KIND_LABEL[k]) for k in kinds]
    if ph_seen:
        h.append(Patch(facecolor=MUTED, edgecolor=SURF, hatch='////', label='NCHW BN time (NHWC BN pending)'))
    ax.legend(handles=h, loc='upper left', bbox_to_anchor=(1.0, 1.0))
    a0, a1 = E2E
    word = lambda x: f'NHWC {x:.2f}× faster' if x >= 1 else f'NCHW {1 / x:.2f}× faster'
    t = f'{sec}: {word(r[(a0, "NHWC")])} on {al(a0)}, {word(r[(a1, "NHWC")])} on {al(a1)}'
    names = ', '.join(SLOT_LABEL.get(l, l) for l in SECTIONS[sec])
    header(fig, t, f'{names} · forward + backward of every layer, fastest board-measured kernel per slot · '
           + ('conv1_1 dInput not needed · ' if sec == 'Block 1' else '') + 'BN1–BN4 count twice')
    n = save(fig, f'{tag}_{sec.lower().replace(" ", "")}_total')
    dw = {a: (sum(eff(a, 'NCHW', l, 'dW')[0] for l, o in slots(sec, a) if o == 'dW'),
              sum(eff(a, 'NHWC', l, 'dW')[0] for l, o in slots(sec, a) if o == 'dW')) for a in E2E}
    CAP[n] = (f'{sec}: NCHW vs MIX vs NHWC',
              f'dWeights alone: NHWC {dw[a0][0] / dw[a0][1]:.2f}× / {dw[a1][0] / dw[a1][1]:.2f}× faster. '
              + ('In block 1 MIX equals NCHW except MaxPool1, which converts to NHWC.' if sec == 'Block 1' else
                 'In block 2 MIX equals NHWC except the MaxPool1 backward, which converts back to NCHW (counted in '
                 'block 1).'))
    return n


# --------------------------------------------------------------------------------------------- P11/P21 per slot
def fig_block_slots(sec, tag):
    ss = [(l, o) for l, o in slots(sec) if not l.startswith('bn')]
    fig, axs = plt.subplots(1, 2, figsize=(10.5, 0.62 * len(ss) + 1.8), sharey=True)
    xmax = max((eff(a, v, l, o)[0] or 0) for a in E2E for v in VERSIONS for l, o in ss) / 1e6
    lays_seen, nf_seen = set(), False
    for ax, a in zip(axs, E2E):
        for y, (l, o) in enumerate(ss):
            vers = ['NCHW', 'MIX', 'NHWC'] if l.startswith('pool') else ['NCHW', 'NHWC']
            hgt = 0.8 / len(vers)
            vals = {}
            for j, v in enumerate(vers):
                s = SEL[(a, v, l, o)]
                c = (eff(a, v, l, o)[0] or 0) / 1e6
                vals[v] = c
                lays_seen.add(s['layout'])
                nf = not PL.NF_AS_PASS and s['board'] in ('NUMERICAL_FAIL', 'FAIL') and l.startswith('conv')
                nf_seen |= nf
                ax.barh(y - 0.4 + hgt * (j + 0.5), c, hgt * 0.9, color=LAYOUT_COLOR[s['layout']],
                        hatch='////' if nf else None, edgecolor=SURF if nf else 'none', linewidth=0, zorder=3)
            top = max(vals.values())
            ax.annotate(ratio_text(vals['NCHW'], vals['NHWC'], na=SEL[(a, 'NCHW', l, o)]['layout']), (top, y),
                        xytext=(5, 0), textcoords='offset points',
                        va='center', fontsize=8.5, fontweight='bold', color=INK)
        ax.set_xlim(0, xmax * 1.5)
        ax.set_title(al(a), loc='left')
        ax.set_xlabel('Mcycles, batch 32')
        ax.grid(axis='y', visible=False)
    axs[0].set_yticks(range(len(ss)), [f'{SLOT_LABEL.get(l, l)} {OPL[o]}' for l, o in ss])
    axs[0].set_ylim(len(ss) - 0.5, -0.6)
    h = [Patch(color=LAYOUT_COLOR[x], label=x) for x in ('NCHW', 'FLAT', 'NHWC') if x in lays_seen]
    if lays_seen & {'NCHW→NHWC', 'NHWC→NCHW'}:
        h.append(Patch(color=LAYOUT_COLOR['NCHW→NHWC'], label='MIX: pool with layout change'))
    if nf_seen:
        h.append(Patch(facecolor=MUTED, edgecolor=SURF, hatch='////', label='numerical FAIL on the board'))
    axs[1].legend(handles=h, loc='upper left', bbox_to_anchor=(1.0, 1.0))
    header(fig, f'{sec}, op by op: which layout wins where',
           'top bar = NCHW version (NCHW or FLAT, whichever is faster), bottom bar = NHWC version; MaxPool also shows '
           'the MIX conversion · BN left out (NHWC BN pending)')
    fig.subplots_adjust(wspace=0.06)
    n = save(fig, f'{tag}_{sec.lower().replace(" ", "")}_ops')
    wins = defaultdict(list)
    for a in E2E:
        for l, o in ss:
            c1, c2 = eff(a, 'NCHW', l, o)[0], eff(a, 'NHWC', l, o)[0]
            wins['NHWC' if c2 < c1 else 'NCHW'].append(f'{l} {OPL[o]} ({al(a)})')
    CAP[n] = (f'{sec}: per op', ('NCHW/FLAT wins: ' + '; '.join(wins['NCHW']) + '. ') if wins['NCHW'] else
              'NHWC wins every op on both architectures. ')
    CAP[n] = (CAP[n][0], CAP[n][1] + 'Colour = layout of the picked kernel (blue NCHW, orange FLAT, green NHWC).')
    return n


# --------------------------------------------------------------------------------------------- P12/P22 dW methods
def fig_dw_methods(layer, tag, sec):
    rs = PL.by_lo[(layer, 'dW')]
    keys = sorted({(r['layout'], r['method']) for r in rs if r['arch'] in E2E})
    best = {}
    for a in E2E:
        for k in keys:
            b = PL.best([r for r in rs if r['arch'] == a and (r['layout'], r['method']) == k])
            if b:
                best[(a, k)] = b
    keys = [k for k in keys if (E2E[0], k) in best or (E2E[1], k) in best]
    keys.sort(key=lambda k: best[(E2E[0], k)]['cycles'] if (E2E[0], k) in best else 1e18)
    fig, axs = plt.subplots(1, 2, figsize=(10.5, 0.42 * len(keys) + 1.9), sharey=True)
    xmax = max(b['cycles'] for b in best.values()) / 1e6
    nf_seen = False
    for ax, a in zip(axs, E2E):
        bmin = min(b['cycles'] for (aa, _), b in best.items() if aa == a)
        for y, k in enumerate(keys):
            b = best.get((a, k))
            if not b:
                ax.text(xmax * 0.02, y, 'not measured', va='center', fontsize=8, color=MUTED)
                continue
            nf = b['status'] == 'NUMERICAL_FAIL'
            nf_seen |= nf
            ax.barh(y, b['cycles'] / 1e6, 0.68, color=LAYOUT_COLOR[k[0]], hatch='////' if nf else None,
                    edgecolor=SURF if nf else 'none', linewidth=0, zorder=3)
            rel = b['cycles'] / bmin
            ax.annotate(f'{b["cycles"] / 1e6:.0f}' + ('' if rel < 1.001 else f'  ({rel:.2f}×)'),
                        (b['cycles'] / 1e6, y), xytext=(4, 0), textcoords='offset points', va='center', fontsize=8.5,
                        fontweight='bold' if rel < 1.001 else 'normal', color=INK)
        ax.set_xlim(0, xmax * 1.35)
        ax.set_title(al(a), loc='left')
        ax.set_xlabel('Mcycles, batch 32 (fastest unroll of each method)')
        ax.grid(axis='y', visible=False)
    axs[0].set_yticks(range(len(keys)), [f'{l} · {m}' for l, m in keys])
    axs[0].set_ylim(len(keys) - 0.5, -0.6)
    h = [Patch(color=LAYOUT_COLOR[x], label=x) for x in ('NCHW', 'FLAT', 'NHWC') if any(k[0] == x for k in keys)]
    if nf_seen:
        h.append(Patch(facecolor=MUTED, edgecolor=SURF, hatch='////', label='numerical FAIL on the board'))
    axs[1].legend(handles=h, loc='upper left', bbox_to_anchor=(1.0, 1.0))
    win = {a: min(((b['cycles'], k) for (aa, k), b in best.items() if aa == a))[1] for a in E2E}
    nchw = {a: min(((b['cycles'], k) for (aa, k), b in best.items() if aa == a and k[0] != 'NHWC'),
                   default=(None, None)) for a in E2E}
    slow = {a: nchw[a][0] / best[(a, win[a])]['cycles'] for a in E2E}
    passed = {a: min((b['cycles'] for (aa, k), b in best.items() if aa == a and k[0] != 'NHWC' and b['status'] == 'PASS'),
                     default=None) for a in E2E}
    t = (f'{layer} dWeights: {win[E2E[0]][0]} {win[E2E[0]][1]} is fastest; every NCHW / FLAT method is ≥ '
         f'{min(slow.values()):.2f}× slower')
    header(fig, t, 'every dWeights algorithm measured on the board, fastest completed unroll of each '
           '(× = slower than the fastest of the panel)')
    fig.subplots_adjust(wspace=0.06)
    n = save(fig, f'{tag}_{layer}_dW_methods')
    CAP[n] = (f'{sec}: dWeights algorithms ({layer})',
              'dWeights is the largest op of the block. Gather, packed and im2col + GEMM were the attempts to fix the '
              'NCHW dWeights; none reaches the direct NHWC kernel. Numerical FAILs are plotted like PASS runs.')
    return n


# --------------------------------------------------------------------------------------------- P30 FC
def fig_fc():
    rows = [('fc1', 'fwd', None, 'FC1 forward'), ('fc1', 'dW', None, 'FC1 dWeights'),
            ('fc1', 'dIn', 'W non-transposed', 'FC1 dInput + ReLU · W'), ('fc1', 'dIn', 'W transposed', 'FC1 dInput + ReLU · Wᵀ copy'),
            ('fc1', 'update', None, 'FC1 SGD update'), ('fc2', 'fwd', None, 'FC2 forward'), ('fc2', 'dW', None, 'FC2 dWeights'),
            ('bn5', 'fwd', None, 'BN5 forward'), ('bn5', 'bwd', None, 'BN5 backward'), ('softmax', 'fwd', None, 'Softmax + CE')]
    fig, ax = plt.subplots(figsize=(10.5, 5.0))
    vals = {}
    for y, (l, o, lay, _) in enumerate(rows):
        for j, a in enumerate(E2E):
            b = PL.best([r for r in PL.by_lo.get((l, o), []) if r['arch'] == a and (lay is None or r['layout'] == lay)])
            if not b:
                continue
            vals[(y, a)] = b['cycles']
            ax.barh(y - 0.2 + 0.4 * j, b['cycles'] / 1e6, 0.38, color=ARCH_COLOR[a], zorder=3)
            ax.annotate(PL.fmt_m(b['cycles']), (b['cycles'] / 1e6, y - 0.2 + 0.4 * j), xytext=(3, 0),
                        textcoords='offset points', va='center', fontsize=8, color=INK2)
        if (y, E2E[0]) in vals and (y, E2E[1]) in vals:
            ax.annotate(f'{vals[(y, E2E[0])] / vals[(y, E2E[1])]:.2f}×', (1, y), xycoords=('axes fraction', 'data'),
                        xytext=(6, 0), textcoords='offset points', va='center', fontsize=9, fontweight='bold', color=INK)
    ax.annotate(f'{al(E2E[0])} → {al(E2E[1])}', (1, -0.9), xycoords=('axes fraction', 'data'), xytext=(6, 0),
                textcoords='offset points', va='center', fontsize=8.5, color=INK2)
    ax.set_yticks(range(len(rows)), [r[3] for r in rows])
    ax.set_ylim(len(rows) - 0.5, -1.2)
    ax.set_xlabel('Mcycles, batch 32 (fastest completed run)')
    ax.grid(axis='y', visible=False)
    ax.legend(handles=[Patch(color=ARCH_COLOR[a], label=al(a)) for a in E2E], loc='lower right')
    dn = {a: (vals.get((2, a)), vals.get((3, a))) for a in E2E}
    fc1 = {a: sum(vals.get((y, a), 0) for y in (0, 1, 2)) for a in E2E}
    t = f'FC: FC1 dInput is the slow op ({dn[E2E[0]][0] / fc1[E2E[0]] * 100:.0f}% of FC1 on {al(E2E[0])}) and gains least from 4 lanes'
    header(fig, t, 'FC1 4096 → 512, FC2 512 → 100 · Pluto tiles + db schedules · right column: speed-up from '
           f'{al(E2E[0])} to {al(E2E[1])} · fc2 dInput has no kernel yet (G2)')
    n = save(fig, 'P30_fc')
    CAP[n] = ('FC layers', f'Keeping a transposed copy of W makes FC1 dInput {dn[E2E[0]][0] / dn[E2E[0]][1]:.2f}× '
              f'(L2) / {dn[E2E[1]][0] / dn[E2E[1]][1]:.2f}× (L4) faster; the network plan uses the non-transposed W. '
              'Forward, dWeights and the update scale close to 2×. FC2, BN5 and the loss are below 1% of the step.')
    return n


# --------------------------------------------------------------------------------------------- P40 unroll spread
def fig_unroll_spread():
    keys = [(l, o) for l in PL.CONVS for o in PL.OPS3 if (l, o) not in PL.SKIPPED]
    lays = ['NCHW', 'FLAT', 'NHWC']
    fig, axs = plt.subplots(1, 2, figsize=(10.5, 0.5 * len(keys) + 1.9), sharey=True)
    meds, mxs, nto, ntot = [], [], 0, 0
    for ax, a in zip(axs, E2E):
        for y, k in enumerate(keys):
            for j, lay in enumerate(lays):
                g = [r for r in PL.by_lo[k] if r['arch'] == a and r['layout'] == lay and r['algorithm'] == 'direct']
                d = sorted(r['cycles'] for r in g if PL.done(r))
                nto += sum(r['status'] == 'TIMEOUT' for r in g)
                ntot += len(g)
                if len(d) < 3:
                    continue
                rat = [c / d[0] for c in d]
                med, mx = statistics.median(rat), min(rat[-1], 12)
                meds.append(med)
                mxs.append(rat[-1])
                yy = y + (j - 1) * 0.24
                ax.plot([1, mx], [yy, yy], color=LAYOUT_COLOR[lay], lw=1.8, solid_capstyle='round', zorder=3)
                ax.scatter([med], [yy], s=34, color=LAYOUT_COLOR[lay], edgecolor=SURF, linewidth=1.2, zorder=4)
                ax.scatter([mx], [yy], s=22, marker='|', color=LAYOUT_COLOR[lay], zorder=4)
        ax.set_xscale('log')
        ax.set_xlim(0.95, 13)
        ax.set_xticks([1, 1.5, 2, 3, 5, 10], ['1×', '1.5×', '2×', '3×', '5×', '10×'])
        ax.xaxis.set_minor_locator(matplotlib.ticker.NullLocator())
        ax.set_title(al(a), loc='left')
        ax.set_xlabel('time ÷ best unroll of the same layout')
        ax.grid(axis='y', visible=False)
    axs[0].set_yticks(range(len(keys)), [f'{l} {OPL[o]}' for l, o in keys])
    axs[0].set_ylim(len(keys) - 0.5, -0.6)
    axs[1].legend(handles=[Line2D([], [], color=LAYOUT_COLOR[x], lw=1.8, marker='o', ms=6, label=x) for x in lays] +
                  [Line2D([], [], ls='', marker='o', color=MUTED, ms=6, label='dot = median variant'),
                   Line2D([], [], ls='', marker='|', color=MUTED, ms=8, label='bar end = worst completed')],
                  loc='lower right')
    m = statistics.median(meds)
    t = f'Unroll choice matters: the median variant is {m:.2f}× slower than the best, the worst up to {max(mxs):.0f}×'
    header(fig, t, f'direct algorithm, every completed unroll × LMUL × schedule · {nto} of {ntot} runs on these two '
           'bitstreams timed out (not shown) · axis capped at 12×')
    fig.subplots_adjust(wspace=0.06)
    n = save(fig, 'P40_unroll_spread')
    CAP[n] = ('Unroll and LMUL sensitivity', 'This is the case for the exhaustive board sweeps: the best register '
              'blocking is not predictable, and a typical choice costs tens of percent.')
    return n


# --------------------------------------------------------------------------------------------- P41 tiling
TILING_SIDE = {'NCHW': ('NCHW', 'FLAT'), 'NHWC': ('NHWC',)}


def fig_tiling(side):
    allp = [p for p in PL.pairs if p['layout'] in TILING_SIDE[side]]
    ps = [p for p in allp if isinstance(PL.pair_speedup(p), float)]
    n_untiled = sum(PL.pair_speedup(p) == 'untiled' for p in allp)
    n_to = sum(PL.pair_speedup(p) == 'TO' for p in allp)
    layers = [l for l in PL.LAYERS if any(p['layer'] == l for p in ps)]
    opm = {'fwd': 'o', 'dIn': 's', 'dW': 'D', 'bwd': '^', 'update': 'v'}
    fig, ax = plt.subplots(figsize=(10.5, 0.62 * len(layers) + 2.0))
    ax.axvspan(1 / 1.03, 1.03, color='#f1f0ec', zorder=0)
    inside, labelled = 0, []
    for p in ps:
        v = PL.pair_speedup(p)
        inside += abs(math.log(v)) <= math.log(1.03)
        y = layers.index(p['layer']) + (PL.OPS.index(p['op']) - 1.5) * 0.14
        col = PL.NEUTRAL if abs(v - 1) < 0.01 else PL.HELPS if v > 1 else PL.HURTS
        ax.scatter(v, y, s=34, marker=opm[p['op']], color=col, edgecolor=SURF, linewidth=1, zorder=4)
        if abs(math.log(v)) > math.log(1.06):
            labelled.append((v, y, p))
    seen, nlab = set(), defaultdict(int)
    for v, y, p in sorted(labelled, key=lambda t: -abs(math.log(t[0]))):
        key = (p['layer'], p['op'], p['layout'], p['algorithm'])
        if key in seen:
            continue
        seen.add(key)
        vs = [PL.pair_speedup(q) for q in ps if (q['layer'], q['op'], q['layout'], q['algorithm']) == key]
        rng = f'{min(vs):.2f}–{max(vs):.2f}×' if len(vs) > 1 else f'{v:.2f}×'
        lr = 'r' if v > 1 else 'l'
        k_ = nlab[(p['layer'], lr)]
        nlab[(p['layer'], lr)] += 1
        ax.annotate(f'{OPL[p["op"]]} {p["layout"]}' + (' gather' if p['algorithm'] == 'gather' else '') + f' {rng}',
                    (v, y), xytext=(6 if v > 1 else -6, 9 if k_ % 2 == 0 else -13), textcoords='offset points',
                    ha='left' if v > 1 else 'right', va='center', fontsize=8, color=INK,
                    arrowprops=dict(arrowstyle='-', color=AXIS, lw=0.6, shrinkA=0, shrinkB=3))
    ax.axvline(1, color=INK2, lw=0.9)
    ax.set_xscale('log')
    ax.set_xlim(0.8, 1.65)
    ax.set_xticks([0.8, 0.9, 0.97, 1, 1.03, 1.1, 1.25, 1.5], ['0.8×', '0.9×', '', '1×', '', '1.1×', '1.25×', '1.5×'])
    ax.xaxis.set_minor_locator(matplotlib.ticker.NullLocator())
    ax.set_yticks(range(len(layers)), [PL.LAYER_LABEL.get(l, l) for l in layers])
    ax.set_ylim(len(layers) - 0.5, -0.7)
    ax.set_xlabel('untiled ÷ tiled time, same unroll (> 1: the cache tiles help)')
    ax.grid(axis='y', visible=False)
    ax.annotate('±3%', (1, -0.6), ha='center', va='center', fontsize=8.5, color=INK2)
    h = [Line2D([], [], ls='', marker=opm[o], color=INK2, ms=6, label=OPL[o]) for o in opm
         if any(p['op'] == o for p in ps)]
    h += [Patch(color=PL.HELPS, label='tiling faster'), Patch(color=PL.NEUTRAL, label='within ±1%'),
          Patch(color=PL.HURTS, label='untiled faster')]
    ax.legend(handles=h, loc='upper left', bbox_to_anchor=(1.02, 1.0))
    lays = ' + '.join(TILING_SIDE[side])
    t = f'Cache tiling, {lays}: {inside} of {len(ps)} kernels change by less than 3% without their tiles'
    extra = []
    if n_untiled:
        extra.append(f'{n_untiled} fastest kernels already untiled')
    if n_to:
        extra.append(f'{n_to} pairs with a TIMEOUT')
    header(fig, t, f'fastest tiled {lays} kernel of each layer / op / bitstream (L2·1024, L4·2048, L2·4096, L4·4096) '
           'with its cache-tile loops removed, same unroll\nlabels: cases beyond ±6%, range over bitstreams'
           + (' · not shown: ' + ', '.join(extra) if extra else '')
           + ' · FC and BN5 (NC, same kernel in both) and the MaxPool layout changes are left out', top_in=1.15)
    n = save(fig, f'P41_tiling_{side}')
    CAP[n] = (f'Cache tiling, {lays}', 'Untiled ÷ tiled time of the fastest tiled kernel, same unroll. '
              + ('Tiles pay off in the conv1_1 dWeights; elsewhere the NCHW / FLAT kernels barely change.' if side == 'NCHW'
                 else 'Tiles pay off in the dWeights of conv1_2, conv2_1 and conv2_2; they cost time in conv1_1 '
                      'forward / dInput.'))
    return n


# --------------------------------------------------------------------------------------------- P42 scaling
def fig_scaling():
    pr_e2e = PL.SCALE_PAIRS[1]
    rows = []
    for sec, ls in SECTIONS.items():
        for l in ls:
            for o in PL.OPS:
                k = (ml(l), o)
                if k in PL.by_lo and (ml(l), o) not in PL.SKIPPED and any(PL.scale_of(PL.by_lo[k], pr)
                                                                          for pr in PL.SCALE_PAIRS):
                    rows.append(('op', sec, k))
        rows.append(('sec', sec, None))
    rows.append(('step', 'Whole step', None))
    fig, ax = plt.subplots(figsize=(10.5, 0.3 * len(rows) + 1.9))
    seen = set()
    for y, (kd, sec, k) in enumerate(rows):
        if kd == 'op':
            vs = []
            for n_, pr in enumerate(PL.SCALE_PAIRS):
                v = PL.scale_of(PL.by_lo[k], pr)
                if v:
                    vs.append(v)
                    seen.add(n_)
                    ax.scatter(v, y, s=34, marker=PL.PAIR_MARK[n_], color=PL.PAIR_COLOR[n_], edgecolor=SURF,
                               linewidth=1.1, zorder=4)
            if len(vs) > 1:
                ax.plot([min(vs), max(vs)], [y, y], color=GRID, lw=2, zorder=3)
        else:
            a, b = pr_e2e
            v = (net_total(a, 'NHWC') / net_total(b, 'NHWC') if kd == 'step' else
                 sec_total(a, 'NHWC', sec) / sec_total(b, 'NHWC', sec))
            ax.axhspan(y - 0.5, y + 0.5, color='#f1f0ec', zorder=0)
            ax.scatter(v, y, s=70, marker=PL.PAIR_MARK[1], color=PL.PAIR_COLOR[1], edgecolor=INK, linewidth=1.2,
                       zorder=5)
            ax.annotate(f'{v:.2f}×', (v, y), xytext=(9, 0), textcoords='offset points', va='center', fontsize=9,
                        fontweight='bold', color=INK)
            if kd == 'step':
                step = v
    ax.axvline(2, color=INK2, lw=0.9)
    ax.axvline(1, color=MUTED, lw=0.8)
    ax.annotate('ideal 2×', (2, -0.9), xytext=(3, 0), textcoords='offset points', fontsize=8.5, color=INK2)
    ax.annotate('no gain', (1, -0.9), xytext=(3, 0), textcoords='offset points', fontsize=8.5, color=MUTED)
    lab = [(f'{PL.LAYER_LABEL.get(k[0], k[0])} {OPL[k[1]]}' if kd == 'op' else
            f'{sec} total' if kd == 'sec' else 'Whole step') for kd, sec, k in rows]
    ax.set_yticks(range(len(rows)), lab)
    for t, (kd, *_) in zip(ax.get_yticklabels(), rows):
        if kd != 'op':
            t.set_fontweight('bold')
            t.set_color(INK)
    ax.set_ylim(len(rows) - 0.5, -1.3)
    ax.set_xlim(0.85, 2.35)
    ax.set_xlabel('speed-up when lanes and VLEN both double')
    ax.grid(axis='y', visible=False)
    ax.legend(handles=[Line2D([], [], ls='', marker=PL.PAIR_MARK[n_], color=PL.PAIR_COLOR[n_], ms=7,
                              label=PL.pair_label(pr)) for n_, pr in enumerate(PL.SCALE_PAIRS) if n_ in seen] +
              [Line2D([], [], ls='', marker=PL.PAIR_MARK[1], color=PL.PAIR_COLOR[1], mec=INK, ms=9,
                      label='totals: NHWC network, sum of board-measured kernels')], loc='upper left', bbox_to_anchor=(1.0, 1.0))
    header(fig, f'2× lanes + 2× VLEN: the whole step gets {step:.2f}×; conv and FC scale well, BN and pooling do not',
           'per op: fastest completed kernel on each side (re-tuned per architecture) · totals: '
           f'{al(pr_e2e[0])} → {al(pr_e2e[1])}, BN1–BN4 twice')
    n = save(fig, 'P42_scaling')
    CAP[n] = ('Scaling with lanes', 'BN and pooling are memory and scalar bound, so their share of the step grows '
              'with every lane added: the next gains are there, not in the convolutions.')
    return n


# --------------------------------------------------------------------------------------------- P43 efficiency
def conv_flops(l):
    c, k, h = {'conv1_1': (3, 32, 32), 'conv1_2': (32, 32, 32), 'conv2_1': (32, 64, 16), 'conv2_2': (64, 64, 16)}[l]
    return 2 * 32 * k * c * h * h * 9


def fig_efficiency():
    archs = ['L2_V1024', 'L2_V4096', 'L4_V2048']
    keys = [(l, o) for l in PL.CONVS for o in PL.OPS3 if (l, o) not in PL.SKIPPED] + \
           [('fc1', 'fwd'), ('fc1', 'dIn'), ('fc1', 'dW'), ('fc2', 'fwd'), ('fc2', 'dW')]
    fl = lambda l: conv_flops(l) if l.startswith('conv') else 2 * 32 * (4096 * 512 if l == 'fc1' else 512 * 100)
    fig, ax = plt.subplots(figsize=(10.5, 0.34 * len(keys) + 1.9))
    util = {}
    for y, k in enumerate(keys):
        for a in archs:
            b = PL.best([r for r in PL.by_lo.get(k, []) if r['arch'] == a])
            if not b:
                continue
            c = b['cycles'] * (32 if b['batch'] == '1' else 1)
            u = 100 * fl(k[0]) / c / (PEAK_PER_LANE * int(a[1]))
            util[(k, a)] = u
            ax.scatter(u, y, s=40, marker=ARCH_MARK[a], color=ARCH_COLOR[a], edgecolor=SURF, linewidth=1.1, zorder=4)
        us = [util[(k, a)] for a in archs if (k, a) in util]
        if len(us) > 1:
            ax.plot([min(us), max(us)], [y, y], color=GRID, lw=2, zorder=3)
    ax.set_yticks(range(len(keys)), [f'{PL.LAYER_LABEL.get(l, l)} {OPL[o]}' for l, o in keys])
    ax.set_ylim(len(keys) - 0.5, -0.6)
    ax.set_xlim(0, 100)
    ax.xaxis.set_major_formatter(matplotlib.ticker.FuncFormatter(lambda v, _: f'{v:.0f}%'))
    ax.set_xlabel('share of the FMA peak (2 fp32 FMA per lane per cycle = 4 FLOP / cycle / lane)')
    ax.grid(axis='y', visible=False)
    ax.legend(handles=[Line2D([], [], ls='', marker=ARCH_MARK[a], color=ARCH_COLOR[a], ms=7, label=al(a))
                       for a in archs], loc='upper left', bbox_to_anchor=(1.0, 1.0))
    cu = [u for (k, a), u in util.items() if k[0].startswith('conv')]
    fdi = [util[(('fc1', 'dIn'), a)] for a in archs if (('fc1', 'dIn'), a) in util]
    t = f'Convolutions reach up to {max(cu):.0f}% of the FMA peak; FC1 dInput only {min(fdi):.0f}–{max(fdi):.0f}%'
    header(fig, t, 'useful FLOP (2·N·K·C·H·W·9 for conv, 2·N·in·out for FC) ÷ cycles ÷ peak · fastest completed kernel '
           'per architecture · peak assumed from the 64-bit lane datapath')
    n = save(fig, 'P43_efficiency')
    CAP[n] = ('Compute efficiency', 'The 4-lane machine loses efficiency mainly in conv1_1 (3 input channels) and in '
              'the dInput / dWeights reductions; L2·4096 is no faster than L2·1024, so VLEN alone does not help.')
    return n


# --------------------------------------------------------------------------------------------- P44 memory
def mem_of(arch, ver, layer, op):
    s = SEL[(arch, ver, layer, op)]
    if s['c'] is None:
        return None, None
    lay = s['layout'] if s['layout'] in ('NCHW', 'FLAT', 'NHWC') else 'NCHW'
    alg = 'direct'
    kk = s['kernel'] + ' ' + s['source']
    if 'gather' in kk:
        alg = 'direct_gather'
    elif 'packed_full' in kk:
        alg = 'packed_full_batch'
    elif 'packed' in kk:
        alg = 'packed_tiled'
    else:
        m = [r for r in PL.by_lo.get((ml(layer), op), []) if r['arch'] == arch and r['variant'] == s['kernel']]
        if m:
            alg = PL.mem_alg(m[0])
    return MM.total(ml(layer), op, lay, alg), s['layout']


def fig_memory():
    a = E2E[0]
    ss = [(l, o) for sec in SECTIONS for l, o in slots(sec, a) if not (l == 'fc2' and o == 'dIn')]
    ss = [k for k in ss if mem_of(a, 'NCHW', *k)[0]]
    fig, ax = plt.subplots(figsize=(10.5, 0.3 * len(ss) + 1.9))
    over, n_, lays = 0, 0, set()
    for y, (l, o) in enumerate(ss):
        ms = []
        for v, mk, dy in (('NCHW', 'o', -0.16), ('NHWC', 'D', 0.16)):
            m, lay = mem_of(a, v, l, o)
            if not m:
                continue
            lay = 'NCHW' if lay == 'NC' else lay
            lays.add((lay, mk))
            n_ += 1
            over += m > PL.LLC
            ms.append(m / 2**20)
            ax.scatter(m / 2**20, y + dy, s=40, marker=mk, color=LAYOUT_COLOR.get(lay, S[0]), edgecolor=SURF,
                       linewidth=1.2, zorder=4)
        ax.annotate(f'{max(ms):.1f}', (max(ms), y), xytext=(8, 0), textcoords='offset points', va='center',
                    fontsize=8, color=INK2)
    ax.axvspan(0.01, 2, color='#f1f0ec', zorder=0)
    ax.axvline(2, color=INK, lw=1.1, zorder=5)
    ax.annotate('fits the 2 MiB LLC', (2, -0.9), xytext=(-4, 0), textcoords='offset points', fontsize=8.5,
                color=INK, va='center', ha='right')
    ax.set_xscale('log')
    ax.set_xlim(0.02, 30)
    ax.set_xticks([0.02, 0.1, 0.5, 1, 2, 5, 10, 20], ['0.02', '0.1', '0.5', '1', '2', '5', '10', '20'])
    ax.xaxis.set_minor_locator(matplotlib.ticker.NullLocator())
    ax.set_yticks(range(len(ss)), [f'{SLOT_LABEL.get(l, l)} {OPL[o]}' for l, o in ss])
    ax.set_ylim(len(ss) - 0.5, -1.3)
    ax.set_xlabel('MiB touched by one call of the kernel (FP32, batch 32; log scale)')
    ax.grid(axis='y', visible=False)
    h = [Line2D([], [], ls='', marker='o', color=LAYOUT_COLOR[x], ms=7, label=f'NCHW version: {x}')
         for x in ('NCHW', 'FLAT') if (x, 'o') in lays]
    h.append(Line2D([], [], ls='', marker='D', color=LAYOUT_COLOR['NHWC'], ms=7, label='NHWC version'))
    ax.legend(handles=h, loc='upper left', bbox_to_anchor=(1.0, 1.0))
    header(fig, f'Working sets at batch 32: {over} of {n_} picked kernels exceed the 2 MiB LLC',
           f'{al(a)} picks, circle = NCHW version, diamond = NHWC version (blue = NCHW / NC) · inputs, padded '
           'copies, weights, outputs, FLAT streams, algorithm scratch (memory_model.py; buffer sizes checked against the symbols of the network ELFs)')
    n = save(fig, 'P44_memory')
    CAP[n] = ('Memory', 'Every conv op streams several MiB per call, so no layout keeps its working set in the LLC; '
              'FLAT adds the padded streams on top. This is why cache tiles change little.')
    return n



# --------------------------------------------------------------------------------------------- P45 LMUL + unrolls
LCOLS = ['NCHW', 'FLAT', 'NHWC']
LCOL_OF = {'NCHW': 'NCHW', 'NC': 'NCHW', 'W non-transposed': 'NCHW', 'W transposed': 'NCHW', 'FLAT': 'FLAT',
           'NHWC': 'NHWC'}


def lmul_rows():
    out = []
    for l in PL.LAYERS:
        for o in PL.OPS:
            k = (l, o)
            if k not in PL.by_lo or k in PL.SKIPPED or not any(PL.done(r) for r in PL.by_lo[k]):
                continue
            if k == ('fc1', 'dIn'):
                out += [(l, o, ('W non-transposed',), 'FC1 dInput · W'), (l, o, ('W transposed',), 'FC1 dInput · Wᵀ')]
            else:
                out.append((l, o, None, f'{PL.LAYER_LABEL.get(l, l)} {OPL[o]}'))
    return out


def lmul_cell(l, o, only, arch, col):
    g_all = [r for r in PL.by_lo[(l, o)] if r['arch'] == arch and LCOL_OF.get(r['layout']) == col
             and (only is None or r['layout'] in only)]
    g = [r for r in g_all if PL.done(r)]
    if not g:
        return dict(to=True, per={}, win=None, n=0) if g_all else None
    win = min(g, key=lambda r: r['cycles'])
    per = {}
    for r in g:
        if r['lmul'] != '':
            per[r['lmul']] = min(per.get(r['lmul'], 1e30), r['cycles'])
    return dict(win=win, per=per, n=len(g))


def fig_lmul():
    rows = lmul_rows()
    fig, axs = plt.subplots(1, 2, figsize=(10.5, 0.36 * len(rows) + 2.1), sharey=True)
    LC = PL.LMUL_COLOR
    for ax, a in zip(axs, E2E):
        ax.grid(False)
        for y, (l, o, only, _) in enumerate(rows):
            for x, col in enumerate(LCOLS):
                c = lmul_cell(l, o, only, a, col)
                if not c:
                    continue
                per = c['per']
                if c.get('to'):
                    ax.text(x, y, '× all TIMEOUT', ha='center', va='center', fontsize=7.5, color=CRITICAL)
                    continue
                if not per:
                    ax.add_patch(plt.Rectangle((x - 0.47, y - 0.45), 0.94, 0.9, color='#f1f0ec', lw=0))
                    ax.text(x, y, 'no LMUL', ha='center', va='center', fontsize=7.5, color=MUTED)
                    continue
                m = min(per, key=per.get)
                if len(per) == 1:
                    ax.add_patch(plt.Rectangle((x - 0.47, y - 0.45), 0.94, 0.9, color='#f1f0ec', lw=0))
                    txt = f'only m{m} measured'
                    if c['win']['lmul'] == '':
                        txt = f'simple wins · m{m} +{100 * (per[m] / c["win"]["cycles"] - 1):.0f}%'
                    ax.text(x, y, txt, ha='center', va='center', fontsize=7.5, color=INK2)
                    continue
                ax.add_patch(plt.Rectangle((x - 0.47, y - 0.45), 0.94, 0.9, color=LC[m], lw=0))
                rest = sorted((per[k] / per[m], k) for k in per if k != m)
                sub = f'next m{rest[0][1]} +{100 * (rest[0][0] - 1):.0f}%'
                lead = f'm{m}' if c['win']['lmul'] != '' else f'simple; best m{m}'
                ax.text(x, y, f'{lead}  ·  {sub}', ha='center', va='center', fontsize=7.6,
                        color='#ffffff' if m >= 4 else INK)
        ax.set_xlim(-0.5, len(LCOLS) - 0.5)
        ax.set_xticks(range(len(LCOLS)), ['NCHW / NC', 'FLAT', 'NHWC'])
        ax.xaxis.tick_top()
        ax.set_title(al(a), loc='left', pad=22)
        for sp in ax.spines.values():
            sp.set_visible(False)
        ax.tick_params(length=0)
    axs[0].set_yticks(range(len(rows)), [r[3] for r in rows])
    axs[0].set_ylim(len(rows) - 0.5, -0.5)
    axs[1].legend(handles=[Patch(color=LC[m], label=f'LMUL {m} (m{m})') for m in (1, 2, 4, 8)],
                  loc='upper left', bbox_to_anchor=(1.0, 1.0))
    allc = [lmul_cell(l, o, only, a, col) for a in E2E for l, o, only, _ in lmul_rows() for col in LCOLS]
    allc = [c for c in allc if c and len(c['per']) > 1]
    wins = defaultdict(int)
    for c in allc:
        wins[min(c['per'], key=c['per'].get)] += 1
    t = (f'Register grouping: where several LMULs were measured ({len(allc)} cells), ' +
         ', '.join(f'm{m} wins {wins[m]}' for m in sorted(wins)))
    header(fig, t, 'cell = LMUL of the fastest completed kernel of that layout · "next" = the best kernel with another '
           'LMUL and how much slower it is · grey = only one LMUL measured · winning unrolls: table below', top_in=1.15)
    fig.subplots_adjust(wspace=0.08)
    n = save(fig, 'P45_lmul')
    CAP[n] = ('Register grouping (LMUL) per layer', 'Which LMUL the fastest kernel uses on L2·1024 and L4·2048, and '
              'the penalty of the best kernel with any other LMUL. The table under the figure gives the winning unroll '
              'of every cell.')
    return n


def unroll_table():
    """Rows for the HTML table and lmul_unrolls.csv: winning kernel per layer · op · layout and e2e bitstream."""
    out = []
    for l, o, only, lab in lmul_rows():
        for col in LCOLS:
            cells = {a: lmul_cell(l, o, only, a, col) for a in E2E}
            if not any(cells.values()):
                continue
            row = dict(slot=lab, layout=col if l.startswith(('conv', 'pool', 'bn1', 'bn3')) else
                       (only[0] if only else 'NC'))
            for a, c in cells.items():
                if not c or c.get('to'):
                    row[a] = 'TO' if c else None
                    continue
                w = c['win']
                name = w['variant']
                for pre in ('v1024_', 'v2048_'):
                    name = name.replace(pre, '')
                cyc = w['cycles'] * (32 if w['batch'] == '1' else 1)
                rel = {m: c['per'][m] / min(c['per'].values()) for m in c['per']}
                row[a] = dict(lmul=w['lmul'], kernel=name, method=w['method'], mc=cyc / 1e6, status=w['status_board'],
                              rel=rel, n=c['n'])
            out.append(row)
    with open(OUT / 'lmul_unrolls.csv', 'w', newline='') as f:
        wr = csv.writer(f)
        wr.writerow(['slot', 'layout', 'arch', 'lmul', 'kernel', 'method', 'Mcycles_batch32', 'status', 'completed_runs',
                     'm1_rel', 'm2_rel', 'm4_rel', 'm8_rel'])
        for r in out:
            for a in E2E:
                c = r[a]
                if isinstance(c, dict):
                    wr.writerow([r['slot'], r['layout'], a, c['lmul'], c['kernel'], c['method'], f'{c["mc"]:.3f}',
                                 c['status'], c['n']] + [f'{c["rel"][m]:.3f}' if m in c['rel'] else '' for m in (1, 2, 4, 8)])
    return out


def table_html(trs):
    E = html.escape
    def cell(c):
        if c == 'TO':
            return '<td colspan="3" class="to">× all runs timed out</td>'
        if not c:
            return '<td colspan="3" class="na">not measured</td>'
        rel = ' '.join(f'm{m}&nbsp;{v:.2f}' for m, v in sorted(c['rel'].items()) if v > 1.0005)
        st = '' if c['status'] == 'PASS' else ' <span class="nf">≈ FAIL</span>'
        return (f'<td class="lm">{"m" + str(c["lmul"]) if c["lmul"] != "" else "—"}</td>'
                f'<td><code>{E(c["kernel"])}</code>{st}<br><span class="sub">{E(c["method"])}'
                + (f' · others: {rel}' if rel else '') + '</span></td>'
                f'<td class="n">{c["mc"]:.1f}</td>')
    head = ('<thead><tr><th rowspan="2">layer · op</th><th rowspan="2">layout</th>'
            + ''.join(f'<th colspan="3">{E(al(a))}</th>' for a in E2E) + '</tr><tr>'
            + '<th>LMUL</th><th>winning unroll</th><th class="n">Mcyc</th>' * len(E2E) + '</tr></thead>')
    body = ''.join(f'<tr><td>{E(r["slot"])}</td><td>{E(r["layout"])}</td>' + ''.join(cell(r[a]) for a in E2E) + '</tr>'
                   for r in trs)
    legend = ('<p class="note">Unroll names as in the kernels: <code>u</code> + dimension (or <code>U</code> in the '
              'exhaustive dInput / dWeights suites) = register block of that loop (<code>n</code> image, <code>k</code> '
              'output channel, <code>c</code> input channel, <code>h</code>/<code>w</code> output row / column); '
              '<code>ur</code>, <code>us</code> = unrolled filter taps; <code>uv…</code> = SIMD strips along that '
              'dimension; <code>up…</code> = pipeline unroll; suffix = schedule (<code>sp</code>, <code>sl</code>, '
              '<code>ld</code>, <code>db</code>). Mcyc = batch 32 (conv1_2 / conv2_2 forward: per-image run × 32). '
              '“others” = best kernel of each other LMUL ÷ the winner. Also in <code>lmul_unrolls.csv</code>.</p>')
    return (f'<details open><summary>Winning LMUL and unroll per layer, op and layout</summary>{legend}'
            f'<div class="tw"><table>{head}<tbody>{body}</tbody></table></div></details>')


# --------------------------------------------------------------------------------------------- P46 NCHW dW implementations
DW_ORDER = [('NCHW', 'direct · sp'), ('NCHW', 'direct · sl'), ('NCHW', 'direct · sl_pipe'), ('FLAT', 'direct · sp'),
            ('FLAT', 'direct · sl'), ('FLAT', 'direct · sl_pipe'), ('NCHW', 'gather · tiled'),
            ('NCHW', 'gather · untiled'), ('NCHW', 'packed · tiled'), ('NCHW', 'packed · full batch'),
            ('NCHW', 'im2col + GEMM')]
CONV_SHAPE = {'conv1_1': '3 → 32 ch, 32×32', 'conv1_2': '32 → 32 ch, 32×32', 'conv2_1': '32 → 64 ch, 16×16',
              'conv2_2': '64 → 64 ch, 16×16'}


def fig_nchw_dw():
    fig, axs = plt.subplots(2, 2, figsize=(12, 9.4))
    nf_seen = to_seen = False
    for ax, l in zip(axs.flat, PL.CONVS):
        rs = PL.by_lo[(l, 'dW')]
        keys = [k for k in DW_ORDER if any((r['layout'], r['method']) == k and r['arch'] in E2E for r in rs)]
        cell = {}
        for k in keys:
            for a in E2E:
                g = [r for r in rs if (r['layout'], r['method']) == k and r['arch'] == a]
                cell[(k, a)] = (PL.best(g), PL.best(g, pass_only=True), bool(g))
        bmin = {a: min(v[0]['cycles'] for (k, aa), v in cell.items() if aa == a and v[0]) for a in E2E}
        xmax = max(v[0]['cycles'] for v in cell.values() if v[0]) / 1e6
        for y, k in enumerate(keys):
            for j, a in enumerate(E2E):
                b, bp, any_run = cell[(k, a)]
                yy = y - 0.2 + 0.4 * j
                if not b:
                    if any_run:
                        to_seen = True
                        ax.text(xmax * 0.01, yy, '× all TIMEOUT', va='center', fontsize=7.5, color=CRITICAL)
                    continue
                nf = b['status'] != 'PASS'
                nf_seen |= nf
                ax.barh(yy, b['cycles'] / 1e6, 0.38, color=ARCH_COLOR[a], hatch='////' if nf else None,
                        edgecolor=SURF if nf else 'none', linewidth=0, zorder=3)
                if nf and bp:
                    ax.plot([bp['cycles'] / 1e6] * 2, [yy - 0.19, yy + 0.19], color=INK, lw=1.6, zorder=5)
                rel = b['cycles'] / bmin[a]
                end = max(b['cycles'], bp['cycles'] if (nf and bp) else 0) / 1e6
                lab = f'{b["cycles"] / 1e6:.0f}' + ('' if rel < 1.0005 else f'  {rel:.2f}×')
                if nf and bp:
                    lab += f'   (PASS {bp["cycles"] / 1e6:.0f})'
                ax.annotate(lab, (end, yy),
                            xytext=(3, 0), textcoords='offset points', va='center', fontsize=7.5,
                            fontweight='bold' if rel < 1.0005 else 'normal', color=INK)
        ax.set_yticks(range(len(keys)), [('FLAT ' if lay == 'FLAT' else '') + m for lay, m in keys])
        ax.set_ylim(len(keys) - 0.5, -0.6)
        ax.set_xlim(0, xmax * 1.5)
        nh = {a: PL.best([r for r in rs if r['layout'] == 'NHWC' and r['arch'] == a]) for a in E2E}
        ax.set_title(f'{l}  ({CONV_SHAPE[l]})', loc='left')
        ax.set_xlabel('Mcycles, batch 32  ·  NHWC direct for reference: '
                      + ' / '.join(f'{nh[a]["cycles"] / 1e6:.0f}' for a in E2E if nh[a]))
        ax.grid(axis='y', visible=False)
    h = [Patch(color=ARCH_COLOR[a], label=al(a)) for a in E2E]
    if nf_seen:
        h += [Patch(facecolor=MUTED, edgecolor=SURF, hatch='////', label='fastest run is a numerical FAIL'),
              Line2D([], [], color=INK, lw=1.6, label='fastest PASS of that implementation')]
    axs[0][1].legend(handles=h, loc='upper left', bbox_to_anchor=(1.0, 1.0))
    header(fig, 'NCHW dWeights: every implementation measured on the board, per layer',
           'fastest completed unroll of each implementation (batch 32) · label = Mcycles and × the fastest NCHW-side '
           'implementation on that bitstream (bold = fastest) · FLAT = NCHW stored with padded rows · '
           'numerical FAILs plotted like PASS', top_in=1.0)
    fig.subplots_adjust(hspace=0.42, wspace=0.42)
    n = save(fig, 'P46_nchw_dW')
    CAP[n] = ('NCHW dWeights implementations', 'Direct (TileMind sp, slide sl, pipelined sl_pipe), FLAT, gather, '
              'packed and im2col + GEMM for each conv layer on L2·1024 and L4·2048.')
    return n


# --------------------------------------------------------------------------------------------- P47-P49 packed vs gather
CMP_MD = W / 'conv/tilemind_flow/minivggnet/_shared/dweights/gather_comparison/fpga_single_sweep/board_runs/COMPARISON.md'
CMP_ARCHS = ['L4_V512', 'L2_V1024', 'L4_V2048', 'L2_V4096', 'L4_V4096']
CMP_METHODS = ['Packed TN1/TN2', 'Packed full TN32', 'Flow packed', 'Direct gather untiled', 'Direct gather tiled']
CMP_LABEL = {'Packed TN1/TN2': 'packed · TN1/TN2 batch blocking', 'Packed full TN32': 'packed · full batch TN32',
             'Flow packed': 'packed · TileMind cache tiles', 'Direct gather untiled': 'gather · untiled',
             'Direct gather tiled': 'gather · cache tiles'}
CMP_COLOR = dict(zip(CMP_METHODS, S[:5]))   # validated categorical slots in fixed order
CMP_SUB = ('median of 3 numerical-PASS board runs, batch 32 · timer covers X padding and the whole dWeights call; '
           'packed also pays packing and the partial-dW combine;\ngather offsets (geometry only) are computed outside '
           'the timer · source: _shared/dweights/gather_comparison/fpga_single_sweep/board_runs/COMPARISON.md')


def read_cmp():
    data = {}
    for ln in CMP_MD.read_text().splitlines():
        cells = [c.strip() for c in ln.strip().strip('|').split('|')]
        if len(cells) == 7 and cells[0] in CMP_ARCHS:
            for m, v in zip(CMP_METHODS, cells[2:]):
                data[(cells[0], cells[1], m)] = float(v) if v.replace('.', '', 1).isdigit() else v
    return data


def fig_cmp_methods(data):
    fig, axs = plt.subplots(2, 2, figsize=(12, 10.5))
    for ax, l in zip(axs.flat, PL.CONVS):
        ms = [m for m in CMP_METHODS if any(data.get((a, l, m)) != 'n/a' for a in CMP_ARCHS)]
        hgt = 0.84 / len(ms)
        xmax = max(v for (a, ll, m), v in data.items() if ll == l and isinstance(v, float))
        for y, a in enumerate(CMP_ARCHS):
            vals = {m: data.get((a, l, m)) for m in ms}
            best = min((v for v in vals.values() if isinstance(v, float)), default=None)
            for j, m in enumerate(ms):
                v = vals[m]
                yy = y - 0.42 + hgt * (j + 0.5)
                if isinstance(v, float):
                    ax.barh(yy, v, hgt * 0.9, color=CMP_COLOR[m], zorder=3)
                    rel = v / best
                    ax.annotate(f'{v:.0f}' + ('' if rel < 1.0005 else f'  {rel:.2f}×'), (v, yy), xytext=(3, 0),
                                textcoords='offset points', va='center', fontsize=7,
                                fontweight='bold' if rel < 1.0005 else 'normal', color=INK)
                elif isinstance(v, str) and v.startswith('TIMEOUT'):
                    ax.text(xmax * 0.01, yy, '× TIMEOUT', va='center', fontsize=7, color=CRITICAL)
        ax.set_yticks(range(len(CMP_ARCHS)), [al(a) for a in CMP_ARCHS])
        ax.set_ylim(len(CMP_ARCHS) - 0.5, -0.55)
        ax.set_xlim(0, xmax * 1.28)
        ax.set_title(f'{l}  ({CONV_SHAPE[l]})', loc='left')
        ax.set_xlabel('Mcycles, batch 32')
        ax.grid(axis='y', visible=False)
    axs[0][1].legend(handles=[Patch(color=CMP_COLOR[m], label=CMP_LABEL[m]) for m in CMP_METHODS],
                     loc='upper left', bbox_to_anchor=(1.0, 1.0))
    header(fig, 'NCHW dWeights: three packed im2col + GEMM versions and two direct-gather versions',
           CMP_SUB + ' · label = Mcycles and × the fastest of the row (bold)', top_in=1.15)
    fig.subplots_adjust(hspace=0.3, wspace=0.28)
    n = save(fig, 'P47_nchw_dW_packed_gather')
    CAP[n] = ('Packed vs gather, all versions', 'conv1_1 and conv2_1 have only the TileMind packed version and the two '
              'gathers; the historical TN1/TN2 and full-batch packed baselines exist for conv1_2 and conv2_2.')
    return n


def fig_cmp_slopes(data):
    layers = ['conv1_2', 'conv2_2']
    xs = {'Packed full TN32': 0, 'Packed TN1/TN2': 0.5, 'Flow packed': 1, 'Direct gather untiled': 0,
          'Direct gather tiled': 1}
    fam = {'packed': ['Packed full TN32', 'Packed TN1/TN2', 'Flow packed'],
           'gather': ['Direct gather untiled', 'Direct gather tiled']}
    fig, axs = plt.subplots(2, len(CMP_ARCHS), figsize=(13, 7.2))
    for r, l in enumerate(layers):
        for c, a in enumerate(CMP_ARCHS):
            ax = axs[r][c]
            ys = []
            for fname, ms in fam.items():
                pts = [(xs[m], data[(a, l, m)], m) for m in ms if isinstance(data.get((a, l, m)), float)]
                if len(pts) > 1:
                    ax.plot([p_[0] for p_ in pts], [p_[1] for p_ in pts], color=MUTED, lw=1.4,
                            ls='-' if fname == 'packed' else '--', zorder=2)
                for x, v, m in pts:
                    ys.append(v)
                    ax.scatter(x, v, s=58, color=CMP_COLOR[m], edgecolor=SURF, linewidth=1.3, zorder=4)
                    ax.annotate(f'{v:.0f}', (x, v), xytext=(7, 0), textcoords='offset points', va='center',
                                fontsize=7.5, color=INK)
                tos = [m for m in ms if isinstance(data.get((a, l, m)), str) and data[(a, l, m)].startswith('TIMEOUT')]
                for k_, m in enumerate(tos):
                    ax.text(0.03, 0.04 + 0.08 * (k_ + (2 if fname == 'gather' else 0)), f'× {CMP_LABEL[m]}: TIMEOUT',
                            transform=ax.transAxes, fontsize=6.5, color=CRITICAL)
            if ys:
                lo, hi = min(ys), max(ys)
                pad = (hi - lo) * 0.25 + hi * 0.03
                ax.set_ylim(lo - pad, hi + pad)
            ax.set_xlim(-0.25, 1.35)
            ax.set_xticks([0, 0.5, 1], ['no cache\ntiles', 'batch\nblocking', 'cache\ntiles'] if r == 1 else ['', '', ''],
                          fontsize=7.5)
            ax.grid(axis='x', visible=False)
            if r == 0:
                ax.set_title(al(a), loc='left')
            if c == 0:
                ax.set_ylabel(f'{l}\nMcycles, batch 32', color=INK)
    h = [Line2D([], [], ls='', marker='o', color=CMP_COLOR[m], ms=7, label=CMP_LABEL[m]) for m in CMP_METHODS]
    h += [Line2D([], [], color=MUTED, lw=1.4, label='packed (im2col + GEMM)'),
          Line2D([], [], color=MUTED, lw=1.4, ls='--', label='direct gather (vluxei32.v)')]
    axs[0][-1].legend(handles=h, loc='upper left', bbox_to_anchor=(1.02, 1.0))
    header(fig, 'Packing and cache tiling are separate choices: vertical gap = packing, slope = cache tiling',
           CMP_SUB, top_in=1.15)
    fig.subplots_adjust(hspace=0.15, wspace=0.42)
    n = save(fig, 'P48_nchw_dW_packing_vs_tiling')
    CAP[n] = ('Packing vs cache tiling', 'conv1_2 and conv2_2, where all five versions exist. Solid line = packed '
              '(full batch → TN1/TN2 batch blocking → TileMind cache tiles), dashed = direct gather (untiled → tiled).')
    return n


def fig_cmp_winner(data):
    M, rows = [], PL.CONVS
    for l in rows:
        row = []
        for a in CMP_ARCHS:
            pk = {m: data.get((a, l, m)) for m in CMP_METHODS[:3]}
            ga = {m: data.get((a, l, m)) for m in CMP_METHODS[3:]}
            bp = min(((v, m) for m, v in pk.items() if isinstance(v, float)), default=None)
            bg = min(((v, m) for m, v in ga.items() if isinstance(v, float)), default=None)
            if bp and bg:
                row.append((bp[0] / bg[0], bp[1], bg[1]))
            elif bg:
                row.append(('gather only', None, bg[1]))
            else:
                row.append(None)
        M.append(row)
    fig, ax = plt.subplots(figsize=(10, 3.6))
    norm = matplotlib.colors.LogNorm(0.5, 2)
    ax.grid(False)
    for i in range(len(rows)):
        for j in range(len(CMP_ARCHS)):
            v = M[i][j]
            if v is None:
                continue
            if isinstance(v[0], str):
                ax.add_patch(plt.Rectangle((j - 0.48, i - 0.46), 0.96, 0.92, color='#f1f0ec', lw=0))
                ax.text(j, i, 'packed all TIMEOUT\n→ gather', ha='center', va='center', fontsize=7.5, color=INK2)
                continue
            r, mp, mg = v
            ax.add_patch(plt.Rectangle((j - 0.48, i - 0.46), 0.96, 0.92, color=PL.DIV(norm(r)), lw=0))
            win = (f'gather {r:.2f}×\n{CMP_LABEL[mg].split(" · ")[1]}' if r > 1 else
                   f'packed {1 / r:.2f}×\n{CMP_LABEL[mp].split(" · ")[1]}')
            ax.text(j, i, win, ha='center', va='center', fontsize=7.8,
                    color='#ffffff' if abs(math.log(r)) > math.log(1.6) else INK)
    ax.set_xlim(-0.5, len(CMP_ARCHS) - 0.5)
    ax.set_ylim(len(rows) - 0.5, -0.5)
    ax.set_xticks(range(len(CMP_ARCHS)), [al(a) for a in CMP_ARCHS])
    ax.set_yticks(range(len(rows)), rows)
    ax.xaxis.tick_top()
    for sp in ax.spines.values():
        sp.set_visible(False)
    ax.tick_params(length=0)
    sm = plt.cm.ScalarMappable(norm=norm, cmap=PL.DIV)
    cb = fig.colorbar(sm, ax=ax, fraction=0.03, pad=0.02, ticks=[0.5, 0.75, 1, 1.5, 2])
    cb.ax.set_yticklabels(['packed 2×', '1.33×', 'equal', '1.5×', 'gather 2×'])
    cb.ax.yaxis.set_minor_formatter(matplotlib.ticker.NullFormatter())
    cb.outline.set_visible(False)
    gw = [f'{rows[i]} on {al(CMP_ARCHS[j])}' for i in range(len(rows)) for j in range(len(CMP_ARCHS))
          if M[i][j] and not isinstance(M[i][j][0], str) and M[i][j][0] > 1]
    npk = sum(1 for row in M for v in row if v and not isinstance(v[0], str) and v[0] < 1)
    ncmp = sum(1 for row in M for v in row if v and not isinstance(v[0], str))
    header(fig, f'Best packed vs best gather: packed wins {npk} of {ncmp}; gather wins ' + ', '.join(gw),
           'cell = faster family, by how much, and which version of it · fastest of the three packed versions ÷ fastest '
           'of the two gathers · medians of 3 PASS runs', top_in=1.0)
    n = save(fig, 'P49_nchw_dW_packed_vs_gather')
    CAP[n] = ('Which family wins', 'Ratio of the best packed time to the best gather time on each bitstream.')
    return n


# --------------------------------------------------------------------------------------------- P50 reduction vs im2col
def fig_reduction_vs_im2col(data):
    """NCHW dW: direct spatial-reduction kernel (lane-private accumulators over n,h,w + horizontal sum) vs the best
    im2col + GEMM (dW-suite im2col_gemm, packed TN1/TN2, full batch TN32, TileMind packed)."""
    RED, IM = S[0], S[1]
    fig, axs = plt.subplots(1, 2, figsize=(12, 5.6), sharey=True)
    summary = {}
    for ax, a in zip(axs, E2E):
        xmax = 0
        for y, l in enumerate(PL.CONVS):
            g = [r for r in PL.by_lo[(l, 'dW')] if r['arch'] == a and r['layout'] == 'NCHW' and r['algorithm'] == 'direct']
            b_any, b_pass = PL.best(g), PL.best(g, pass_only=True)
            cands = [(r['cycles'] / 1e6, 'im2col + GEMM (dW suite)') for r in PL.by_lo[(l, 'dW')]
                     if r['arch'] == a and r['algorithm'] == 'im2col_gemm' and PL.done(r) and r['status'] == 'PASS']
            cands += [(data[(a, l, m)], CMP_LABEL[m]) for m in CMP_METHODS[:3] if isinstance(data.get((a, l, m)), float)]
            im = min(cands) if cands else None
            bars = []
            if b_pass:
                bars.append(('red', b_pass['cycles'] / 1e6, 'reduction', False))
            if b_any and (not b_pass or b_any['cycles'] < b_pass['cycles']):
                bars.append(('red', b_any['cycles'] / 1e6, 'reduction · numerical FAIL', True))
            if im:
                bars.append(('im', im[0], im[1], False))
            hgt = 0.8 / max(len(bars), 1)
            for j, (kind, v, lab, nf) in enumerate(bars):
                yy = y - 0.4 + hgt * (j + 0.5)
                ax.barh(yy, v, hgt * 0.88, color=RED if kind == 'red' else IM, hatch='////' if nf else None,
                        edgecolor=SURF if nf else 'none', linewidth=0, zorder=3)
                ax.annotate(f'{v:.0f}  {lab}', (v, yy), xytext=(4, 0), textcoords='offset points', va='center',
                            fontsize=7.6, color=INK)
                xmax = max(xmax, v)
            ref = b_pass['cycles'] / 1e6 if b_pass else None
            if im and ref:
                txt = (f'im2col {ref / im[0]:.2f}× faster' if im[0] < ref else f'reduction {im[0] / ref:.2f}× faster')
            elif im and b_any:
                v = b_any['cycles'] / 1e6
                txt = ('no PASS reduction\n' + (f'FAIL run {im[0] / v:.2f}× faster' if v < im[0] else
                                                  f'im2col {v / im[0]:.2f}× faster than FAIL run'))
            else:
                txt = ''
            summary[(a, l)] = (ref, im[0] if im else None)
            ax.annotate(txt, (1, y), xycoords=('axes fraction', 'data'), xytext=(6, 0), textcoords='offset points',
                        va='center', fontsize=9, fontweight='bold', color=INK)
        ax.set_xlim(0, xmax * 2.15)
        ax.set_title(al(a), loc='left')
        ax.set_xlabel('Mcycles, batch 32')
        ax.grid(axis='y', visible=False)
    axs[0].set_yticks(range(len(PL.CONVS)), [f'{l}\n({CONV_SHAPE[l]})' for l in PL.CONVS])
    axs[0].set_ylim(len(PL.CONVS) - 0.5, -0.55)
    h = [Patch(color=RED, label='NCHW spatial reduction (direct), fastest run')]
    if not PL.NF_AS_PASS:
        h.append(Patch(facecolor=RED, edgecolor=SURF, hatch='////', label='same, faster run with a numerical FAIL'))
    h.append(Patch(color=IM, label='best im2col + GEMM (version named on the bar)'))
    fig.legend(handles=h, loc='upper center', bbox_to_anchor=(0.5, 0.0), ncols=3, frameon=False)
    header(fig, 'NCHW dWeights: spatial reduction vs the best im2col + GEMM',
           'reduction = direct NCHW kernel, vector over the spatial axis, lane-private accumulators and a horizontal '
           'sum (TileMind for conv1_1 / conv2_1, dW suite for conv1_2 / conv2_2), fastest unroll · im2col = fastest of the dW-suite im2col_gemm '
           'and the three\npacked versions (median of 3 PASS) · numerical FAILs plotted like PASS · batch 32, padding and '
           'packing inside the timer', top_in=1.05)
    fig.subplots_adjust(wspace=0.62, bottom=0.14)
    n = save(fig, 'P50_nchw_dW_reduction_vs_im2col')
    CAP[n] = ('Reduction vs im2col', 'NCHW dWeights per layer on L2·1024 and L4·2048.')
    return n


# --------------------------------------------------------------------------------------------- P51-P52 gather/NCHW/FLAT, best vs NHWC
GATHER_COLOR = S[6]
DW_FAM = [('gather', 'NCHW gather (vluxei32.v)', GATHER_COLOR,
           lambda r: r['layout'] == 'NCHW' and r['algorithm'].startswith('direct_gather')),
          ('NCHW', 'NCHW direct (spatial reduction)', LAYOUT_COLOR['NCHW'],
           lambda r: r['layout'] == 'NCHW' and r['algorithm'] == 'direct'),
          ('FLAT', 'FLAT direct (spatial reduction)', LAYOUT_COLOR['FLAT'], lambda r: r['layout'] == 'FLAT')]
DW_NHWC = ('NHWC', 'NHWC direct', LAYOUT_COLOR['NHWC'], lambda r: r['layout'] == 'NHWC')


def dw_best(l, a, pred):
    g = [r for r in PL.by_lo[(l, 'dW')] if r['arch'] == a and pred(r)]
    return PL.best(g), PL.best(g, pass_only=True), bool(g)


def fig_dw_three():
    fig, axs = plt.subplots(1, 2, figsize=(12, 6.4), sharey=True)
    for ax, a in zip(axs, E2E):
        xmax = max((dw_best(l, a, f[3])[0] or {'cycles': 0})['cycles'] for l in PL.CONVS for f in DW_FAM) / 1e6
        for y, l in enumerate(PL.CONVS):
            hgt = 0.8 / len(DW_FAM)
            vals = {}
            for j, (key, lab, col, pred) in enumerate(DW_FAM):
                b_any, b_pass, has = dw_best(l, a, pred)
                yy = y - 0.4 + hgt * (j + 0.5)
                if b_pass:
                    v = b_pass['cycles'] / 1e6
                    vals[key] = v
                    ax.barh(yy, v, hgt * 0.88, color=col, zorder=3)
                    txt = f'{v:.0f}'
                    if b_any['cycles'] < b_pass['cycles']:
                        f = b_any['cycles'] / 1e6
                        ax.scatter(f, yy, s=30, marker='D', facecolor=SURF, edgecolor=INK, linewidth=1.1, zorder=5)
                        txt += f'   (◇ FAIL run {f:.0f})'
                    ax.annotate(txt, (v, yy), xytext=(4, 0), textcoords='offset points', va='center', fontsize=7.5,
                                color=INK)
                elif b_any:
                    v = b_any['cycles'] / 1e6
                    ax.barh(yy, v, hgt * 0.88, color=col, hatch='////', edgecolor=SURF, linewidth=0, zorder=3)
                    ax.annotate(f'{v:.0f}  no PASS run', (v, yy), xytext=(4, 0),
                                textcoords='offset points', va='center', fontsize=7.5, color=INK)
                elif has:
                    ax.text(xmax * 0.01, yy, '× all TIMEOUT', va='center', fontsize=7.5, color=CRITICAL)
            if vals:
                order = sorted(vals.items(), key=lambda kv: kv[1])
                txt = f'{order[0][0]} fastest' + (f'\n{order[1][1] / order[0][1]:.2f}× ahead of {order[1][0]}'
                                                  if len(order) > 1 else '')
                ax.annotate(txt, (1, y), xycoords=('axes fraction', 'data'), xytext=(6, 0), textcoords='offset points',
                            va='center', fontsize=8.8, fontweight='bold', color=INK)
        ax.set_xlim(0, xmax * 1.9)
        ax.set_title(al(a), loc='left')
        ax.set_xlabel('Mcycles, batch 32 (fastest unroll)')
        ax.grid(axis='y', visible=False)
    axs[0].set_yticks(range(len(PL.CONVS)), [f'{l}\n({CONV_SHAPE[l]})' for l in PL.CONVS])
    axs[0].set_ylim(len(PL.CONVS) - 0.5, -0.55)
    h = [Patch(color=c, label=lab) for _, lab, c, _ in DW_FAM]
    if not PL.NF_AS_PASS:
        h += [Line2D([], [], ls='', marker='D', mfc=SURF, mec=INK, ms=6, label='faster run with a numerical FAIL'),
              Patch(facecolor=MUTED, edgecolor=SURF, hatch='////', label='only numerical-FAIL runs')]
    fig.legend(handles=h, loc='upper center', bbox_to_anchor=(0.5, 0.0), ncols=3, frameon=False)
    header(fig, 'NCHW dWeights: gather vs plain NCHW vs FLAT',
           'fastest completed kernel of each family (any unroll, schedule, tiled or untiled; numerical FAILs plotted '
           'like PASS) · batch 32 · right: the fastest family and its lead over the second', top_in=0.95)
    fig.subplots_adjust(wspace=0.85, bottom=0.13)
    n = save(fig, 'P51_nchw_dW_gather_nchw_flat')
    CAP[n] = ('NCHW dWeights: gather, NCHW, FLAT', 'The three NCHW-side direct families on L2·1024 and L4·2048.')
    return n


def fig_dw_best_vs_nhwc():
    rows = PL.CONVS + ['all four']
    fig, axs = plt.subplots(1, 2, figsize=(12, 5.4), sharey=True)
    fams_seen = set()
    for ax, a in zip(axs, E2E):
        tot_b = tot_h = 0
        pick = {}
        for l in PL.CONVS:
            cands = [(dw_best(l, a, pred)[1], key) for key, _, _, pred in DW_FAM]
            cands = [(b, k) for b, k in cands if b]
            bn = min(cands, key=lambda t: t[0]['cycles']) if cands else None
            hn = dw_best(l, a, DW_NHWC[3])[1]
            pick[l] = (bn, hn)
            tot_b += bn[0]['cycles'] if bn else 0
            tot_h += hn['cycles'] if hn else 0
        xmax = max(tot_b, tot_h) / 1e6
        for y, l in enumerate(rows):
            if l == 'all four':
                ax.axhspan(y - 0.5, y + 0.5, color='#f1f0ec', zorder=0)
                bars = [(tot_b / 1e6, MUTED, 'best NCHW side, summed'), (tot_h / 1e6, LAYOUT_COLOR['NHWC'], 'NHWC')]
                b_v, h_v = tot_b, tot_h
            else:
                bn, hn = pick[l]
                fam = {k: (lab, c) for k, lab, c, _ in DW_FAM}
                bars = []
                if bn:
                    fams_seen.add(bn[1])
                    bars.append((bn[0]['cycles'] / 1e6, fam[bn[1]][1],
                                 bn[1]))
                if hn:
                    bars.append((hn['cycles'] / 1e6, LAYOUT_COLOR['NHWC'], 'NHWC'))
                b_v, h_v = (bn[0]['cycles'] if bn else None), (hn['cycles'] if hn else None)
            for j, (v, col, lab) in enumerate(bars):
                yy = y - 0.2 + 0.4 * j
                ax.barh(yy, v, 0.36, color=col, zorder=3)
                ax.annotate(f'{v:.0f}  {lab}', (v, yy), xytext=(4, 0), textcoords='offset points', va='center',
                            fontsize=7.6, color=INK)
            if b_v and h_v:
                txt = f'NHWC {b_v / h_v:.2f}× faster' if h_v < b_v else f'NCHW side {h_v / b_v:.2f}× faster'
                ax.annotate(txt, (1, y), xycoords=('axes fraction', 'data'), xytext=(6, 0), textcoords='offset points',
                            va='center', fontsize=9, fontweight='bold', color=INK)
        ax.set_xlim(0, xmax * 1.6)
        ax.set_title(al(a), loc='left')
        ax.set_xlabel('Mcycles, batch 32 (fastest kernel)')
        ax.grid(axis='y', visible=False)
    axs[0].set_yticks(range(len(rows)), [l if l == 'all four' else f'{l}\n({CONV_SHAPE[l]})' for l in rows])
    axs[0].set_ylim(len(rows) - 0.5, -0.55)
    h = [Patch(color=c, label=f'best NCHW side = {lab}') for k, lab, c, _ in DW_FAM if k in fams_seen]
    h += [Patch(color=LAYOUT_COLOR['NHWC'], label='NHWC direct'), Patch(color=MUTED, label='NCHW side, sum of the best per layer')]
    fig.legend(handles=h, loc='upper center', bbox_to_anchor=(0.5, 0.0), ncols=3, frameon=False)
    header(fig, 'dWeights: the best of gather / NCHW / FLAT against NHWC',
           'per layer the fastest kernel of the three NCHW-side families vs the fastest NHWC kernel (numerical FAILs '
           'plotted like PASS) · '
           'batch 32 · last row: the four conv layers summed', top_in=0.95)
    fig.subplots_adjust(wspace=0.62, bottom=0.15)
    n = save(fig, 'P52_dW_best_nchw_vs_nhwc')
    CAP[n] = ('Best NCHW side vs NHWC (dWeights)', 'Per layer, the winner of the previous figure against NHWC.')
    return n


# --------------------------------------------------------------------------------------------- P53 FC tiling
def fig_fc_tiling():
    ps = [p_ for p_ in PL.pairs if p_['layer'] in ('fc1', 'fc2') and isinstance(PL.pair_speedup(p_), float)]
    keys = [(l, o) for l in ('fc1', 'fc2') for o in ('fwd', 'dIn', 'dW') if any((p_['layer'], p_['op']) == (l, o) for p_ in ps)]
    archs = [a for a in ARCH_COLOR if any(p_['arch'] == a for p_ in ps)]   # ordinal: L2·1024, L2·4096, L4·2048
    fig, ax = plt.subplots(figsize=(10.5, 0.95 * len(keys) + 1.9))
    ax.axvspan(1 / 1.01, 1.01, color='#f1f0ec', zorder=0)
    hgt = 0.8 / len(archs)
    big = []
    for y, k in enumerate(keys):
        for j, a in enumerate(archs):
            q = [p_ for p_ in ps if (p_['layer'], p_['op']) == k and p_['arch'] == a]
            if not q:
                continue
            p_ = q[0]
            v = PL.pair_speedup(p_)
            if abs(v - 1) > 0.02:
                big.append((v, k, a))
            yy = y - 0.4 + hgt * (j + 0.5)
            ax.barh(yy, v - 1, hgt * 0.86, left=1, color=ARCH_COLOR.get(a, MUTED), zorder=3)
            t, u = int(p_['tiled_cycles']) / 1e6, int(p_['untiled_cycles']) / 1e6
            ax.annotate(f'{v:.3f}×   (tiled {t:.2f} · untiled {u:.2f} M)', (max(v, 1), yy),
                        xytext=(5, 0), textcoords='offset points', va='center', fontsize=8, color=INK)
    ax.axvline(1, color=INK2, lw=0.9, zorder=4)
    ax.set_xscale('log')
    ax.set_xlim(0.96, 1.16)
    ax.set_xticks([0.97, 0.99, 1, 1.01, 1.03, 1.05, 1.1], ['0.97×', '0.99×', '1×', '1.01×', '1.03×', '1.05×', '1.1×'])
    ax.xaxis.set_minor_locator(matplotlib.ticker.NullLocator())
    ax.set_yticks(range(len(keys)), [f'{PL.LAYER_LABEL[l]} {OPL[o]}' for l, o in keys])
    ax.set_ylim(len(keys) - 0.5, -0.6)
    ax.set_xlabel('untiled ÷ tiled time, same unroll (> 1: the cache tiles help) · grey band ±1%')
    ax.grid(axis='y', visible=False)
    ax.legend(handles=[Patch(color=ARCH_COLOR.get(a, MUTED), label=al(a)) for a in archs], loc='upper left',
              bbox_to_anchor=(1.0, 1.0))
    t = ('FC cache tiling: ' + ', '.join(f'{PL.LAYER_LABEL[k[0]]} {OPL[k[1]]} {v:.2f}× on {al(a)}' for v, k, a in big)
         + '; everything else within ±2%')
    header(fig, t, 'fastest tiled FC kernel (Pluto tiles) with its cache-tile loops removed, same register unroll and '
           'LMUL · batch 32 · FC1 4096 → 512, FC2 512 → 100 · FC1 dInput and the SGD update have no untiled pair')
    n = save(fig, 'P53_fc_tiling')
    CAP[n] = ('FC: cache tiling', 'Tiled vs untiled time of the fastest FC kernels.')
    return n

# --------------------------------------------------------------------------------------------- page
PAGE = """<title>MiniVGGNet Results by Block</title>
<meta name="claude:viewport-fit-sides" content="cover">
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=IBM+Plex+Sans:wght@400;500;600&family=Space+Grotesk:wght@500;600&display=swap">
<style>
:root { --bg:#f4f4f1; --surface:#fcfcfb; --fg:#0b0b0b; --fg2:#52514e; --muted:#898781; --line:#e1e0d9; --accent:#1c5cab;
  --chip:#e8ecf3; --font-display:"Space Grotesk","IBM Plex Sans",system-ui,sans-serif;
  --font-body:"IBM Plex Sans",system-ui,-apple-system,"Segoe UI",sans-serif; }
@media (prefers-color-scheme: dark) { :root:not([data-theme="light"]) { --bg:#121211; --surface:#1a1a19; --fg:#f0efec;
  --fg2:#c3c2b7; --muted:#8f8d86; --line:#2f2f2c; --accent:#86b6ef; --chip:#23272e; color-scheme:dark; } }
:root[data-theme="dark"] { --bg:#121211; --surface:#1a1a19; --fg:#f0efec; --fg2:#c3c2b7; --muted:#8f8d86; --line:#2f2f2c;
  --accent:#86b6ef; --chip:#23272e; color-scheme:dark; }
body { background:var(--bg); color:var(--fg); font-family:var(--font-body); font-size:15px; line-height:1.55; }
.wrap { max-width:1080px; margin:0 auto; padding-block:28px 64px;
  padding-left:max(16px, env(safe-area-inset-left, 0px)); padding-right:max(16px, env(safe-area-inset-right, 0px)); }
h1, h2 { font-family:var(--font-display); margin:0; text-wrap:balance; }
h1 { font-size:30px; font-weight:600; }
h2 { font-size:22px; font-weight:600; padding-top:26px; border-top:1px solid var(--line); }
h3 { font-size:15px; font-weight:600; margin:0; }
p, li { color:var(--fg2); max-width:72ch; }
p { margin:0; }
ul { margin:0; padding-left:20px; }
.lede { display:grid; gap:10px; margin-bottom:16px; }
nav { position:sticky; top:env(safe-area-inset-top, 0px); z-index:5; background:var(--bg); padding-block:10px;
  display:flex; flex-wrap:wrap; gap:6px; border-bottom:1px solid var(--line); }
body::before { content:""; position:fixed; inset:0 0 auto; height:env(safe-area-inset-top, 0px); z-index:10; background:var(--bg); }
nav a { font-size:13px; font-weight:500; text-decoration:none; color:var(--fg); background:var(--chip); padding:4px 10px; border-radius:999px; }
nav a:hover, nav a:focus-visible { background:var(--accent); color:var(--surface); outline:none; }
a { color:var(--accent); }
section { display:grid; gap:16px; margin-top:24px; scroll-margin-top:60px; }
figure { margin:0; display:grid; gap:8px; }
.plate { background:#fcfcfb; border:1px solid var(--line); border-radius:6px; padding:10px; }
.plate img { display:block; width:100%; height:auto; }
figcaption { display:grid; gap:2px; }
figcaption p { font-size:14px; }
.num { font-size:12px; color:var(--muted); font-weight:500; letter-spacing:.04em; text-transform:uppercase; }
details { border:1px solid var(--line); border-radius:6px; background:var(--surface); }
summary { cursor:pointer; padding:8px 12px; font-size:14px; font-weight:500; }
summary:focus-visible { outline:2px solid var(--accent); outline-offset:2px; }
.note { font-size:13px; padding:0 12px 8px; max-width:none; }
.tw { overflow-x:auto; min-width:0; }
table { border-collapse:collapse; width:100%; font-size:12.5px; font-variant-numeric:tabular-nums; }
th, td { text-align:left; padding:5px 8px; border-top:1px solid var(--line); vertical-align:top; }
th { color:var(--fg2); font-weight:500; font-size:11.5px; text-transform:uppercase; letter-spacing:.04em; white-space:nowrap; }
td code { font-size:12px; }
td.n, th.n { text-align:right; white-space:nowrap; }
td.lm { font-weight:600; white-space:nowrap; }
td.na { color:var(--muted); }
td.to { color:#b42f2f; }
.sub { color:var(--fg2); font-size:11.5px; }
.nf { color:#9a6a00; font-size:11.5px; white-space:nowrap; }
@media (max-width:600px) { h1 { font-size:24px; } body { font-size:14px; } }
@media (prefers-reduced-motion: no-preference) { html { scroll-behavior:smooth; } }
</style>
<div class="wrap">
<header class="lede">
<h1>MiniVGGNet on Ara: results by block</h1>
<p>The presentation set: one question per figure, in network order (block 1, block 2, FC), then what holds across all
layers. Board measurements of single kernels on the Ara/CVA6 FPGA bitstreams L2&nbsp;·&nbsp;1024 and L4&nbsp;·&nbsp;2048, batch&nbsp;32; no whole-network run on the board yet.
Every board run, layer by layer, is on the <a href="{FULL}">full measurement page</a>.</p>
<ul>
<li>Network and block figures add up the fastest board-measured kernel of every slot (<code>networks/minivggnet_e2e/selection_draft.csv</code>);
NCHW = NCHW or FLAT per slot, MIX = block 1 NCHW with the layout change in MaxPool1.</li>
<li>BN1–BN4 count twice. BN in NHWC parts uses the NCHW BN time until the NHWC BN is tuned (G1).</li>
<li>conv1_1 dInput is not part of a step (the image gradient is unused); fc2 dInput has no kernel yet (G2).</li>
<li>Sums of isolated kernel times, not the running network: no ReLU / dropout glue, different cache state.</li>
</ul>
</header>
<nav aria-label="Sections">{NAV}</nav>
{BODY}
</div>
"""


def write_page(groups):
    E = html.escape
    nav = ''.join(f'<a href="#{gid}">{E(name)}</a>' for gid, name, _ in groups)
    body, k = [], 0
    for gid, name, figs in groups:
        sec = [f'<section id="{gid}"><h2>{E(name)}</h2>']
        for f in figs:
            k += 1
            title, cap = CAP[f]
            sec.append(f'<figure><div class="plate"><img src="{f}" alt="{E(title)}" loading="lazy"></div>'
                       f'<figcaption><span class="num">Figure {k} · {E(title)}</span><p>{E(cap)}</p></figcaption></figure>')
            if f in EXTRA:
                sec.append(EXTRA[f])
        sec.append('</section>')
        body.append('\n'.join(sec))
    (OUT / 'index.html').write_text(PAGE.replace('{FULL}', FULL_PAGE).replace('{NAV}', nav)
                                    .replace('{BODY}', '\n'.join(body)))


def main():
    groups = [
        ('overview', 'Overview', [fig_time_per_layer(), fig_networks()]),
        ('block1', 'Block 1', [fig_block('Block 1', 'P10'), fig_block_slots('Block 1', 'P11'),
                               fig_dw_methods('conv1_2', 'P12', 'Block 1')]),
        ('block2', 'Block 2', [fig_block('Block 2', 'P20'), fig_block_slots('Block 2', 'P21'),
                               fig_dw_methods('conv2_2', 'P22', 'Block 2')]),
        ('fc', 'FC', [fig_fc(), fig_fc_tiling()]),
        ('across', 'Across all layers', [fig_unroll_spread(), fig_tiling('NCHW'), fig_tiling('NHWC'), fig_scaling(), fig_efficiency(),
                                         fig_memory()]),
        ('lmul', 'LMUL and unrolls', [fig_lmul()]),
        ('nchwdw', 'NCHW dWeights', [fig_nchw_dw()]),
        ('packgather', 'NCHW dWeights: packed vs gather',
         [fig_cmp_methods(CMPD := read_cmp()), fig_cmp_slopes(CMPD), fig_cmp_winner(CMPD),
          fig_reduction_vs_im2col(CMPD), fig_dw_three(), fig_dw_best_vs_nhwc()]),
    ]
    EXTRA['P45_lmul.png'] = table_html(unroll_table())
    write_page(groups)
    for gid, name, figs in groups:
        for f in figs:
            print(f'{f:32s} {CAP[f][0]}')
    print('wrote', OUT / 'index.html')


if __name__ == '__main__':
    main()

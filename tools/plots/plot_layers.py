#!/usr/bin/env python3
"""Layer-by-layer comparison plots of every FPGA measurement of MiniVGGNet.

    python3 tools/plots/collect_measurements.py   # refresh results/plots/layer_comparison/measurements.csv
    python3 tools/plots/plot_layers.py            # figures + index.html in results/plots/layer_comparison/

Per layer:   <layer>/<layer>_0_memory.png       buffer requirement of every layout / algorithm, LLC 2 MiB line
Per op:      <layer>/<layer>_<op>_1_arch_layout   fastest completed run per architecture x layout
             <layer>/<layer>_<op>_2_unrolls       every unroll variant relative to the best of its arch/layout
             <layer>/<layer>_<op>_3_methods       algorithm / schedule / layout, best per architecture
             <layer>/<layer>_<op>_4_factors       unroll factors heatmap on the e2e bitstreams (L2_V1024, L4_V2048)
Summary:     summary/00_best_layout, 00_arch_scaling, 00_tiling, 00_memory
"Completed" = PASS or NUMERICAL_FAIL (the board run finished and printed a time); TIMEOUT / TRAP have no time.
"""
import csv, html, json, math, sys
from collections import Counter, defaultdict
from pathlib import Path

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.colors import LinearSegmentedColormap, Normalize
from matplotlib.lines import Line2D
from matplotlib.patches import Patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import memory_model as MM  # noqa: E402

W = MM.W
OUT = W / 'results/plots/layer_comparison'
ARCHS = ['L2_V256', 'L4_V512', 'L2_V1024', 'L4_V2048', 'L2_V4096', 'L4_V4096', 'L4_V8192']
E2E_ARCHS = ['L2_V1024', 'L4_V2048']
LAYERS = ['conv1_1', 'bn1_bn2', 'conv1_2', 'pool1', 'conv2_1', 'bn3_bn4', 'conv2_2', 'pool2', 'fc1', 'bn5', 'fc2',
          'softmax']
LAYER_LABEL = {'bn1_bn2': 'BN1 / BN2', 'bn3_bn4': 'BN3 / BN4', 'bn5': 'BN5', 'softmax': 'Softmax + CE loss',
               'pool1': 'MaxPool1', 'pool2': 'MaxPool2', 'fc1': 'FC1', 'fc2': 'FC2'}
OPS = ['fwd', 'dIn', 'dW', 'bwd', 'update']
OP_LABEL = {'fwd': 'forward', 'dIn': 'dInput', 'dW': 'dWeights', 'bwd': 'backward', 'update': 'SGD update'}
LAYOUTS = ['NCHW', 'FLAT', 'NHWC', 'NCHWc', 'NCHW→NHWC', 'NHWC→NCHW', 'NC', 'W non-transposed', 'W transposed']
# categorical slots of the validated reference palette (light mode); colour follows the entity in every figure
S = ['#2a78d6', '#eb6834', '#1baf7a', '#eda100', '#e87ba4', '#008300', '#6250d6', '#e34948']
LAYOUT_COLOR = {'NCHW': S[0], 'FLAT': S[1], 'NHWC': S[2], 'NCHWc': S[3], 'NCHW→NHWC': S[4], 'NHWC→NCHW': S[4],
                'NC': S[0], 'W non-transposed': S[0], 'W transposed': S[6]}
ROLE_COLOR = dict(zip(MM.ROLES, S))
LMUL_COLOR = {1: '#86b6ef', 2: '#3987e5', 4: '#1c5cab', 8: '#0d366b'}  # ordinal blue ramp, validated --ordinal
CRITICAL = '#d03b3b'  # status: TIMEOUT (always with a × glyph and a label)
SURF, INK, INK2, MUTED, GRID, AXIS = '#fcfcfb', '#0b0b0b', '#52514e', '#898781', '#e1e0d9', '#c3c2b7'
LLC = 2 * 2**20
NF_AS_PASS = True  # user, 2026-11-19: plot numerical FAILs exactly like PASS runs (tables keep the board status)

plt.rcParams.update({
    'font.family': 'DejaVu Sans', 'font.size': 8.5, 'axes.titlesize': 9.5, 'axes.titleweight': 'bold',
    'axes.titlecolor': INK, 'axes.labelcolor': INK2, 'axes.edgecolor': AXIS, 'axes.linewidth': 0.8,
    'xtick.color': INK2, 'ytick.color': INK2, 'xtick.labelsize': 7.5, 'ytick.labelsize': 7.5,
    'axes.spines.top': False, 'axes.spines.right': False, 'axes.grid': True, 'axes.axisbelow': True,
    'grid.color': GRID, 'grid.linewidth': 0.6, 'figure.facecolor': SURF, 'axes.facecolor': SURF,
    'savefig.facecolor': SURF, 'legend.frameon': False, 'legend.fontsize': 7.5, 'hatch.linewidth': 1.0,
    'text.color': INK})


def arch_label(a):
    lanes, vlen = a.split('_')
    return f'{lanes} · {vlen[1:]}'


def method(r):
    a, s = r['algorithm'], r['schedule']
    s = s if s in ('ld', 'sl', 'db', 'sp', 'sl_pipe') else ''
    if a == 'direct':
        return f'direct · {s}' if s else 'direct'
    return {'im2col_gemm': 'im2col + GEMM', 'direct_gather': 'gather · tiled', 'direct_gather_tiled': 'gather · tiled',
            'direct_gather_untiled': 'gather · untiled', 'packed_tiled': 'packed · tiled',
            'packed_full_batch': 'packed · full batch', 'unroll': 'unrolled', 'simple (11-17)': 'simple (11-17 sweep)',
            'pluto_tiled': 'Pluto tiled · ' + (s or 'rvv'), 'vector_aware': 'vector-aware',
            'cache_first': 'cache-first'}.get(a, a)


def mem_alg(r):
    a = r['algorithm']
    return 'direct_gather' if a.startswith('direct_gather') else a if a in (
        'im2col_gemm', 'packed_tiled', 'packed_full_batch') else 'direct'


def done(r):
    return r['status'] in ('PASS', 'NUMERICAL_FAIL') and r['cycles'] != ''


def fmt_m(c):
    m = c / 1e6
    return f'{m:.0f}' if m >= 100 else f'{m:.1f}' if m >= 10 else f'{m:.2f}' if m >= 1 else f'{m:.3f}'


def save(fig, rel):
    p = OUT / rel
    p.parent.mkdir(parents=True, exist_ok=True)
    fig.savefig(p, dpi=150, bbox_inches='tight')
    fig.savefig(p.with_suffix('.pdf'), bbox_inches='tight')
    plt.close(fig)
    return rel


def header(fig, title, sub, top_in=0.8):
    h = fig.get_figheight()
    fig.text(0.01, 1 - 0.10 / h, title, ha='left', va='top', fontsize=11, fontweight='bold', color=INK)
    fig.text(0.01, 1 - 0.36 / h, sub, ha='left', va='top', fontsize=8, color=INK2)
    fig.subplots_adjust(top=1 - top_in / h)


# --------------------------------------------------------------------------------------------- data
rows = list(csv.DictReader(open(OUT / 'measurements.csv')))
for r in rows:
    r['status_board'] = r['status']
    if NF_AS_PASS and r['status'] == 'NUMERICAL_FAIL':
        r['status'] = 'PASS'
    r['cycles'] = int(r['cycles']) if r['cycles'] else ''
    r['lmul'] = int(r['lmul']) if r['lmul'] not in ('', None) else ''
    r['factors'] = json.loads(r['factors'])
    r['method'] = method(r)
# Same architectures for every op of a layer: keep an architecture only if it has a completed run (a time) in
# every op of that layer that has any completed run at all (an op that only timed out everywhere does not count).
_ops_arch = defaultdict(set)
for r in rows:
    if r['status'] in ('PASS', 'NUMERICAL_FAIL') and r['cycles'] != '':
        _ops_arch[(r['layer'], r['op'])].add(r['arch'])
LAYER_ARCHS, DROPPED = {}, {}
for layer in {r['layer'] for r in rows}:
    sets = [v for (l, _), v in _ops_arch.items() if l == layer]
    LAYER_ARCHS[layer] = set.intersection(*sets) if sets else set()
    DROPPED[layer] = sorted({r['arch'] for r in rows if r['layer'] == layer} - LAYER_ARCHS[layer], key=ARCHS.index)
rows = [r for r in rows if r['arch'] in LAYER_ARCHS[r['layer']]]
by_lo = defaultdict(list)
for r in rows:
    by_lo[(r['layer'], r['op'])].append(r)
pairs = [p for p in csv.DictReader(open(OUT / 'tiling_pairs.csv')) if p['arch'] in LAYER_ARCHS.get(p['layer'], ())]


def best(rs, pass_only=False):
    c = [r for r in rs if done(r) and (r['status'] == 'PASS' or not pass_only)]
    return min(c, key=lambda r: r['cycles']) if c else None


def batch_note(rs):
    b = {r['batch'] for r in rs}
    return 'per image (N = 1) per call' if b == {'1'} else 'batch 32 per call'


# --------------------------------------------------------------------------------------------- fig 1
def fig_arch_layout(layer, op, rs):
    archs = [a for a in ARCHS if any(r['arch'] == a for r in rs)]
    lays = [l for l in LAYOUTS if any(r['layout'] == l for r in rs)]
    fig, ax = plt.subplots(figsize=(max(5.2, 0.55 * len(archs) * len(lays) ** 0.6 + 2.6), 3.5))
    w = 0.8 / len(lays)
    ymax = 0
    flags = Counter()
    for i, a in enumerate(archs):
        cand = []
        for j, l in enumerate(lays):
            g = [r for r in rs if r['arch'] == a and r['layout'] == l]
            if not g:
                continue
            x = i - 0.4 + w * (j + 0.5)
            b, bp = best(g), best(g, True)
            if b is None:
                ax.plot(x, 0, marker='x', ms=6, mew=1.6, color=CRITICAL, clip_on=False, zorder=4)
                flags['to'] += 1
                continue
            v = b['cycles'] / 1e6
            ymax = max(ymax, v)
            nf = b['status'] == 'NUMERICAL_FAIL'
            ax.bar(x, v, w * 0.92, color=LAYOUT_COLOR[l], edgecolor=SURF if nf else 'none', linewidth=0,
                   hatch='////' if nf else None, zorder=3)
            if nf:
                flags['nf'] += 1
                if bp:
                    ax.plot(x, bp['cycles'] / 1e6, marker='_', ms=w * 38, mew=2, color=INK, zorder=5)
                    ymax = max(ymax, bp['cycles'] / 1e6)
                    flags['bp'] += 1
            cand.append((v, x))
        if cand:
            v, x = min(cand)
            ax.annotate(fmt_m(v * 1e6), (x, v), xytext=(0, 2), textcoords='offset points', ha='center',
                        va='bottom', fontsize=7, color=INK)
    ax.set_xticks(range(len(archs)), [arch_label(a) for a in archs])
    ax.set_xlim(-0.6, len(archs) - 0.4)
    ax.set_ylim(0, ymax * 1.12 if ymax else 1)
    ax.set_ylabel('Mcycles (lower is better)')
    ax.grid(axis='x', visible=False)
    h = [Patch(color=LAYOUT_COLOR[l], label=l) for l in lays] if len(lays) > 1 or lays[0] not in ('NC',) else []
    if flags['nf']:
        h.append(Patch(facecolor=MUTED, edgecolor=SURF, hatch='////', label='fastest run is a numerical FAIL'))
    if flags['bp']:
        h.append(Line2D([], [], color=INK, marker='_', ms=10, mew=2, ls='', label='fastest PASS'))
    if flags['to']:
        h.append(Line2D([], [], color=CRITICAL, marker='x', ms=6, mew=1.6, ls='', label='TIMEOUT only (no time)'))
    if h:
        ax.legend(handles=h, loc='upper left', bbox_to_anchor=(1.0, 1.0))
    n, nto = len(rs), sum(r['status'] == 'TIMEOUT' for r in rs)
    header(fig, f'{LAYER_LABEL.get(layer, layer)} {OP_LABEL[op]}: fastest run per architecture and layout',
           f'{batch_note(rs)} · {n} board runs, {nto} TIMEOUT · x axis: lanes · VLEN · label = fastest of the group')
    fig.subplots_adjust(left=0.075)
    return save(fig, f'{layer}/{layer}_{op}_1_arch_layout.png')


# --------------------------------------------------------------------------------------------- fig 2
def fig_unrolls(layer, op, rs):
    lays = [l for l in LAYOUTS if any(len([r for r in rs if r['layout'] == l and r['arch'] == a]) > 1
                                      for a in ARCHS)]
    if not lays:
        return None
    archs = [a for a in ARCHS if any(r['arch'] == a for r in rs)]
    fig, axs = plt.subplots(1, len(lays), figsize=(0.62 * len(archs) * len(lays) + 1.6, 3.5), sharey=True,
                            squeeze=False)
    ytop = 1.05
    lm_seen, nf_seen, to_seen, cap_seen = set(), False, False, False
    for ax, l in zip(axs[0], lays):
        for i, a in enumerate(archs):
            g = [r for r in rs if r['arch'] == a and r['layout'] == l]
            b = best(g)
            if b is None:
                continue
            c = sorted([r for r in g if done(r)], key=lambda r: r['cycles'])
            for k, r in enumerate(c):
                y = r['cycles'] / b['cycles']
                ytop = max(ytop, min(y, 16))
                capped = y > 16
                cap_seen |= capped
                y = min(y, 16)
                x = i + ((k * 0.618) % 1 - 0.5) * 0.6
                col = LMUL_COLOR.get(r['lmul'], MUTED)
                lm_seen.add(r['lmul'])
                nf = r['status'] == 'NUMERICAL_FAIL'
                nf_seen |= nf
                ax.scatter(x, y, s=14 if capped else 12, marker='^' if capped else 'o',
                           facecolor='none' if nf else col, edgecolor=col if nf else SURF,
                           linewidth=0.9 if nf else 0.4, zorder=3)
        ncomp = [sum(done(r) for r in rs if r['arch'] == a and r['layout'] == l) for a in archs]
        ax.set_title(l, color=LAYOUT_COLOR[l] if l in LAYOUT_COLOR else INK, loc='left', pad=14)
        ax.set_xticks(range(len(archs)), [f'{arch_label(a)}  ({n})' for a, n in zip(archs, ncomp)], rotation=90)
        ax.set_xlim(-0.6, len(archs) - 0.4)
        ax.grid(axis='x', visible=False)
    yto = 1.03
    for ax, l in zip(axs[0], lays):
        for i, a in enumerate(archs):
            nto = sum(r['status'] == 'TIMEOUT' for r in rs if r['arch'] == a and r['layout'] == l)
            if nto:
                to_seen = True
                ax.plot(i - 0.12, yto, marker='x', ms=4.5, mew=1.3, color=CRITICAL, zorder=4, clip_on=False,
                        transform=ax.get_xaxis_transform())
                ax.text(i + 0.02, yto, str(nto), va='center', ha='left', fontsize=6.3, color=INK2,
                        transform=ax.get_xaxis_transform())
        ax.set_yscale('log')
        ax.set_ylim(0.97, ytop * 1.08)
    ticks = [t for t in (1, 1.1, 1.25, 1.5, 2, 3, 4, 6, 10, 16) if t <= ytop * 1.05]
    axs[0][0].set_yticks(ticks, [f'{t:g}×' for t in ticks])
    axs[0][0].yaxis.set_minor_locator(matplotlib.ticker.NullLocator())
    axs[0][0].set_ylabel('time ÷ fastest variant of the same arch + layout')
    h = [Line2D([], [], marker='o', ls='', color=LMUL_COLOR[m], ms=5, label=f'LMUL m{m}') for m in (1, 2, 4, 8)
         if m in lm_seen]
    if nf_seen:
        h.append(Line2D([], [], marker='o', ls='', mfc='none', mec=MUTED, ms=5, label='numerical FAIL (hollow)'))
    if to_seen:
        h.append(Line2D([], [], marker='x', ls='', color=CRITICAL, ms=5, mew=1.4, label='TIMEOUT (count, above)'))
    if cap_seen:
        h.append(Line2D([], [], marker='^', ls='', color=MUTED, ms=5, label='> 16× (clipped)'))
    axs[0][-1].legend(handles=h, loc='upper left', bbox_to_anchor=(1.0, 1.0))
    header(fig, f'{LAYER_LABEL.get(layer, layer)} {OP_LABEL[op]}: how much the unroll choice matters',
           f'{batch_note(rs)} · one dot per unroll/tile variant that completed · (n) = completed variants',
           top_in=0.85)
    fig.subplots_adjust(wspace=0.08)
    return save(fig, f'{layer}/{layer}_{op}_2_unrolls.png')


# --------------------------------------------------------------------------------------------- fig 3
def fig_methods(layer, op, rs):
    cats = sorted({(r['layout'], r['method']) for r in rs}, key=lambda c: (LAYOUTS.index(c[0]), c[1]))
    if len({m for _, m in cats}) < 2:
        return None
    archs = [a for a in ARCHS if any(r['arch'] == a for r in rs)]
    nc = min(4, len(archs))
    nr = math.ceil(len(archs) / nc)
    fig, axs = plt.subplots(nr, nc, figsize=(2.35 * nc + 2.4, 0.26 * len(cats) * nr + 1.5 * nr), sharey=True,
                            squeeze=False)
    for ax in axs.flat[len(archs):]:
        ax.set_visible(False)
    nf_seen = to_seen = False
    for ax, a in zip(axs.flat, archs):
        vals = []
        for y, (l, m) in enumerate(cats):
            g = [r for r in rs if r['arch'] == a and r['layout'] == l and r['method'] == m]
            if not g:
                continue
            b = best(g)
            if b is None:
                to_seen = True
                ax.plot(0, y, marker='x', ms=5, mew=1.4, color=CRITICAL, clip_on=False, zorder=4)
                continue
            nf = b['status'] == 'NUMERICAL_FAIL'
            nf_seen |= nf
            ax.barh(y, b['cycles'] / 1e6, 0.72, color=LAYOUT_COLOR[l], hatch='////' if nf else None,
                    edgecolor=SURF if nf else 'none', linewidth=0, zorder=3)
            vals.append((b['cycles'], y))
        if vals:
            v, y = min(vals)
            ax.annotate(fmt_m(v) + ' ◀', (v / 1e6, y), xytext=(3, 0), textcoords='offset points', va='center',
                        fontsize=6.5, color=INK)
            ax.set_xlim(0, max(v for v, _ in vals) / 1e6 * 1.22)
        ax.set_title(arch_label(a), loc='left')
        ax.grid(axis='y', visible=False)
        ax.set_xlabel('Mcycles', fontsize=7)
        ax.invert_yaxis() if ax is axs.flat[0] else None
    axs[0][0].set_yticks(range(len(cats)), [f'{l} · {m}' for l, m in cats])
    h = [Patch(color=LAYOUT_COLOR[l], label=l) for l in LAYOUTS if any(c[0] == l for c in cats)]
    if nf_seen:
        h.append(Patch(facecolor=MUTED, edgecolor=SURF, hatch='////', label='numerical FAIL'))
    if to_seen:
        h.append(Line2D([], [], marker='x', ls='', color=CRITICAL, ms=5, mew=1.4, label='TIMEOUT only'))
    axs[0][-1].legend(handles=h, loc='upper left', bbox_to_anchor=(1.0, 1.0))
    header(fig, f'{LAYER_LABEL.get(layer, layer)} {OP_LABEL[op]}: algorithm / schedule / layout, fastest per architecture',
           f'{batch_note(rs)} · ld = reload per tap, sl = vslide reuse, db = double-buffered, sl_pipe = pipelined slides,'
           f' sp = TileMind single-pass · ◀ = fastest')
    fig.subplots_adjust(hspace=0.45, wspace=0.06)
    return save(fig, f'{layer}/{layer}_{op}_3_methods.png')


# --------------------------------------------------------------------------------------------- fig 4
def pick_axes(g):
    keys = [k for k in {k for r in g for k in r['factors']} if all(k in r['factors'] for r in g)]
    keys = [k for k in keys if len({r['factors'][k] for r in g}) > 1]
    keys.sort(key=lambda k: (-len({r['factors'][k] for r in g}), k))
    return keys[:2] if len(keys) >= 2 else None


def fig_factors(layer, op, rs):
    panels = []
    for l in LAYOUTS:
        for a in E2E_ARCHS:
            g = [r for r in rs if r['arch'] == a and r['layout'] == l and r['factors']]
            ax2 = pick_axes(g) if len(g) >= 6 else None
            if ax2 and best(g):
                panels.append((l, a, g, ax2))
    if not panels:
        return None
    nc = 2
    nr = math.ceil(len(panels) / nc)
    fig, axs = plt.subplots(nr, nc, figsize=(9.2, 3.0 * nr + 0.6), squeeze=False)
    for ax in axs.flat[len(panels):]:
        ax.set_visible(False)
    cmap = LinearSegmentedColormap.from_list('slow', ['#0d366b', '#1c5cab', '#3987e5', '#86b6ef', '#cde2fb'])
    norm = Normalize(1, 2)
    for ax, (l, a, g, (kx, ky)) in zip(axs.flat, panels):
        b = best(g)['cycles']
        xs = sorted({r['factors'][kx] for r in g})
        ys = sorted({r['factors'][ky] for r in g})
        ax.grid(False)
        for i, yv in enumerate(ys):
            for j, xv in enumerate(xs):
                cell = [r for r in g if r['factors'][kx] == xv and r['factors'][ky] == yv]
                if not cell:
                    continue
                c = [r['cycles'] for r in cell if done(r)]
                if c:
                    v = min(c) / b
                    ax.add_patch(plt.Rectangle((j - 0.47, i - 0.47), 0.94, 0.94, color=cmap(norm(v)), lw=0))
                    if len(xs) <= 14:
                        ax.text(j, i, f'{v:.2f}', ha='center', va='center', fontsize=6,
                                color='#ffffff' if norm(v) < 0.55 else INK)
                else:
                    ax.add_patch(plt.Rectangle((j - 0.47, i - 0.47), 0.94, 0.94, facecolor=SURF, edgecolor=CRITICAL,
                                               lw=0.8))
                    ax.text(j, i, '×TO', ha='center', va='center', fontsize=5.8, color=CRITICAL)
        ax.set_xlim(-0.5, len(xs) - 0.5)
        ax.set_ylim(-0.5, len(ys) - 0.5)
        ax.set_xticks(range(len(xs)), xs)
        ax.set_yticks(range(len(ys)), ys)
        ax.set_xlabel(f'unroll factor {kx}')
        ax.set_ylabel(f'unroll factor {ky}')
        ax.set_title(f'{l} · {arch_label(a)}  (best {fmt_m(b)} M)', loc='left',
                     color=INK)
        for s in ax.spines.values():
            s.set_visible(False)
    sm = plt.cm.ScalarMappable(norm=norm, cmap=cmap)
    cb = fig.colorbar(sm, ax=axs.ravel().tolist(), fraction=0.025, pad=0.02)
    cb.set_label('time ÷ best of panel (darker = faster, ≥ 2 clipped)', color=INK2)
    cb.outline.set_visible(False)
    cb.ax.yaxis.set_minor_formatter(matplotlib.ticker.NullFormatter())
    header(fig, f'{LAYER_LABEL.get(layer, layer)} {OP_LABEL[op]}: unroll factors on L2 · 1024 and L4 · 2048',
           'each cell = fastest variant with these two factors (other factors and LMUL free) · ×TO = only timeouts')
    fig.subplots_adjust(hspace=0.55, wspace=0.3, right=0.86)
    return save(fig, f'{layer}/{layer}_{op}_4_factors.png')


# --------------------------------------------------------------------------------------------- memory
def mem_rows(layer):
    out = []
    for op in OPS:
        rs = by_lo.get((layer, op))
        if not rs:
            continue
        seen = {}
        for r in rs:
            k = (r['layout'], mem_alg(r))
            if k not in seen:
                lay = 'NCHW' if r['layout'] in ('NCHWc', 'NC', 'NCHW→NHWC', 'NHWC→NCHW', 'W non-transposed',
                                                'W transposed') else r['layout']
                seen[k] = MM.buffers(layer, op, lay, k[1])
        for (l, alg), bufs in sorted(seen.items(), key=lambda kv: (LAYOUTS.index(kv[0][0]), kv[0][1])):
            if bufs:
                per_call = MM.total(layer, op, 'NCHW' if l not in ('FLAT', 'NHWC') else l, alg, batch=1) \
                    if any(r['batch'] == '1' for r in rs) else None
                out.append((op, l, alg, bufs, per_call))
    # collapse layouts with identical buffers inside one op (e.g. NCHW / NHWC / NCHWc forward)
    merged = []
    for op, l, alg, bufs, pc in out:
        key = (op, alg, tuple(b for *_, b in bufs))
        for m in merged:
            if m[0] == key:
                m[1].append(l)
                break
        else:
            merged.append([key, [l], op, alg, bufs, pc])
    return [(op, ' / '.join(ls), alg, bufs, pc) for _, ls, op, alg, bufs, pc in merged]


ALG_LABEL = {'direct': '', 'direct_gather': ' · gather', 'packed_tiled': ' · packed tiled',
             'packed_full_batch': ' · packed full batch', 'im2col_gemm': ' · im2col + GEMM'}


def fig_memory(layer):
    mr = mem_rows(layer)
    if not mr:
        return None, []
    fig, ax = plt.subplots(figsize=(8.6, 0.32 * len(mr) + 1.5))
    roles_seen = []
    xmax = 0
    for y, (op, lays, alg, bufs, pc) in enumerate(mr):
        left = 0
        for role in MM.ROLES:
            v = sum(b for rr, _, b in bufs if rr == role) / 2**20
            if v:
                ax.barh(y, v, 0.66, left=left, color=ROLE_COLOR[role], edgecolor=SURF, linewidth=1.2, zorder=3)
                left += v
                if role not in roles_seen:
                    roles_seen.append(role)
        xmax = max(xmax, left)
        lab = f'{left:.2f} MiB' + (f'  ({pc / 2**20:.2f} MiB per image call)' if pc else '')
        ax.annotate(lab, (left, y), xytext=(3, 0), textcoords='offset points', va='center', fontsize=7, color=INK)
    ax.axvline(LLC / 2**20, color=INK2, lw=1, zorder=4)
    ax.annotate('LLC 2 MiB', (LLC / 2**20, -0.6), xytext=(3, 0), textcoords='offset points', fontsize=7,
                color=INK2, va='bottom')
    ax.set_yticks(range(len(mr)), [f'{OP_LABEL[op]} · {lays}{ALG_LABEL.get(alg, "")}' for op, lays, alg, *_ in mr])
    ax.invert_yaxis()
    ax.set_xlim(0, xmax * 1.32)
    ax.set_xlabel('MiB (FP32, batch 32)')
    ax.grid(axis='y', visible=False)
    ax.legend(handles=[Patch(color=ROLE_COLOR[r], label=r) for r in MM.ROLES if r in roles_seen],
              loc='upper left', bbox_to_anchor=(1.0, 1.0))
    header(fig, f'{LAYER_LABEL.get(layer, layer)}: memory each kernel touches, by buffer',
           'pad source, padded copy, FLAT stream + compaction and algorithm scratch counted separately · '
           'unroll and tile sizes do not change the buffers')
    return save(fig, f'{layer}/{layer}_0_memory.png'), mr


# --------------------------------------------------------------------------------------------- fwd + dIn + dW
OP_COLOR = {'fwd': '#6250d6', 'dIn': '#eda100', 'dW': '#008300'}          # validated categorical, not layout hues
LAYER_RAMP = {'conv1_1': '#a79ef0', 'conv1_2': '#7d70e2', 'conv2_1': '#5543c4', 'conv2_2': '#33248a'}  # ordinal
GROUPS = [('NCHW / FLAT', ('NCHW', 'FLAT')), ('NHWC', ('NHWC',))]
CONVS = ['conv1_1', 'conv1_2', 'conv2_1', 'conv2_2']
OPS3 = ['fwd', 'dIn', 'dW']
SKIPPED = {('conv1_1', 'dIn')}  # e2e plan A1: the image gradient is never used, so the network does not compute it


def ops3(layer):
    return [o for o in OPS3 if (layer, o) not in SKIPPED]


def pick_ops(layer, arch, lays):
    """Fastest completed run per op among the given layouts; forward measured per image is scaled x32."""
    out = {}
    for op in ops3(layer):
        g = [r for r in by_lo.get((layer, op), []) if r['arch'] == arch and r['layout'] in lays]
        b = best(g)
        out[op] = dict(row=b, cycles=b['cycles'] * (32 if b['batch'] == '1' else 1) if b else None,
                       why='' if b else ('TIMEOUT' if g else 'n/a'))
    return out


def stacked_pair(ax, i, segs_by_group, color_of, hatch_of):
    """Two stacked bars at arch position i; returns totals (None when a segment is missing)."""
    totals = []
    for j, (gname, segs) in enumerate(segs_by_group):
        x = i + (j - 0.5) * 0.4
        bottom, missing, nf = 0, [], False
        for key, c, row, why in segs:
            if c is None:
                missing.append(f'{key} {why}')
                continue
            ax.bar(x, c / 1e6, 0.36, bottom=bottom, color=color_of(key), hatch=hatch_of(row),
                   edgecolor=SURF, linewidth=1.0, zorder=3)
            bottom += c / 1e6
            nf |= bool(row and row['status'] == 'NUMERICAL_FAIL')
        lab = ('≥ ' if missing else '') + fmt_m(bottom * 1e6) + ('*' if nf else '')
        ax.annotate(lab, (x, bottom), xytext=(0, 2), textcoords='offset points', ha='center', va='bottom',
                    fontsize=6.8, color=INK)
        if missing:
            ax.annotate('\n'.join('× ' + m for m in missing), (x, bottom), xytext=(0, 11), textcoords='offset points',
                        ha='center', va='bottom', fontsize=6, color=CRITICAL)
        ax.annotate('NCHW\n+FLAT' if j == 0 else 'NHWC', (x, 0), xytext=(0, -3), textcoords='offset points',
                    ha='center', va='top', fontsize=6.5, color=INK2, annotation_clip=False)
        totals.append(None if missing else bottom)
    return totals


def ratio_note(ax, i, totals, top):
    a, b = totals
    if a and b:
        win, r = ('NHWC', a / b) if b < a else ('NCHW+FLAT', b / a)
        ax.annotate(f'{win} {r:.2f}× faster', (i, top), xytext=(0, 15), textcoords='offset points', ha='center',
                    va='bottom', fontsize=6.6, color=INK, fontweight='bold')


def fig_total(layer):
    if layer not in CONVS:
        return None, []
    archs = [a for a in ARCHS if a in LAYER_ARCHS[layer]]
    fig, ax = plt.subplots(figsize=(1.35 * len(archs) + 2.6, 4.2))
    table, ymax, flat_seen, nf_seen = [], 0, False, False
    for i, a in enumerate(archs):
        segs_by_group = []
        for gname, lays in GROUPS:
            pk = pick_ops(layer, a, lays)
            segs_by_group.append((gname, [(op, pk[op]['cycles'], pk[op]['row'], pk[op]['why']) for op in ops3(layer)]))
            flat_seen |= any(v['row'] and v['row']['layout'] == 'FLAT' for v in pk.values())
            nf_seen |= any(v['row'] and v['row']['status'] == 'NUMERICAL_FAIL' for v in pk.values())
            tot = sum(v['cycles'] for v in pk.values() if v['cycles'])
            table.append(dict(arch=a, group=gname, total=tot, complete=all(v['cycles'] for v in pk.values()),
                              ops={op: pk[op] for op in ops3(layer)}))
        totals = stacked_pair(ax, i, segs_by_group, lambda k: OP_COLOR[k],
                              lambda row: '////' if row and row['layout'] == 'FLAT' else None)
        top = max(sum(c for _, c, *_ in segs if c) for _, segs in segs_by_group) / 1e6
        ymax = max(ymax, top)
        ratio_note(ax, i, totals, top * 1.0 + ymax * 0.0)
    for i, a in enumerate(archs):
        ax.annotate(arch_label(a), (i, 0), xytext=(0, -24), textcoords='offset points', ha='center', va='top',
                    fontsize=8, color=INK, fontweight='bold', annotation_clip=False)
    ax.set_xticks([])
    ax.set_xlim(-0.6, len(archs) - 0.4)
    ax.set_ylim(0, ymax * 1.32)
    ax.set_ylabel('Mcycles, batch 32 (lower is better)')
    ax.grid(axis='x', visible=False)
    h = [Patch(color=OP_COLOR[o], label=OP_LABEL[o]) for o in ops3(layer)]
    if flat_seen:
        h.append(Patch(facecolor=MUTED, edgecolor=SURF, hatch='////', label='FLAT picked for this op'))
    if nf_seen:
        h.append(Line2D([], [], ls='', marker='$*$', color=INK, ms=6, label='* includes a numerical FAIL'))
    ax.legend(handles=h, loc='upper left', bbox_to_anchor=(1.0, 1.0))
    fwd_note = ' · forward = per-image run × 32' if any(r['batch'] == '1' for r in by_lo.get((layer, 'fwd'), [])) else ''
    if (layer, 'dIn') in SKIPPED:
        fwd_note += ' · dInput left out: the network never uses the image gradient'
    header(fig, f'{LAYER_LABEL.get(layer, layer)}: ' + ' + '.join(OP_LABEL[o] for o in ops3(layer)) + ', NCHW vs NHWC',
           'fastest completed run per op · the NCHW bar takes, per op, the faster of classic NCHW and FLAT' + fwd_note,
           top_in=0.8)
    fig.subplots_adjust(bottom=0.17)
    return save(fig, f'{layer}/{layer}_0_total.png'), table


def fig_conv_total(layers=CONVS, title='All convolutions', filename='00_conv_total',
                   note='conv1_2 / conv2_2 forward = per image × 32 · conv1_1 dInput left out (image gradient unused)'):
    archs = [a for a in E2E_ARCHS if all(a in LAYER_ARCHS.get(l, ()) for l in layers)]
    fig, ax = plt.subplots(figsize=(1.35 * len(archs) + 2.8, 4.4))
    ymax = 0
    scaled_forward = set()
    for i, a in enumerate(archs):
        segs_by_group = []
        for gname, lays in GROUPS:
            segs = []
            for l in layers:
                pk = pick_ops(l, a, lays)
                forward = pk['fwd']['row']
                if forward and forward['batch'] == '1':
                    scaled_forward.add(l)
                missing = [op for op in ops3(l) if pk[op]['cycles'] is None]
                c = sum(v['cycles'] for v in pk.values() if v['cycles'])
                segs.append((l, None if missing else c, None, ('/'.join(missing) + ' TIMEOUT') if missing else ''))
            segs_by_group.append((gname, segs))
        totals = stacked_pair(ax, i, segs_by_group, lambda k: LAYER_RAMP[k], lambda row: None)
        top = max(sum(c for _, c, *_ in segs if c) for _, segs in segs_by_group) / 1e6
        ymax = max(ymax, top)
        ratio_note(ax, i, totals, top)
    for i, a in enumerate(archs):
        ax.annotate(arch_label(a), (i, 0), xytext=(0, -24), textcoords='offset points', ha='center', va='top',
                    fontsize=8, color=INK, fontweight='bold', annotation_clip=False)
    ax.set_xticks([])
    ax.set_xlim(-0.6, len(archs) - 0.4)
    ax.set_ylim(0, ymax * 1.32)
    ax.set_ylabel('Mcycles, batch 32 (lower is better)')
    ax.grid(axis='x', visible=False)
    legend = []
    for layer in layers:
        ops = ['fwd × 32' if op == 'fwd' and layer in scaled_forward else op for op in ops3(layer)]
        legend.append(Patch(color=LAYER_RAMP[layer], label=f'{layer} ({" + ".join(ops)})'))
    ax.legend(handles=legend, loc='upper left', bbox_to_anchor=(1.0, 1.0))
    header(fig, f'{title}: forward + dInput + dWeights, NCHW vs NHWC',
           'per op the fastest completed run; NCHW = faster of classic NCHW and FLAT per op\n' + note,
           top_in=0.95)
    fig.subplots_adjust(bottom=0.17)
    return save(fig, f'summary/{filename}.png')


def fig_conv_kernels():
    slots = [(layer, op) for layer in CONVS for op in ops3(layer)]
    separators = [i - 0.5 for i in range(1, len(slots)) if slots[i - 1][0] != slots[i][0]]
    fig, axes = plt.subplots(1, len(E2E_ARCHS), figsize=(9.4, 5.5), sharex=True, sharey=True)
    colors = [LAYOUT_COLOR[layouts[0]] for _, layouts in GROUPS]
    xmax = 0
    for ax, arch in zip(axes, E2E_ARCHS):
        for group, (_, layouts) in enumerate(GROUPS):
            picks = {layer: pick_ops(layer, arch, layouts) for layer in CONVS}
            for i, (layer, op) in enumerate(slots):
                result = picks[layer][op]
                y = i + (group - 0.5) * 0.34
                if result['cycles'] is None:
                    ax.annotate(result['why'], (0, y), xytext=(3, 0), textcoords='offset points',
                                va='center', fontsize=6.8, color=CRITICAL)
                    continue
                mcycles = result['cycles'] / 1e6
                ax.barh(y, mcycles, height=0.29, color=colors[group], zorder=3)
                ax.annotate(fmt_m(result['cycles']), (mcycles, y), xytext=(3, 0), textcoords='offset points',
                            va='center', fontsize=6.8)
                xmax = max(xmax, mcycles)
        for y in separators:
            ax.axhline(y, color=GRID, linewidth=0.8)
        ax.set_title(arch_label(arch), loc='left')
        ax.grid(axis='y', visible=False)
        ax.tick_params(axis='y', length=0)
    axes[0].set_yticks(range(len(slots)), [f'{layer} · {OP_LABEL[op]}' for layer, op in slots])
    axes[0].set_ylim(len(slots) - 0.5, -0.5)
    axes[0].set_xlim(0, xmax * 1.18 or 1)
    fig.supxlabel('Mcycles, batch 32 (lower is better)', y=0.035, fontsize=8.5, color=INK2)
    fig.legend(handles=[Patch(color=color, label=label) for color, (label, _) in zip(colors, GROUPS)],
               loc='upper right', bbox_to_anchor=(0.98, 0.98), ncol=2)
    header(fig, 'Block 1 and Block 2 convolution kernels',
           'Fastest completed run per operation and layout group. NCHW / FLAT uses the faster layout.\n'
           'conv1_2 / conv2_2 forward = per image × 32 · conv1_1 dInput omitted (image gradient unused)',
           top_in=0.95)
    fig.subplots_adjust(left=0.17, right=0.98, bottom=0.11, wspace=0.14)
    return save(fig, 'summary/00_conv_kernels.png')


# --------------------------------------------------------------------------------------------- tiled vs untiled
HELPS, HURTS, NEUTRAL = '#1c5cab', '#e34948', '#c3c2b7'


def pair_speedup(p):
    if p['already_untiled'] == 'True':
        return 'untiled'
    if p['tiled_cycles'] and p['untiled_cycles']:
        return float(p['untiled_cycles']) / float(p['tiled_cycles'])
    return 'TO'


def pair_key(p):
    return (OPS.index(p['op']), LAYOUTS.index(p['layout']), p['algorithm'])


def fig_tiling(layer):
    ps = [p for p in pairs if p['layer'] == layer]
    if not ps:
        return None, []
    archs = [a for a in ARCHS if any(p['arch'] == a for p in ps)]
    cats = sorted({(p['op'], p['layout'], p['algorithm']) for p in ps},
                  key=lambda c: (OPS.index(c[0]), LAYOUTS.index(c[1]), c[2]))
    fig, axs = plt.subplots(1, len(archs), figsize=(2.3 * len(archs) + 2.4, 0.34 * len(cats) + 1.7), sharey=True,
                            squeeze=False)
    vals = [pair_speedup(p) for p in ps if isinstance(pair_speedup(p), float)]
    lo, hi = min(vals + [0.95]), max(vals + [1.05])
    span = max(1 / lo, hi) * 1.15
    nf_seen = False
    for ax, a in zip(axs[0], archs):
        for y, c in enumerate(cats):
            q = [p for p in ps if (p['op'], p['layout'], p['algorithm']) == c and p['arch'] == a]
            if not q:
                continue
            p = q[0]
            v = pair_speedup(p)
            if v == 'untiled':
                ax.text(1, y, 'already untiled', ha='center', va='center', fontsize=6.3, color=MUTED)
                continue
            if v == 'TO':
                ax.text(1, y, '× TIMEOUT', ha='center', va='center', fontsize=6.3, color=CRITICAL)
                continue
            nf = not NF_AS_PASS and 'NUMERICAL_FAIL' in (p['tiled_status'], p['untiled_status'])
            nf_seen |= nf
            col = NEUTRAL if abs(v - 1) < 0.01 else HELPS if v > 1 else HURTS
            ax.barh(y, v - 1, 0.62, left=1, color=col, hatch='////' if nf else None, edgecolor=SURF if nf else 'none',
                    linewidth=0, zorder=3)
            ax.annotate(f'{v:.2f}×', (v, y), xytext=(3 if v >= 1 else -3, 0), textcoords='offset points',
                        ha='left' if v >= 1 else 'right', va='center', fontsize=6.5, color=INK)
        ax.axvline(1, color=INK2, lw=0.9, zorder=4)
        ax.set_xscale('log')
        ax.set_xlim(1 / span, span)
        ticks = [t for t in (0.5, 0.67, 0.8, 0.9, 1, 1.1, 1.25, 1.5, 2) if 1 / span <= t <= span]
        ax.set_xticks(ticks, [f'{t:g}×' for t in ticks])
        ax.xaxis.set_minor_locator(matplotlib.ticker.NullLocator())
        ax.set_title(arch_label(a), loc='left')
        ax.grid(axis='y', visible=False)
    axs[0][0].set_yticks(range(len(cats)), [f'{OP_LABEL[o]} · {l}' + (' · gather' if g == 'gather' else '')
                                             for o, l, g in cats])
    axs[0][0].set_ylim(len(cats) - 0.5, -0.8)
    h = [Patch(color=HELPS, label='tiling faster (> 1.01×)'), Patch(color=NEUTRAL, label='within ±1 %'),
         Patch(color=HURTS, label='untiled faster (< 0.99×)')]
    if nf_seen:
        h.append(Patch(facecolor=MUTED, edgecolor=SURF, hatch='////', label='numerical FAIL'))
    axs[0][-1].legend(handles=h, loc='upper left', bbox_to_anchor=(1.0, 1.0))
    header(fig, f'{LAYER_LABEL.get(layer, layer)}: cache tiling speed-up for the best unroll',
           'untiled ÷ tiled time of the fastest tiled kernel of each op / layout, with its cache-tile loops removed '
           '(same unroll, same harness)')
    fig.subplots_adjust(wspace=0.08)
    table = sorted(ps, key=lambda p: (pair_key(p), ARCHS.index(p['arch'])))
    return save(fig, f'{layer}/{layer}_0_tiling.png'), table


# --------------------------------------------------------------------------------------------- 2x lanes + 2x VLEN
SCALE_PAIRS = [('L2_V256', 'L4_V512'), ('L2_V1024', 'L4_V2048'), ('L2_V4096', 'L4_V8192')]
PAIR_COLOR = ['#86b6ef', '#3987e5', '#0d366b']   # ordinal (VLEN level), validated --ordinal
PAIR_MARK = ['o', 's', 'D']


def pair_label(pr):
    return f'{arch_label(pr[0])} → {arch_label(pr[1])}'


def scale_of(rs, pr, lays=None):
    g = [r for r in rs if lays is None or r['layout'] in lays]
    a = best([r for r in g if r['arch'] == pr[0]])
    b = best([r for r in g if r['arch'] == pr[1]])
    return a['cycles'] / b['cycles'] if a and b else None


def fig_scaling(layer):
    ops = [o for o in OPS if (layer, o) in by_lo and any(scale_of(by_lo[(layer, o)], pr) for pr in SCALE_PAIRS)]
    if not ops:
        return None
    prs = [pr for pr in SCALE_PAIRS if any(scale_of(by_lo[(layer, o)], pr) for o in ops)]
    lays = [l for l in LAYOUTS if any(r['layout'] == l for o in ops for r in by_lo[(layer, o)])]
    fig, axs = plt.subplots(len(ops), 1, figsize=(0.42 * len(prs) * len(lays) + 4.2, 2.3 * len(ops) + 1.0),
                            sharey=True, squeeze=False)
    axs = axs.T
    ymax = 2.3
    for ax, op in zip(axs[0], ops):
        rs = by_lo[(layer, op)]
        w = 0.8 / len(lays)
        for i, pr in enumerate(prs):
            for j, l in enumerate(lays):
                v = scale_of(rs, pr, (l,))
                if v is None:
                    continue
                ymax = max(ymax, v * 1.1)
                ax.bar(i - 0.4 + w * (j + 0.5), v, w * 0.92, color=LAYOUT_COLOR[l], zorder=3)
            v = scale_of(rs, pr)
            if v:
                ax.plot([i - 0.42, i + 0.42], [v, v], color=INK, lw=1.6, zorder=5)
                ax.annotate(f'{v:.2f}×', (i + 0.42, v), xytext=(2, 0), textcoords='offset points', va='center',
                            fontsize=6.8, color=INK, fontweight='bold')
        ax.axhline(2, color=INK2, lw=0.9, zorder=4)
        ax.axhline(1, color=MUTED, lw=0.8, zorder=4)
        ax.set_xticks(range(len(prs)), [pair_label(pr).replace(' → ', '\n→ ') for pr in prs], fontsize=7)
        ax.set_xlim(-0.6, len(prs) - 0.4 + 0.25)
        ax.set_title(OP_LABEL[op], loc='left')
        ax.grid(axis='x', visible=False)
    for ax in axs[0]:
        ax.set_ylim(0, ymax)
    for ax in axs[0]:
        ax.annotate('ideal 2×', (1, 2), xycoords=('axes fraction', 'data'), xytext=(3, 0),
                    textcoords='offset points', va='center', fontsize=7, color=INK2)
        ax.annotate('no gain', (1, 1), xycoords=('axes fraction', 'data'), xytext=(3, 0),
                    textcoords='offset points', va='center', fontsize=7, color=MUTED)
        ax.set_ylabel('speed-up')
    h = [Patch(color=LAYOUT_COLOR[l], label=f'{l} (best of the layout on each side)') for l in lays]
    h.append(Line2D([], [], color=INK, lw=1.6, label='best of any layout (re-tuned)'))
    axs[0][0].legend(handles=h, loc='upper left', bbox_to_anchor=(1.12, 1.0))
    header(fig, f'{LAYER_LABEL.get(layer, layer)}: doubling lanes and VLEN together',
           'fastest completed run on each architecture (unroll and tiles re-tuned per architecture) · '
           '2 → 4 lanes with VLEN ×2, so the elements per lane stay the same', top_in=0.85)
    fig.subplots_adjust(hspace=0.55, right=0.72)
    return save(fig, f'{layer}/{layer}_0_scaling.png')


def fig_scaling_summary():
    keys = [(l, o) for l in LAYERS for o in OPS if (l, o) in by_lo and
            any(scale_of(by_lo[(l, o)], pr) for pr in SCALE_PAIRS)]
    fig, ax = plt.subplots(figsize=(7.6, 0.27 * len(keys) + 1.6))
    seen = set()
    for y, k in enumerate(keys):
        vs = []
        for n, pr in enumerate(SCALE_PAIRS):
            v = scale_of(by_lo[k], pr)
            if v is None:
                continue
            vs.append(v)
            seen.add(n)
            ax.scatter(v, y, s=34, marker=PAIR_MARK[n], color=PAIR_COLOR[n], edgecolor=SURF, linewidth=1.2, zorder=4)
        if len(vs) > 1:
            ax.plot([min(vs), max(vs)], [y, y], color=GRID, lw=2, zorder=3)
    ax.axvline(2, color=INK2, lw=0.9)
    ax.axvline(1, color=MUTED, lw=0.8)
    ax.annotate('ideal 2×', (2, -0.9), xytext=(3, 0), textcoords='offset points', fontsize=7, color=INK2)
    ax.annotate('no gain', (1, -0.9), xytext=(3, 0), textcoords='offset points', fontsize=7, color=MUTED)
    ax.set_yticks(range(len(keys)), [f'{LAYER_LABEL.get(l, l)} {OP_LABEL[o]}' for l, o in keys])
    ax.set_ylim(len(keys) - 0.5, -1.2)
    ax.set_xlabel('speed-up when lanes and VLEN both double (fastest run on each side)')
    ax.grid(axis='y', visible=False)
    ax.legend(handles=[Line2D([], [], ls='', marker=PAIR_MARK[n], color=PAIR_COLOR[n], ms=6, label=pair_label(pr))
                       for n, pr in enumerate(SCALE_PAIRS) if n in seen], loc='upper left', bbox_to_anchor=(1.0, 1.0))
    header(fig, 'Scaling with 2× lanes and 2× VLEN',
           'each architecture uses its own fastest completed kernel (layout, algorithm, unroll and tiles re-tuned)')
    return save(fig, 'summary/00_scaling_2x.png')


# --------------------------------------------------------------------------------------------- summaries
def heat(ax, M, rlabels, clabels, cmap, norm, text):
    ax.grid(False)
    for i in range(len(rlabels)):
        for j in range(len(clabels)):
            v = M[i][j]
            if v is None:
                continue
            col = cmap(norm(v)) if not isinstance(v, tuple) else v[0]
            ax.add_patch(plt.Rectangle((j - 0.48, i - 0.48), 0.96, 0.96, color=col, lw=0))
            t, tc = text(v)
            ax.text(j, i, t, ha='center', va='center', fontsize=6.6, color=tc)
    ax.set_xlim(-0.5, len(clabels) - 0.5)
    ax.set_ylim(len(rlabels) - 0.5, -0.5)
    ax.set_xticks(range(len(clabels)), clabels)
    ax.set_yticks(range(len(rlabels)), rlabels)
    ax.xaxis.tick_top()
    for s in ax.spines.values():
        s.set_visible(False)


def tint(hexc, a=0.38):
    c = matplotlib.colors.to_rgb(hexc)
    s = matplotlib.colors.to_rgb(SURF)
    return tuple(s[i] + (c[i] - s[i]) * a for i in range(3))


DIV = LinearSegmentedColormap.from_list('div', ['#e34948', '#f3b3b0', '#f0efec', '#9ec5f4', '#1c5cab'])


# --------------------------------------------------------------------------------------------- share of a step
# Training step of the three e2e versions, rebuilt from the board measurements (same rules as the e2e selection):
# NCHW = NCHW or FLAT per conv op; MIX = block 1 NCHW / FLAT, MaxPool1 changes layout, rest NHWC; NHWC = all NHWC.
# BN1-BN4 count twice and use the NCHW BN everywhere (NHWC BN not tuned yet, G1); FC1 dInput = W non-transposed;
# conv1_1 dInput is not part of a step; fc2 dInput (no kernel yet) and the SGD update are not in the e2e step.
STEP_SLOTS = ([('conv1_1', 'fwd'), ('conv1_1', 'dW'), ('bn1_bn2', 'fwd'), ('bn1_bn2', 'bwd')]
              + [('conv1_2', o) for o in OPS3] + [('pool1', 'fwd'), ('pool1', 'bwd')]
              + [('conv2_1', o) for o in OPS3] + [('bn3_bn4', 'fwd'), ('bn3_bn4', 'bwd')]
              + [('conv2_2', o) for o in OPS3] + [('pool2', 'fwd'), ('pool2', 'bwd')]
              + [('fc1', 'fwd'), ('fc1', 'dIn'), ('fc1', 'dW'), ('bn5', 'fwd'), ('bn5', 'bwd'), ('fc2', 'fwd'),
                 ('fc2', 'dW'), ('softmax', 'fwd')])
NETS = ('NCHW', 'MIX', 'NHWC')


def step_layouts(net, layer, op):
    if layer.startswith('conv'):
        nchw = net == 'NCHW' or (net == 'MIX' and layer in ('conv1_1', 'conv1_2'))
        return ('NCHW', 'FLAT') if nchw else ('NHWC',)
    if layer in ('bn1_bn2', 'bn3_bn4'):
        return ('NCHW',)
    if layer == 'pool1':
        return {'NCHW': ('NCHW',), 'NHWC': ('NHWC',), 'MIX': ('NCHW→NHWC',) if op == 'fwd' else ('NHWC→NCHW',)}[net]
    if layer == 'pool2':
        return ('NCHW',) if net == 'NCHW' else ('NHWC',)
    if (layer, op) == ('fc1', 'dIn'):
        return ('W non-transposed',)
    return ('NC',)


def slot_cycles(arch, net, layer, op):
    b = best([r for r in by_lo.get((layer, op), []) if r['arch'] == arch and r['layout'] in step_layouts(net, layer, op)])
    if not b:
        return None
    return b['cycles'] * (32 if b['batch'] == '1' else 1) * (2 if layer in ('bn1_bn2', 'bn3_bn4') else 1)


def step_share(arch, layer, op):
    """Share of (layer, op) in the step time of the three versions together; None if the step is incomplete."""
    if (layer, op) not in STEP_SLOTS:
        return None
    num = tot = 0
    for n in NETS:
        cs = [slot_cycles(arch, n, l, o) for l, o in STEP_SLOTS]
        if any(c is None for c in cs):
            return None
        tot += sum(cs)
        num += slot_cycles(arch, n, layer, op)
    return num / tot


def summaries():
    out = [
        fig_conv_total(),
        fig_conv_total(('conv1_1', 'conv1_2'), 'Block 1 convolutions', '00_conv_block1_total',
                       'conv1_2 forward = per image × 32 · conv1_1 dInput left out (image gradient unused)'),
        fig_conv_total(('conv2_1', 'conv2_2'), 'Block 2 convolutions', '00_conv_block2_total',
                       'conv2_2 forward = per image × 32'),
        fig_conv_kernels(),
        fig_scaling_summary(),
    ]
    keys = [(l, o) for l in LAYERS for o in OPS if (l, o) in by_lo]
    lab = lambda k: f'{LAYER_LABEL.get(k[0], k[0])} {OP_LABEL[k[1]]}'
    # S1 best layout: the winner against its competitor (NHWC vs the NCHW side = NCHW / FLAT / NCHWc;
    # FC1 dInput W vs Wᵀ). Pool layout conversions are MIX-only variants with a different output, not competitors.
    CONV_L = ('NCHW→NHWC', 'NHWC→NCHW')
    NCHW_SIDE = ('NCHW', 'FLAT', 'NCHWc')
    W_OTHER = {'W non-transposed': 'W transposed', 'W transposed': 'W non-transposed'}
    SHORT = {'W non-transposed': 'W', 'W transposed': 'Wᵀ'}
    kk = [k for k in keys if len({r['layout'] for r in by_lo[k]} - {'NC'} - set(CONV_L)) > 1]
    M = []
    for k in kk:
        row = []
        for a in ARCHS:
            g = [r for r in by_lo[k] if r['arch'] == a and r['layout'] not in CONV_L]
            b = best(g)
            if not b:
                row.append(None)
                continue
            lay = b['layout']
            comp = ([W_OTHER[lay]] if lay in W_OTHER else ['NHWC'] if lay in NCHW_SIDE else ['NCHW', 'FLAT'])
            crow = [r for r in g if r['layout'] in comp]
            c = best(crow)
            cname = SHORT.get(c['layout'], c['layout']) if c else ('NCHW' if lay == 'NHWC' else SHORT.get(comp[0], comp[0]))
            note = (f'{c["cycles"] / b["cycles"]:.2f}× vs {cname}' if c else
                    f'{cname} × TO' if crow else 'only')
            sh = step_share(a, *k)
            if sh is not None:
                note += f' / {100 * sh:.1f}%' if sh < 0.1 else f' / {100 * sh:.0f}%'
            row.append((tint(LAYOUT_COLOR[lay]), lay, note))
        M.append(row)
    fig, ax = plt.subplots(figsize=(10.4, 0.36 * len(kk) + 1.6))
    heat(ax, M, [lab(k) + (' (not in a step)' if k in SKIPPED else '') for k in kk], [arch_label(a) for a in ARCHS],
         None, None, lambda v: (f'{v[1]}\n{v[2]}' if v[2] else v[1], INK))
    ax.legend(handles=[Patch(color=tint(LAYOUT_COLOR[l]), label='NCHW (FC1: W non-transposed)' if l == 'NCHW' else l)
                       for l in LAYOUTS if l != 'W non-transposed' and any(c and c[1] == l for row in M for c in row)],
              loc='upper left', bbox_to_anchor=(1.0, 1.0))
    header(fig, 'Fastest layout per layer and architecture, against its competitor',
           'cell = layout of the fastest completed run · NHWC wins: speed-up over the faster of NCHW and FLAT · '
           'NCHW or FLAT wins: speed-up over the fastest NHWC run · FC1 dInput: W vs Wᵀ\n'
           '"× TO" = the competitor only timed out · "only" = no competitor measured · BN NHWC = only the untuned '
           'simple kernel (G1) · MaxPool layout conversions left out\n'
           '/ % = share of this layer·op in the step time of the NCHW, MIX and NHWC networks together (BN1–BN4 twice; '
           'only bitstreams with every layer measured)', top_in=1.4)
    out.append(save(fig, 'summary/00_best_layout.png'))
    # S2 architecture scaling, relative to L2_V1024
    M = []
    keys = [k for k in keys if best(by_lo[k])]
    for k in keys:
        ref = best([r for r in by_lo[k] if r['arch'] == 'L2_V1024'])
        row = []
        for a in ARCHS:
            b = best([r for r in by_lo[k] if r['arch'] == a])
            row.append(ref['cycles'] / b['cycles'] if b and ref else None)
        M.append(row)
    fig, ax = plt.subplots(figsize=(8.4, 0.3 * len(keys) + 1.6))
    norm = matplotlib.colors.LogNorm(0.25, 4)
    heat(ax, M, [lab(k) for k in keys], [arch_label(a) for a in ARCHS], DIV, norm,
         lambda v: (f'{v:.2f}×', '#ffffff' if abs(math.log(v)) > math.log(2.2) else INK))
    sm = plt.cm.ScalarMappable(norm=norm, cmap=DIV)
    cb = fig.colorbar(sm, ax=ax, fraction=0.03, pad=0.02, ticks=[0.25, 0.5, 1, 2, 4])
    cb.ax.set_yticklabels(['0.25×', '0.5×', '1×', '2×', '4×'])
    cb.set_label('speed-up over L2 · 1024 (blue = faster)', color=INK2)
    cb.outline.set_visible(False)
    cb.ax.yaxis.set_minor_formatter(matplotlib.ticker.NullFormatter())
    header(fig, 'Architecture scaling per layer',
           'fastest completed run of each architecture (any layout, algorithm, unroll) ÷ the same on L2 · 1024',
           top_in=1.05)
    out.append(save(fig, 'summary/00_arch_scaling.png'))
    # S3 tiling (cache tiles removed, same unroll)
    pk = sorted({(p['layer'], p['op'], p['layout'], p['algorithm']) for p in pairs},
                key=lambda k: (LAYERS.index(k[0]) if k[0] in LAYERS else 99, OPS.index(k[1]), LAYOUTS.index(k[2]), k[3]))
    pa = [a for a in ARCHS if any(p['arch'] == a for p in pairs)]
    M = []
    for k in pk:
        row = []
        for a in pa:
            ps = [p for p in pairs if (p['layer'], p['op'], p['layout'], p['algorithm']) == k and p['arch'] == a]
            if not ps:
                row.append(None)
                continue
            v = pair_speedup(ps[0])
            row.append(v if isinstance(v, float) else (v,))
        M.append(row)
    fig, ax = plt.subplots(figsize=(6.6, 0.28 * len(pk) + 1.6))
    norm = matplotlib.colors.LogNorm(0.5, 2)
    M2 = [[(v if not isinstance(v, tuple) else (matplotlib.colors.to_rgb(SURF), v[0])) for v in row] for row in M]
    heat(ax, M2, [f'{LAYER_LABEL.get(k[0], k[0])} {OP_LABEL[k[1]]} · {k[2]}' + (' · gather' if k[3] == 'gather' else '')
                  for k in pk], [arch_label(a) for a in pa],
         DIV, norm, lambda v: (('× TO', CRITICAL) if v[1] == 'TO' else ('untiled', MUTED)) if isinstance(v, tuple) else
         (f'{v:.2f}×', '#ffffff' if abs(math.log(v)) > math.log(1.6) else INK))
    sm = plt.cm.ScalarMappable(norm=norm, cmap=DIV)
    cb = fig.colorbar(sm, ax=ax, fraction=0.04, pad=0.02, ticks=[0.5, 0.75, 1, 1.5, 2])
    cb.ax.set_yticklabels(['0.5×', '0.75×', '1×', '1.5×', '2×'])
    cb.set_label('untiled ÷ tiled time (blue = tiling helps)', color=INK2)
    cb.outline.set_visible(False)
    cb.ax.yaxis.set_minor_formatter(matplotlib.ticker.NullFormatter())
    header(fig, 'Cache tiling: tiled vs untiled, same unroll',
           'pairs of experiments/untiled_comparison_20261118 · > 1 = the Pluto/TileMind tiles make it faster',
           top_in=1.05)
    out.append(save(fig, 'summary/00_tiling.png'))
    # S4 memory of the classic layout, every layer and op
    mk = []
    for k in keys:
        lay = 'NCHW'
        bufs = MM.buffers(k[0], k[1], lay)
        if bufs:
            mk.append((k, bufs))
    fig, ax = plt.subplots(figsize=(8.6, 0.3 * len(mk) + 1.5))
    for y, (k, bufs) in enumerate(mk):
        left = 0
        for role in MM.ROLES:
            v = sum(b for rr, _, b in bufs if rr == role) / 2**20
            if v:
                ax.barh(y, v, 0.66, left=left, color=ROLE_COLOR[role], edgecolor=SURF, linewidth=1.2, zorder=3)
                left += v
        ax.annotate(f'{left:.2f}', (left, y), xytext=(3, 0), textcoords='offset points', va='center', fontsize=7)
    ax.axvline(2, color=INK2, lw=1, zorder=4)
    ax.annotate('LLC 2 MiB', (2, -0.6), xytext=(3, 0), textcoords='offset points', fontsize=7, color=INK2,
                va='bottom')
    ax.set_yticks(range(len(mk)), [lab(k) for k, _ in mk])
    ax.invert_yaxis()
    ax.set_xlabel('MiB (FP32, batch 32)')
    ax.grid(axis='y', visible=False)
    ax.legend(handles=[Patch(color=ROLE_COLOR[r], label=r) for r in MM.ROLES], loc='upper left',
              bbox_to_anchor=(1.0, 1.0))
    header(fig, 'Memory per kernel, whole network (classic NCHW / NC, direct algorithm)',
           'per-layer figures show FLAT, NHWC and the dW algorithms (gather, packed, im2col)')
    out.append(save(fig, 'summary/00_memory.png'))
    return out


# --------------------------------------------------------------------------------------------- tables + html
def best_table(layer, op, rs):
    out = []
    for a in ARCHS:
        for l in LAYOUTS:
            g = [r for r in rs if r['arch'] == a and r['layout'] == l]
            if not g:
                continue
            b = best(g)
            nto = sum(r['status'] == 'TIMEOUT' for r in g)
            lay = l if l in ('FLAT', 'NHWC') else 'NCHW'
            mem = MM.total(layer, op, lay, mem_alg(b)) if b else MM.total(layer, op, lay)
            out.append(dict(arch=a, layout=l, kernel=b['variant'] if b else '—', method=b['method'] if b else '—',
                            cycles=fmt_m(b['cycles']) if b else '—', status=b['status_board'] if b else 'TIMEOUT only',
                            n=len(g), nto=nto, mem=f'{mem / 2**20:.2f}' if mem else ''))
    return out


def main():
    figs = {}
    tables = {}
    mems = {}
    totals = {}
    tilings = {}
    scalings = {}
    for layer in LAYERS:
        p, mr = fig_memory(layer)
        mems[layer] = (p, mr)
        totals[layer] = fig_total(layer)
        tilings[layer] = fig_tiling(layer)
        scalings[layer] = fig_scaling(layer)
        for op in OPS:
            rs = by_lo.get((layer, op))
            if not rs:
                continue
            f = [fig_arch_layout(layer, op, rs), fig_unrolls(layer, op, rs), fig_methods(layer, op, rs),
                 fig_factors(layer, op, rs)]
            figs[(layer, op)] = [x for x in f if x]
            tables[(layer, op)] = best_table(layer, op, rs)
            print(f'{layer:8s} {op:6s} {len(figs[(layer, op)])} figures')
    summ = summaries()
    write_html(summ, figs, tables, mems, totals, tilings, scalings)
    print('wrote', OUT / 'index.html')


CAPTION = {
    '1_arch_layout': 'Fastest completed run for every architecture and layout; numerical FAILs are plotted like PASS runs (the table keeps the board status). A red × means every variant of that group timed out.',
    '2_unrolls': 'Every unroll or tile variant that finished, divided by the fastest variant of the same architecture and layout. The darker the blue, the larger the LMUL. The red × above a column counts its timeouts.',
    '3_methods': 'Algorithm, schedule and layout combinations: the fastest run of each combination on each architecture.',
    '4_factors': 'Unroll factors on L2 · 1024 and L4 · 2048. Each cell holds the fastest variant with those two factors, divided by the best of the panel.',
}


def write_html(summ, figs, tables, mems, totals, tilings, scalings):
    E = html.escape
    nav = ''.join(f'<a href="#{l}">{E(LAYER_LABEL.get(l, l))}</a>' for l in LAYERS if l in mems and
                  (mems[l][0] or any((l, o) in figs for o in OPS)))
    parts = []
    for layer in LAYERS:
        ops = [o for o in OPS if (layer, o) in figs]
        if not ops:
            continue
        kept = ', '.join(arch_label(a) for a in ARCHS if a in LAYER_ARCHS[layer])
        drop = ', '.join(arch_label(a) for a in DROPPED[layer])
        sec = [f'<section id="{layer}"><h2>{E(LAYER_LABEL.get(layer, layer))}</h2>',
               f'<p class="archs">Architectures: <b>{E(kept)}</b>, the ones with a completed run in every '
               f'{E(" / ".join(OP_LABEL[o] for o in ops if any(done(r) for r in by_lo[(layer, o)])))} of this layer.'
               + (f' Left out: {E(drop)}.' if drop else '') + '</p>']
        tp, tt = totals.get(layer, (None, []))
        if tp:
            sec.append(f'<figure class="plate"><img src="{tp}" alt="{E(layer)} forward plus dInput plus dWeights" '
                       'loading="lazy"><figcaption>Sum of the fastest forward, dInput and dWeights runs. The NCHW bar '
                       'takes, for each op, the faster of classic NCHW and FLAT; hatched segments are FLAT. conv1_1 '
                       'dInput is left out: the network never uses the image gradient.</figcaption></figure>')
            cell = lambda v: (f'{E(v["row"]["layout"])} · <span class="k">{E(v["row"]["variant"])}</span> · '
                              f'{fmt_m(v["cycles"])}' if v['row'] else f'<span class="st st-timeout">{E(v["why"])}</span>')
            sec.append('<details><summary>Picked kernels per op (table)</summary><div class="tw"><table><thead><tr>'
                       '<th>arch</th><th>version</th><th>forward</th><th>dInput</th><th>dWeights</th>'
                       '<th class="n">total Mcycles</th></tr></thead><tbody>' + ''.join(
                f'<tr><td>{E(arch_label(r["arch"]))}</td><td>{E(r["group"])}</td>'
                + ''.join(f'<td>{cell(r["ops"][o])}</td>' if o in r['ops'] else '<td>not needed</td>' for o in OPS3)
                + f'<td class="n">{("" if r["complete"] else "≥ ") + fmt_m(r["total"])}</td></tr>' for r in tt)
                + '</tbody></table></div></details>')
        sp = scalings.get(layer)
        if sp:
            sec.append(f'<figure class="plate"><img src="{sp}" alt="{E(layer)} scaling with twice the lanes and VLEN" '
                       'loading="lazy"><figcaption>Speed-up when lanes and VLEN double together. Bars: the fastest run '
                       'of each layout on both sides; black line: the fastest of any layout. The 2× line is linear '
                       'scaling.</figcaption></figure>')
        gp, gt = tilings.get(layer, (None, []))
        if gp:
            sec.append(f'<figure class="plate"><img src="{gp}" alt="{E(layer)} tiled versus untiled" loading="lazy">'
                       '<figcaption>Tiled vs untiled for the fastest tiled kernel of each op and layout: the same unroll '
                       'with the cache-tile loops removed, measured in the same harness. Above 1× tiling helps.'
                       '</figcaption></figure>')
            def sp_cell(p):
                v = pair_speedup(p)
                return ('already untiled' if v == 'untiled' else '× TIMEOUT' if v == 'TO' else f'{v:.3f}×')
            sec.append('<details open><summary>Tiled vs untiled, best unroll (table)</summary><div class="tw"><table><thead><tr>'
                       '<th>op</th><th>layout</th><th>arch</th><th>best unroll</th><th class="n">tiled Mcycles</th>'
                       '<th class="n">untiled Mcycles</th><th class="n">speed-up</th><th>status tiled / untiled</th>'
                       '</tr></thead><tbody>' + ''.join(
                f'<tr><td>{E(OP_LABEL[p["op"]])}</td><td>{E(p["layout"])}{" · gather" if p["algorithm"] == "gather" else ""}</td>'
                f'<td>{E(arch_label(p["arch"]))}</td><td class="k">{E(p["unroll"])}</td>'
                f'<td class="n">{fmt_m(int(p["tiled_cycles"])) if p["tiled_cycles"] else "—"}</td>'
                f'<td class="n">{fmt_m(int(p["untiled_cycles"])) if p["untiled_cycles"] else "—"}</td>'
                f'<td class="n"><b>{sp_cell(p)}</b></td><td>{E(p["tiled_status"])} / {E(p["untiled_status"])}</td></tr>'
                for p in gt) + '</tbody></table></div></details>')
        mp, mr = mems[layer]
        if mp:
            sec.append(f'<figure class="plate"><img src="{mp}" alt="Memory per kernel of {E(layer)}" loading="lazy"></figure>')
            sec.append('<div class="tw"><table><thead><tr><th>op</th><th>layout</th><th>algorithm</th>'
                       '<th class="n">MiB</th><th>buffers</th></tr></thead><tbody>' + ''.join(
                f'<tr><td>{E(OP_LABEL[op])}</td><td>{E(l)}</td><td>{E(alg)}</td>'
                f'<td class="n">{sum(b for *_, b in bufs) / 2**20:.2f}</td><td class="bufs">'
                + ', '.join(f'{E(n)} {b / 2**20:.2f}' for _, n, b in bufs) + '</td></tr>'
                for op, l, alg, bufs, _ in mr) + '</tbody></table></div>')
        for op in ops:
            sec.append(f'<h3 id="{layer}-{op}">{E(OP_LABEL[op])}</h3>')
            for f in figs[(layer, op)]:
                kind = f.rsplit('_', 2)[-2] + '_' + f.rsplit('_', 1)[-1].replace('.png', '')
                kind = '_'.join(Path(f).stem.split('_')[-2:])
                sec.append(f'<figure class="plate"><img src="{f}" alt="{E(layer)} {E(op)} {E(kind)}" loading="lazy">'
                           f'<figcaption>{E(CAPTION.get(kind, ""))}</figcaption></figure>')
            t = tables[(layer, op)]
            sec.append('<details><summary>Fastest kernel per architecture and layout (table)</summary><div class="tw"><table>'
                       '<thead><tr><th>arch</th><th>layout</th><th>kernel</th><th>method</th><th class="n">Mcycles</th>'
                       '<th>status</th><th class="n">runs</th><th class="n">TIMEOUT</th><th class="n">MiB</th></tr></thead><tbody>'
                       + ''.join(f'<tr><td>{E(arch_label(r["arch"]))}</td><td>{E(r["layout"])}</td><td class="k">{E(r["kernel"])}</td>'
                                 f'<td>{E(r["method"])}</td><td class="n">{r["cycles"]}</td>'
                                 f'<td><span class="st st-{r["status"].split()[0].lower()}">{E(r["status"])}</span></td>'
                                 f'<td class="n">{r["n"]}</td><td class="n">{r["nto"]}</td><td class="n">{r["mem"]}</td></tr>'
                                 for r in t) + '</tbody></table></div></details>')
        sec.append('</section>')
        parts.append('\n'.join(sec))
    n_runs = len(rows)
    n_to = sum(r['status'] == 'TIMEOUT' for r in rows)
    summ_html = ''.join(f'<figure class="plate"><img src="{s}" alt="{E(Path(s).stem)}" loading="lazy"></figure>' for s in summ)
    page = TEMPLATE.replace('{{NAV}}', nav).replace('{{SUMMARY}}', summ_html).replace('{{LAYERS}}', '\n'.join(parts)) \
        .replace('{{NRUNS}}', f'{n_runs:,}').replace('{{NTO}}', f'{n_to:,}') \
        .replace('{{NARCH}}', str(len({r["arch"] for r in rows})))
    (OUT / 'index.html').write_text(page)


TEMPLATE = (Path(__file__).resolve().parent / 'index_template.html').read_text()

if __name__ == '__main__':
    main()

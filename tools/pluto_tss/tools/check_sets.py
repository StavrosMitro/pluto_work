#!/usr/bin/env python3
"""SUPERSEDED by check_lines.py: this checks ONE tile (one origin) only, so it cannot see
start offsets that differ between tiles. Kept for the record of the v3 analysis.

Independent brute-force check of tile footprints and LLC set occupancy.

Enumerates every iteration point of one tile (band loops in the tile window,
loops below the band over their whole range), computes the byte address of
every access, and counts distinct cache lines per set. No ISL, no Pluto code.
Arrays are assumed line aligned. Two numbers per tile:
  sum_max: sum over arrays of the worst set of that array (placement-free bound,
           what the v3 model uses);
  joint:   worst set when the arrays are laid out back to back in declaration
           order (the manual assumption used before).
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/pluto_tss/tools'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import itertools, sys
import numpy as np

LINE, WAYS, CACHE = 64, 8, 2 << 20
NSETS = CACHE // (LINE * WAYS)


def lines_of(kernel, band, sizes, origin):
    # Chunked over the first iterator to bound memory.
    it = kernel['iters']
    rng = {}
    for v in it:
        if v in band:
            o = origin.get(v, 0)
            rng[v] = np.arange(o, min(o + sizes[band.index(v)], kernel['N'][v]))
        else:
            rng[v] = np.arange(kernel['N'][v])
    out = {}
    for x0 in rng[it[0]]:
        sub = dict(rng)
        sub[it[0]] = np.array([x0])
        for name, ln in lines_chunk(kernel, it, sub).items():
            out[name] = np.union1d(out.get(name, np.array([], np.int64)), ln)
    return out


def lines_chunk(kernel, it, rng):
    grids = np.meshgrid(*[rng[v] for v in it], indexing='ij')
    pt = {v: g.ravel().astype(np.int64) for v, g in zip(it, grids)}
    out = {}
    for name, subs in kernel['acc']:
        dims, elem = kernel['arrays'][name]
        stride = [int(np.prod(dims[m + 1:])) for m in range(len(dims))]
        idx = np.zeros_like(next(iter(pt.values())))
        for m, sub in enumerate(subs):
            e = np.full_like(idx, sub.get('', 0))
            for v, c in sub.items():
                if v:
                    e = e + c * pt[v]
            assert e.min() >= 0 and e.max() < dims[m], (name, m)
            idx = idx + stride[m] * e
        ln = np.unique(idx * elem // LINE)
        out[name] = np.union1d(out.get(name, np.array([], np.int64)), ln)
    return out


def occupancy(kernel, band, sizes, origin=None):
    lines = lines_of(kernel, band, sizes, origin or {})
    per, joint = {}, np.zeros(NSETS, np.int64)
    base = 0
    for name, (dims, elem) in kernel['arrays'].items():
        if name not in lines:
            continue
        h = np.bincount(lines[name] % NSETS, minlength=NSETS)
        per[name] = (int(h.max()), len(lines[name]) * LINE)
        hj = np.bincount((lines[name] + base) % NSETS, minlength=NSETS)
        joint += hj
        base += -(-int(np.prod(dims)) * elem // LINE)  # next array starts after this one
    return per, sum(v[0] for v in per.values()), int(joint.max())


def A(*terms, c=0):
    d = {'': c}
    for t in terms:
        if isinstance(t, tuple):
            d[t[0]] = t[1]
        else:
            d[t] = 1
    return d


FC_FWD = dict(iters=['i', 'j', 'p'], N=dict(i=32, j=4096, p=512),
              arrays={'a': ([32, 4096], 4), 'b': ([4096, 512], 4), 'c': ([32, 512], 4)},
              acc=[('c', [A('i'), A('p')]), ('b', [A('j'), A('p')]), ('a', [A('i'), A('j')])])
FC_DW = dict(iters=['k', 'p', 'i'], N=dict(k=4096, p=32, i=512),
             arrays={'input': ([32, 4096], 4), 'd_output': ([32, 512], 4), 'd_weights': ([4096, 512], 4)},
             acc=[('d_weights', [A('k'), A('i')]), ('d_output', [A('p'), A('i')]), ('input', [A('p'), A('k')])])
DW_NCHW12 = dict(iters=['k', 'c', 'r', 's', 'n', 'h', 'w'],
                 N=dict(k=32, c=32, r=3, s=3, n=32, h=32, w=32),
                 arrays={'I': ([32, 32, 34, 34], 4), 'G': ([32, 32, 32, 32], 4), 'O': ([32, 32, 3, 3], 4)},
                 acc=[('O', [A('k'), A('c'), A('r'), A('s')]),
                      ('I', [A('n'), A('c'), A('h', 'r'), A('w', 's')]),
                      ('G', [A('n'), A('k'), A('h'), A('w')])])
DW_FLAT12 = dict(iters=['k', 'c', 'r', 's', 'n', 't'],
                 N=dict(k=32, c=32, r=3, s=3, n=64, t=32 * 34),
                 arrays={'I': ([64, 32, 34 * 34 + 2], 4), 'G': ([64, 32, 32 * 34], 4), 'O': ([32, 32, 3, 3], 4)},
                 acc=[('O', [A('k'), A('c'), A('r'), A('s')]),
                      ('I', [A('n'), A('c'), A('t', ('r', 34), 's')]),
                      ('G', [A('n'), A('k'), A('t')])])
KERNELS = dict(fc_fwd=FC_FWD, fc_dw=FC_DW, dw_nchw12=DW_NCHW12, dw_flat12=DW_FLAT12)


def main():
    # usage: check_sets.py KERNEL band=i,p,j sizes=32,512,512 [origin=v:o,...]
    k = KERNELS[sys.argv[1]]
    kv = dict(a.split('=', 1) for a in sys.argv[2:])
    band = kv['band'].split(',')
    sizes = [int(x) for x in kv['sizes'].split(',')]
    origin = {}
    if 'origin' in kv:
        origin = {a.split(':')[0]: int(a.split(':')[1]) for a in kv['origin'].split(',')}
    per, smax, joint = occupancy(k, band, sizes, origin)
    print(f"{sys.argv[1]} band={band} sizes={sizes} origin={origin}")
    for n, (m, b) in per.items():
        print(f"  {n}: worst set {m} lines, {b} bytes in distinct lines")
    print(f"  sum of per-array worst sets = {smax} (budget 7)   joint back-to-back worst set = {joint}")


if __name__ == '__main__':
    main()

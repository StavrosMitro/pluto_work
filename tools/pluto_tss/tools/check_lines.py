#!/usr/bin/env python3
"""Independent check of the v3 cache model, over EVERY tile Pluto generates.

    check_lines.py RUN_DIR KERNEL [--json OUT] [--base NAME=BYTES,...|--base '*=BYTES']
                   [--addr NAME=0xHEX,...]
        KERNEL: a name in kernels.py, or a .json spec file. --base places array
        bases at a byte offset inside a line (e.g. the addresses of an ELF);
        default 0, i.e. line aligned. --addr gives every array its absolute
        address (e.g. from llvm-nm on the ELF) and also reports the JOINT worst
        set of all arrays together, for that one placement.

From RUN_DIR/pluto.log it reads only:
  - Pluto's schedule, the T(Sx) lines before and after tiling;
  - from the v3 report, the band structure (depth, width, statements), the
    cache parameters, and the model's lines/set per array for the final (or
    eval) sizes, which are the values under test.
The kernel (domain, accesses, declared arrays) comes from kernels.py, written
from the C source. No ISL and no model code are used.

Tiles are the real ones: tile coordinate of band dim d is floor(phi_d / T_d),
with T_d read from Pluto's tiled schedule ("phi/T"), or, for tile iterators
that Pluto prints by name ("zT3"), the band's tile size of that dim (42 for
dims that are loops for no statement); scalar rows that Pluto copies keep the
scalar itself. For every tile, every
iteration point is enumerated (loops below the band over their whole range),
every access is turned into a byte address with the declared row-major layout
and the array base at 0 (line aligned), and the distinct lines per cache set
are counted. Per array, the worst set over all tiles is compared with the
model's value; the model must never be lower (exit code 1 otherwise).

The enumeration per array only walks the iterators that the array's accesses
(or the tile coordinates and constraints coupled with them) depend on; tiles
that differ only in the other iterators touch the same elements.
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

import json, re, sys
from pathlib import Path
import numpy as np

sys.path.insert(0, str(_ws.resource(_ws.resource(Path(__file__)).resolve()).parent))
from kernels import CASES  # noqa: E402

SHIFT = 40  # pair encoding: key id << SHIFT | line


def split_top(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        depth += (ch == '(') - (ch == ')')
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    out.append(cur.strip())
    return out


def strip_parens(s):
    s = s.strip()
    while s.startswith('(') and s.endswith(')'):
        depth = 0
        for i, ch in enumerate(s):
            depth += (ch == '(') - (ch == ')')
            if depth == 0 and i < len(s) - 1:
                return s
        s = s[1:-1].strip()
    return s


def parse_affine(s):
    s = strip_parens(s).replace(' ', '')
    d = {}
    for t in re.findall(r'[+-]?[^+-]+', s):
        sign = -1 if t[0] == '-' else 1
        m = re.fullmatch(r'(\d+)?\*?([A-Za-z_]\w*)?', t.lstrip('+-'))
        if not m or (m.group(1) is None and m.group(2) is None):
            raise ValueError(f'cannot parse affine expression {s!r}')
        v = m.group(2) or ''
        d[v] = d.get(v, 0) + sign * (int(m.group(1)) if m.group(1) else 1)
    if not d:
        raise ValueError('empty expression')
    return d


def vars_of(d):
    return {v for v, c in d.items() if v and c}


def eval_affine(d, env, n):
    out = np.full(n, d.get('', 0), np.int64)
    for v, c in d.items():
        if v and c:
            out += c * env[v]
    return out


def parse_schedules(text):
    """Last schedule printed before tiling, and the first tiled one."""
    untiled, tiled = {}, {}
    for m in re.finditer(r'^T\((S\d+)\): \((.*)\)\s*$', text, re.M):
        S, comps = m.group(1), split_top(m.group(2))
        if any('/' in c or re.fullmatch(r'zT\d+', c) for c in comps):
            tiled.setdefault(S, comps)
        elif S not in tiled:
            untiled[S] = comps
    return untiled, tiled


BAND = re.compile(r'^\[tss-v3\] band depth=(\d+) width=(\d+) stmts=([\w,]+), cache (\d+) B, '
                  r'line (\d+) B, (\d+) ways, (\d+) sets, budget (\d+)', re.M)


def parse_bands(text):
    heads = list(BAND.finditer(text))
    bands = []
    for i, m in enumerate(heads):
        block = text[m.start():heads[i + 1].start() if i + 1 < len(heads) else len(text)]
        st = re.search(r'^\[tss-v3\] status=(\w+) sizes=([\d,]+) lines=(\d+)/(\d+)', block, re.M)
        rep = re.search(r'^\[tss-v3\] (?:final|eval)\s+sizes=[\d,]+.*\n((?:\[tss-v3\]     .*\n?)*)',
                        block, re.M)
        model = {}
        if rep:
            for a in re.finditer(r'^\[tss-v3\]     (\S+) span=\[[\d,]*\] bytes=\d+ lines/set=(\d+)',
                                 rep.group(1), re.M):
                model[a.group(1)] = int(a.group(2))
        bands.append(dict(depth=int(m.group(1)), width=int(m.group(2)), stmts=m.group(3).split(','),
                          line=int(m.group(5)), ways=int(m.group(6)), sets=int(m.group(7)),
                          budget=int(m.group(8)), status=st.group(1) if st else None,
                          sizes=[int(x) for x in st.group(2).split(',')] if st else None,
                          model_total=int(st.group(3)) if st else None, model=model))
    return bands


def tile_rules(band, untiled, tiled):
    """Per statement and tile coordinate p: (affine row, divisor or None=copied)."""
    P = band['depth'] + band['width']
    rules = {}
    for S in band['stmts']:
        U, Tl = untiled.get(S), tiled.get(S)
        if not U or not Tl or len(U) < P or len(Tl) < P:
            raise SystemExit(f'{S}: schedule not found or shorter than the band')
        rule = []
        for p in range(P):
            u = parse_affine(U[p])
            c = Tl[p]
            if p < band['depth']:
                rule.append((u, None))
            elif re.fullmatch(r'zT\d+', c):
                # A tile iterator Pluto prints by name (e.g. when the row has a
                # constant term): divisor = the band's tile size for this dim
                # (42 for dims that are loops for no statement).
                if not band['sizes']:
                    raise SystemExit(f'{S}: zT row without the band sizes')
                rule.append((u, band['sizes'][p - band['depth']]))
            elif '/' in c:
                num, den = c.rsplit('/', 1)
                if parse_affine(num) != u:
                    raise SystemExit(f'{S}: tiled row {c} does not match {U[p]}')
                T = int(den)
                if band['sizes'] and band['sizes'][p - band['depth']] != T:
                    raise SystemExit(f'{S}: Pluto tiled dim {p} by {T}, v3 reported '
                                     f'{band["sizes"][p - band["depth"]]}')
                rule.append((u, T))
            else:
                if parse_affine(c) != u:
                    raise SystemExit(f'{S}: copied row {c} does not match {U[p]}')
                rule.append((u, None))
        rules[S] = rule
    return rules


def key_values(rule_p, env, n):
    u, T = rule_p
    v = eval_affine(u, env, n)
    return v if T is None else np.floor_divide(v, T)


def enumerate_box(st, vs, cons, max_points=1 << 21):
    vs = list(vs)
    if not vs:
        yield {}, 1
        return
    ranges = [np.arange(*st['box'][v], dtype=np.int64) for v in vs]
    rest = int(np.prod([len(r) for r in ranges[1:]])) if len(vs) > 1 else 1
    step = max(1, max_points // max(1, rest))
    for i0 in range(0, len(ranges[0]), step):
        grids = np.meshgrid(ranges[0][i0:i0 + step], *ranges[1:], indexing='ij')
        env = {v: g.ravel() for v, g in zip(vs, grids)}
        n = env[vs[0]].size
        mask = np.ones(n, bool)
        for c in cons:
            mask &= eval_affine(c, env, n) >= 0
        if not mask.all():
            env = {v: a[mask] for v, a in env.items()}
            n = int(mask.sum())
        if n:
            yield env, n


def stack_keys(rule, pos, env, n):
    if not pos:
        return np.zeros((n, 0), np.int64)
    return np.stack([key_values(rule[p], env, n) for p in pos], axis=1)


def check_array(spec, band, rules, A, keep_lines=False):
    dims, elem = spec['arrays'][A][:2]
    base = spec['arrays'][A][2] if len(spec['arrays'][A]) > 2 else 0  # bytes (tests only)
    stride = [int(np.prod(dims[m + 1:])) for m in range(len(dims))]
    L, nsets = band['line'], band['sets']
    P = band['depth'] + band['width']
    feet = {}      # (S, rkey) -> sorted unique line ids
    members = {}   # full tile key -> list of (S, rkey)
    for S in band['stmts']:
        st = spec['stmts'][S]
        subs = [[parse_affine(x) for x in sub] for arr, sub in st['acc'] if arr == A]
        if not subs:
            continue
        rule = rules[S]
        cons = [parse_affine(c) for c in st.get('cons', [])]
        rel = set().union(*[vars_of(x) for sub in subs for x in sub])
        changed = True
        while changed:
            changed = False
            for vs in [vars_of(u) for u, _ in rule] + [vars_of(c) for c in cons]:
                if vs & rel and not vs <= rel:
                    rel |= vs
                    changed = True
        Rpos = [p for p in range(P) if vars_of(rule[p][0]) & rel]
        Ipos = [p for p in range(P) if p not in Rpos]
        order = sorted(rel, key=st['iters'].index)
        acc_lines = {}
        for env, n in enumerate_box(st, order, [c for c in cons if vars_of(c) <= rel]):
            keys = stack_keys(rule, Rpos, env, n)
            ukeys, kid = np.unique(keys, axis=0, return_inverse=True)
            kid = kid.reshape(-1).astype(np.int64)
            pairs = []
            for sub in subs:
                lin = np.zeros(n, np.int64)
                for m, x in enumerate(sub):
                    e = eval_affine(x, env, n)
                    if e.min() < 0 or e.max() >= dims[m]:
                        raise SystemExit(f'{S}: access to {A} leaves the declared extent')
                    lin += stride[m] * e
                pairs.append((kid << SHIFT) | ((base + lin * elem) // L))
            pairs = np.unique(np.concatenate(pairs))
            kp = pairs >> SHIFT
            cut = np.flatnonzero(np.diff(kp)) + 1
            for grp in np.split(pairs, cut):
                key = tuple(int(x) for x in ukeys[int(grp[0] >> SHIFT)])
                acc_lines.setdefault(key, []).append(grp & ((1 << SHIFT) - 1))
        for key, parts in acc_lines.items():
            feet[(S, key)] = np.unique(np.concatenate(parts))
        ivars = set().union(*[vars_of(rule[p][0]) for p in Ipos]) if Ipos else set()
        ikeys = set()
        for env, n in enumerate_box(st, sorted(ivars, key=st['iters'].index),
                                    [c for c in cons if vars_of(c) and vars_of(c) <= ivars]):
            ikeys |= set(map(tuple, np.unique(stack_keys(rule, Ipos, env, n), axis=0).tolist()))
        for rkey in acc_lines:
            for ikey in ikeys:
                full = [None] * P
                for p, v in zip(Rpos, rkey):
                    full[p] = v
                for p, v in zip(Ipos, ikey):
                    full[p] = v
                members.setdefault(tuple(full), []).append((S, rkey))
    per_tile, cache, kept = {}, {}, {}
    for full, mem in members.items():
        sig = tuple(sorted(mem))
        if sig not in cache:
            lines = feet[mem[0]] if len(mem) == 1 else np.unique(np.concatenate([feet[m] for m in mem]))
            cache[sig] = (int(np.bincount(lines % nsets).max()), len(lines), lines)
        per_tile[full] = cache[sig][:2]
        if keep_lines:
            kept[full] = cache[sig][2]
    return (per_tile, kept) if keep_lines else per_tile


def main():
    args = sys.argv[1:]
    out_json, bases = None, {}
    if '--json' in args:
        i = args.index('--json')
        out_json = _ws.resource(Path(args[i + 1]))
        del args[i:i + 2]
    addrs = {}
    if '--addr' in args:
        i = args.index('--addr')
        addrs = {k: int(v, 16) for k, v in (x.split('=') for x in args[i + 1].split(','))}
        del args[i:i + 2]
        bases = dict(addrs)
    if '--base' in args:
        i = args.index('--base')
        bases = {k: int(v) for k, v in (x.split('=') for x in args[i + 1].split(','))}
        del args[i:i + 2]
    run, kname = _ws.resource(Path(args[0])), args[1]
    spec = json.loads(_ws.resource(Path(kname)).read_text()) if kname.endswith('.json') else CASES[kname]
    if bases:
        spec = dict(spec, arrays={a: (v[0], v[1], bases.get(a, bases.get('*', 0)))
                                  for a, v in spec['arrays'].items()})
        print('array base offsets (bytes):', {a: v[2] for a, v in spec['arrays'].items()})
    text = (_ws.resource(run / 'pluto.log')).read_text()
    untiled, tiled = parse_schedules(text)
    bands = parse_bands(text)
    if not bands:
        raise SystemExit('no v3 band report in pluto.log')
    ok, report = True, []
    for b, band in enumerate(bands):
        rules = tile_rules(band, untiled, tiled)
        arrays = sorted({a for S in band['stmts'] for a, _ in spec['stmts'][S]['acc']})
        print(f'band {b}: depth={band["depth"]} width={band["width"]} stmts={",".join(band["stmts"])} '
              f'sizes={band["sizes"]} status={band["status"]} line={band["line"]} sets={band["sets"]}')
        tiles_all, rows, joint = {}, [], {}
        for A in arrays:
            if addrs:
                per_tile, kept = check_array(spec, band, rules, A, keep_lines=True)
                for full, ln in kept.items():
                    joint.setdefault(full, []).append(ln)
            else:
                per_tile = check_array(spec, band, rules, A)
            real = max(v[0] for v in per_tile.values())
            model = band['model'].get(A)
            bad = model is None or real > model
            ok &= not bad
            rows.append(dict(array=A, real=real, model=model, tiles=len(per_tile)))
            print(f'  {A:10s} real worst set {real:4d} over {len(per_tile):6d} tiles   model {model}'
                  f'{"   <-- MODEL BELOW REAL" if bad else ""}')
            for full, (mx, _) in per_tile.items():
                tiles_all.setdefault(full, 0)
                tiles_all[full] += mx
        worst_tile = max(tiles_all.values())
        if addrs:
            jw = max(int(np.bincount(np.unique(np.concatenate(v)) % band['sets']).max())
                     for v in joint.values())
            print(f'  JOINT worst set with these absolute addresses (all arrays together): {jw}   '
                  f'budget {band["budget"]}, ways {band["ways"]}')
        print(f'  sum over arrays, worst tile, arrays placed to collide: {worst_tile}   '
              f'model sum {band["model_total"]}   budget {band["budget"]}')
        report.append(dict(band=b, sizes=band['sizes'], status=band['status'], arrays=rows,
                           real_worst_tile_sum=worst_tile, model_sum=band['model_total'],
                           budget=band['budget']))
    print('RESULT', 'PASS: model >= real for every array' if ok else 'FAIL: model below real')
    if out_json:
        out_json.write_text(json.dumps(dict(ok=ok, bands=report), indent=1))
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()

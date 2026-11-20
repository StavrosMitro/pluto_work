#!/usr/bin/env python3
"""Soundness test of the v3 cache model on synthetic kernels (synth.py).

For every kernel, schedule (Pluto's default and --identity), cache
configuration, and a set of tile sizes chosen per band (unit, whole,
whole-1, and random picks of aligned and misaligned sizes), v3 evaluates the
given sizes (PLUTO_TSS_EVAL) and Pluto generates that tiling; check_lines.py
then counts, over ALL tiles, the real worst cache set of every array. The
model's value must never be lower. The model's own search result is checked
the same way.

Unknown layouts: v3 runs with PLUTO_TSS_IGNORE_PET=1 and its bound is checked
against several layouts consistent with the accesses (larger trailing
dimensions, array bases not line aligned).

Weak alignment: v3 runs with PLUTO_TSS_ALIGN = element size and is checked
with array bases at several element-aligned offsets inside a line.

    test_soundness.py OUTDIR [kernel ...] [--tests=known,unknown,align]
        -> OUTDIR/soundness.jsonl, summary on stdout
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

import json, random, re, resource, shutil, sys; from workspace_paths import os, subprocess
from pathlib import Path

HERE = _ws.resource(_workspace_root / 'tools/pluto_tss/tools')
sys.path.insert(0, str(HERE))
import check_lines as CL  # noqa: E402
import synth  # noqa: E402

V3 = _ws.resource(_workspace_root / 'artifacts/tss/bin/polycc')
PARAMS = {
    'L64W1R0': (4096, {'PLUTO_TSS_LINE': '64', 'PLUTO_TSS_WAYS': '1', 'PLUTO_TSS_RESERVE': '0'}),
    'L64W2R0': (8192, {'PLUTO_TSS_LINE': '64', 'PLUTO_TSS_WAYS': '2', 'PLUTO_TSS_RESERVE': '0'}),
    'L128W4R1': (16384, {'PLUTO_TSS_LINE': '128', 'PLUTO_TSS_WAYS': '4', 'PLUTO_TSS_RESERVE': '1'}),
    'L64W8R1': (32768, {'PLUTO_TSS_LINE': '64', 'PLUTO_TSS_WAYS': '8', 'PLUTO_TSS_RESERVE': '1'}),
}
FLAGS = ['--pet', '--tile', '--determine-tile-size', '--nounrolljam', '--noparallel', '--nodiamond-tile']
SCHEDULES = {'default': [], 'identity': ['--identity']}
PICK = [1, 2, 3, 5, 7, 8, 15, 16, 17, 31, 32, 33, 48, 64]


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))


def pluto(d, flags, env):
    r = subprocess.run([str(V3), 'input.c', *flags, '-o', 'out.c'], cwd=d, capture_output=True,
                       text=True, timeout=600, preexec_fn=limit, env={**os.environ, **env})
    log = r.stdout + r.stderr
    (_ws.resource(d / 'pluto.log')).write_text(log)
    return r.returncode, log


def band_dims(log):
    out = []
    for blk in re.split(r'^(?=\[tss-v3\] band )', log, flags=re.M)[1:]:
        out.append([(k, int(e)) for k, e in re.findall(r'^\[tss-v3\]   d\d+: (loop|scalar) extent=(\d+)',
                                                         blk, re.M)])
    return out


def size_sets(bands, rnd, n=9):
    sets = []
    for t in range(n):
        groups = []
        for dims in bands:
            g = []
            for kind, ext in dims:
                if kind == 'scalar':
                    g.append(42)
                elif t == 0:
                    g.append(1)
                elif t == 1:
                    g.append(ext)
                elif t == 2:
                    g.append(max(1, ext - 1))
                else:
                    g.append(min(ext, rnd.choice(PICK + [ext, max(1, ext - 1), max(1, ext // 2 + 1)])))
            groups.append(g)
        if groups not in sets:
            sets.append(groups)
    return sets


def check(d, spec):
    text = (_ws.resource(d / 'pluto.log')).read_text()
    untiled, tiled = CL.parse_schedules(text)
    rows = []
    for b, band in enumerate(CL.parse_bands(text)):
        rules = CL.tile_rules(band, untiled, tiled)
        for A in sorted({a for S in band['stmts'] for a, _ in spec['stmts'][S]['acc']}):
            per_tile = CL.check_array(spec, band, rules, A)
            rows.append(dict(band=b, sizes=band['sizes'], status=band['status'], array=A,
                             real=max(v[0] for v in per_tile.values()), model=band['model'].get(A),
                             tiles=len(per_tile)))
    return rows


def main():
    out = _ws.resource(Path(sys.argv[1]))
    out.mkdir(parents=True, exist_ok=True)
    res = open(_ws.resource(out / 'soundness.jsonl'), 'a')
    summary = {}

    def record(row):
        res.write(json.dumps(row) + '\n')
        res.flush()
        key = row['test']
        s = summary.setdefault(key, dict(comparisons=0, violations=0, tight=0, errors=0, slack=0))
        if 'error' in row:
            s['errors'] += 1
            return
        s['comparisons'] += 1
        if row['model'] is None or row['real'] > row['model']:
            s['violations'] += 1
            print('VIOLATION', json.dumps(row), flush=True)
        else:
            s['tight'] += row['real'] == row['model']
            s['slack'] += row['model'] - row['real']

    tests = {'known', 'unknown', 'align'}
    for a in sys.argv[2:]:
        if a.startswith('--tests='):
            tests = set(a.split('=', 1)[1].split(','))
    names = [a for a in sys.argv[2:] if not a.startswith('--')] or list(synth.KERNELS)
    for kname in names:
        k = synth.KERNELS[kname]
        spec = synth.spec(k)
        elems = {e for _, e in spec['arrays'].values()}
        for sname, sflags in SCHEDULES.items():
            for pname, (cache, penv) in PARAMS.items():
                d = _ws.resource(_ws.resource(_ws.resource(out / kname) / sname) / pname)
                shutil.rmtree(d, ignore_errors=True)
                d.mkdir(parents=True)
                (_ws.resource(d / 'input.c')).write_text(synth.c_source(k))
                flags = FLAGS + sflags + [f'--cache-size={cache}']
                base = dict(kernel=kname, schedule=sname, params=pname)
                rc, log = pluto(d, flags, penv)
                if rc != 0:
                    record(dict(base, test='known', error=f'pluto rc={rc}',
                                status=re.findall(r'status=\w+.*', log)[-1:]))
                    continue
                runs = [('search', d)] if 'known' in tests else []
                rnd = random.Random(f'{kname}/{sname}/{pname}/known')
                for sizes in (size_sets(band_dims(log), rnd) if 'known' in tests else []):
                    dd = _ws.resource(d / ('eval_' + '_'.join('-'.join(map(str, g)) for g in sizes)))
                    dd.mkdir(exist_ok=True)
                    shutil.copy(_ws.resource(d / 'input.c'), dd)
                    env = dict(penv, PLUTO_TSS_EVAL=';'.join(','.join(map(str, g)) for g in sizes))
                    rc, _ = pluto(dd, flags, env)
                    runs.append(('eval', dd) if rc == 0 else ('error', dd))
                for mode, dd in runs:
                    if mode == 'error':
                        record(dict(base, test='known', run=dd.name, error='pluto failed'))
                        continue
                    try:
                        for row in check(dd, spec):
                            record(dict(base, test='known', run=dd.name, **row))
                    except (SystemExit, Exception) as e:
                        record(dict(base, test='known', run=dd.name, error=str(e)[:300]))
                # Weak alignment: bases at any multiple of the element inside a line.
                if 'align' in tests and len(elems) == 1:
                    elem = next(iter(elems))
                    rnd = random.Random(f'{kname}/{sname}/{pname}/align')
                    for sizes in size_sets(band_dims(log), rnd, n=5)[:5]:
                        dd = _ws.resource(d / ('align_' + '_'.join('-'.join(map(str, g)) for g in sizes)))
                        dd.mkdir(exist_ok=True)
                        shutil.copy(_ws.resource(d / 'input.c'), dd)
                        env = dict(penv, PLUTO_TSS_ALIGN=str(elem),
                                   PLUTO_TSS_EVAL=';'.join(','.join(map(str, g)) for g in sizes))
                        rc, _ = pluto(dd, flags, env)
                        if rc != 0:
                            record(dict(base, test='align', run=dd.name, error=f'pluto rc={rc}'))
                            continue
                        line = int(penv['PLUTO_TSS_LINE'])
                        for boff in sorted({elem, 2 * elem, 16, line // 2 + elem, line - elem}):
                            sp = synth.spec(k)
                            names_ = sorted(sp['arrays'])
                            # different offsets for different arrays too
                            sp['arrays'] = {a: (dm, e, (boff + i * elem) % line)
                                            for i, (a, (dm, e)) in enumerate(sorted(sp['arrays'].items()))}
                            try:
                                for row in check(dd, sp):
                                    record(dict(base, test='align', run=dd.name, base_offset=boff, **row))
                            except (SystemExit, Exception) as e:
                                record(dict(base, test='align', run=dd.name, error=str(e)[:300]))
                # Unknown layout: the bound must hold for every layout consistent with the accesses.
                if 'unknown' not in tests or sname != 'default' or len(elems) != 1:
                    continue
                elem = next(iter(elems))
                rnd = random.Random(f'{kname}/{sname}/{pname}/unknown')
                for sizes in size_sets(band_dims(log), rnd, n=4)[:4]:
                    dd = _ws.resource(d / ('unknown_' + '_'.join('-'.join(map(str, g)) for g in sizes)))
                    dd.mkdir(exist_ok=True)
                    shutil.copy(_ws.resource(d / 'input.c'), dd)
                    env = dict(penv, PLUTO_TSS_IGNORE_PET='1',
                               PLUTO_TSS_EVAL=';'.join(','.join(map(str, g)) for g in sizes))
                    rc, _ = pluto(dd, flags + [f'--data-element-size={elem}'], env)
                    if rc != 0:
                        record(dict(base, test='unknown', run=dd.name, error=f'pluto rc={rc}'))
                        continue
                    layouts = {'declared': {}}
                    for grow in (1, 13, 64):
                        layouts[f'last+{grow}'] = {
                            a: [x + 2 for x in dims[:-1]] + [dims[-1] + grow]
                            for a, (dims, _) in spec['arrays'].items()}
                    for lname, over in layouts.items():
                        for boff in (0, elem, 64 - elem):
                            sp = synth.spec(k, over)
                            sp['arrays'] = {a: (dm, e, boff) for a, (dm, e) in sp['arrays'].items()}
                            try:
                                for row in check(dd, sp):
                                    record(dict(base, test='unknown', run=dd.name, layout=lname,
                                                base_offset=boff, **row))
                            except (SystemExit, Exception) as e:
                                record(dict(base, test='unknown', run=dd.name, layout=lname,
                                            error=str(e)[:300]))
        print(kname, json.dumps(summary), flush=True)
    (_ws.resource(out / 'soundness_summary.json')).write_text(json.dumps(summary, indent=1))
    print('SUMMARY', json.dumps(summary))
    bad = sum(s['violations'] for s in summary.values())
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()

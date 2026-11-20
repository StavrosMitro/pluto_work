#!/usr/bin/env python3
"""The bracket search against exhaustive search, on small problems.

For each synthetic kernel (synth.py), schedule, cache configuration, VLMAX
and set of reuse coefficients (Pluto's own, plus PLUTO_TSS_GAMMA overrides),
v3 runs with PLUTO_TSS_EXHAUSTIVE=1. For every vector candidate it then also
checks every member of the family exactly and prints the largest passing
member next to the search result (MATCH / MISMATCH), whether passing was
monotone in k, and what a plain binary search would have returned.

The comparison is within the search space of v3: the family
T_d = clamp(round(gamma_d k/8), 1, N_d) for each listed vector candidate.
Sizes outside it are not considered by either side.

    test_search.py OUTDIR [kernel ...]   -> OUTDIR/search.jsonl, summary on stdout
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
import synth  # noqa: E402

V3 = _ws.resource(_workspace_root / 'artifacts/tss/bin/polycc')
PARAMS = {
    'L64W1R0': (4096, {'PLUTO_TSS_LINE': '64', 'PLUTO_TSS_WAYS': '1', 'PLUTO_TSS_RESERVE': '0'}),
    'L64W2R0': (8192, {'PLUTO_TSS_LINE': '64', 'PLUTO_TSS_WAYS': '2', 'PLUTO_TSS_RESERVE': '0'}),
    'L128W4R1': (16384, {'PLUTO_TSS_LINE': '128', 'PLUTO_TSS_WAYS': '4', 'PLUTO_TSS_RESERVE': '1'}),
    'L64W8R1': (32768, {'PLUTO_TSS_LINE': '64', 'PLUTO_TSS_WAYS': '8', 'PLUTO_TSS_RESERVE': '1'}),
    'L64W8R1big': (131072, {'PLUTO_TSS_LINE': '64', 'PLUTO_TSS_WAYS': '8', 'PLUTO_TSS_RESERVE': '1'}),
}
FLAGS = ['--pet', '--tile', '--determine-tile-size', '--nounrolljam', '--noparallel', '--nodiamond-tile']
SCHEDULES = {'default': [], 'identity': ['--identity']}
BOUNDS = re.compile(r'^\[tss-v3\]   (vector=\S+): bounds k<=(-?\d+) \(necessary\), k<=(-?\d+) '
                    r'\(sufficient\), exact checks=(\d+)', re.M)
EXH = re.compile(r'^\[tss-v3\]   exhaustive (\S+): members=(\d+) fitting=(\d+) monotone=(\w+) '
                 r'largest=(\S+) search=(\S+) binary=(\S+) => (\w+)', re.M)


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))


def pluto(d, flags, env):
    r = subprocess.run([str(V3), 'input.c', *flags, '-o', 'out.c'], cwd=d, capture_output=True,
                       text=True, timeout=900, preexec_fn=limit, env={**os.environ, **env})
    log = r.stdout + r.stderr
    (_ws.resource(d / 'pluto.log')).write_text(log)
    return r.returncode, log


def main():
    out = _ws.resource(Path(sys.argv[1]))
    out.mkdir(parents=True, exist_ok=True)
    res = open(_ws.resource(out / 'search.jsonl'), 'w')
    tot = dict(runs=0, failed_runs=0, comparisons=0, match=0, mismatch=0, incomplete=0,
               non_monotone=0, binary_not_largest=0, no_member_passes=0, scan_needed=0)
    names = sys.argv[2:] or list(synth.KERNELS)
    for kname in names:
        k = synth.KERNELS[kname]
        for sname, sflags in SCHEDULES.items():
            for pname, (cache, penv) in PARAMS.items():
                for vl in ('0', '16'):
                    d0 = _ws.resource(_ws.resource(_ws.resource(_ws.resource(out / kname) / sname) / pname) / f'vl{vl}')
                    shutil.rmtree(d0, ignore_errors=True)
                    d0.mkdir(parents=True)
                    (_ws.resource(d0 / 'input.c')).write_text(synth.c_source(k))
                    flags = FLAGS + sflags + [f'--cache-size={cache}']
                    env0 = dict(penv, PLUTO_TSS_VLMAX=vl, PLUTO_TSS_EXHAUSTIVE='1')
                    rc, log = pluto(d0, flags, env0)
                    widths = [len(re.findall(r'^\[tss-v3\]   d\d+:', b, re.M))
                              for b in re.split(r'^(?=\[tss-v3\] band )', log, flags=re.M)[1:]]
                    variants = [None]
                    rnd = random.Random(f'{kname}/{sname}/{pname}/{vl}')
                    if rc == 0 and len(widths) == 1:
                        for _ in range(3):
                            variants.append(','.join(str(rnd.choice([0.5, 1, 2, 3, 5]))
                                                     for _ in range(widths[0])))
                    for g in variants:
                        if g is None:
                            d = d0
                        else:
                            d = _ws.resource(d0 / ('gamma_' + g.replace(',', '_')))
                            d.mkdir(exist_ok=True)
                            shutil.copy(_ws.resource(d0 / 'input.c'), d)
                            rc, log = pluto(d, flags, dict(env0, PLUTO_TSS_GAMMA=g))
                        tot['runs'] += 1
                        row = dict(kernel=kname, schedule=sname, params=pname, vlmax=vl, gamma=g, rc=rc)
                        if rc != 0:
                            tot['failed_runs'] += 1
                            row['status'] = re.findall(r'status=\w+.*', log)[-1:]
                            res.write(json.dumps(row) + '\n')
                            continue
                        row['candidates'] = []
                        bounds = {m.group(1): (int(m.group(2)), int(m.group(3)), int(m.group(4)))
                                  for m in BOUNDS.finditer(log)}
                        tot['scan_needed'] += sum(1 for b in bounds.values() if b[2] > 0)
                        row['bounds'] = bounds
                        for m in EXH.finditer(log):
                            c = dict(candidate=m.group(1), members=int(m.group(2)), fitting=int(m.group(3)),
                                     monotone=m.group(4) == 'yes', largest=m.group(5), search=m.group(6),
                                     binary=m.group(7), verdict=m.group(8))
                            row['candidates'].append(c)
                            tot['comparisons'] += 1
                            tot[{'MATCH': 'match', 'MISMATCH': 'mismatch'}.get(c['verdict'], 'incomplete')] += 1
                            tot['non_monotone'] += not c['monotone']
                            tot['binary_not_largest'] += c['binary'] != c['largest']
                            tot['no_member_passes'] += c['largest'] == 'none'
                            if c['verdict'] != 'MATCH':
                                print('NOT MATCH', json.dumps(row | {'cand': c}), flush=True)
                        res.write(json.dumps(row) + '\n')
                        res.flush()
        print(kname, json.dumps(tot), flush=True)
    (_ws.resource(out / 'search_summary.json')).write_text(json.dumps(tot, indent=1))
    print('SUMMARY', json.dumps(tot))
    sys.exit(1 if tot['mismatch'] or tot['incomplete'] else 0)


if __name__ == '__main__':
    main()

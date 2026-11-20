#!/usr/bin/env python3
"""Real worst cache sets, over all tiles, of the tile sizes that stock Pluto and v2 chose.

    eval_others.py OLD_RUNS NEW_RUNS [case ...]

For every case in OLD_RUNS/results.jsonl where stock or v2 produced tile sizes,
the v3.1 binary re-tiles the same input with exactly those sizes
(PLUTO_TSS_EVAL), so Pluto generates that tiling, and check_lines.py counts the
real worst set of every array over all tiles. Results go to
NEW_RUNS/<case>/eval_<tool>/ and NEW_RUNS/eval_others.jsonl.
One Pluto at a time, 2 GiB address-space limit.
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

import json, re, resource, shutil, sys; from workspace_paths import os, subprocess
from pathlib import Path

HERE = _ws.resource(_workspace_root / 'tools/pluto_tss/tools')
V3 = str(_ws.resource(_workspace_root / 'artifacts/tss/bin/polycc'))


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))


def main():
    old, new = _ws.resource(Path(sys.argv[1])), _ws.resource(Path(sys.argv[2]))
    only = sys.argv[3:]
    out = open(_ws.resource(new / 'eval_others.jsonl'), 'w')
    for line in open(_ws.resource(old / 'results.jsonl')):
        r = json.loads(line)
        if r['tool'] not in ('stock', 'v2') or not r.get('sizes') or (only and r['case'] not in only):
            continue
        case, tool = r['case'], r['tool']
        v3 = _ws.resource(new / case / 'v3')
        widths = [len(re.findall(r'^\[tss-v3\]   d\d+:', b, re.M))
                  for b in re.split(r'^(?=\[tss-v3\] band )', (_ws.resource(v3 / 'pluto.log')).read_text(), flags=re.M)[1:]]
        sizes, groups = list(r['sizes']), []
        for w in widths:
            groups.append(sizes[:w])
            sizes = sizes[w:]
        row = dict(case=case, tool=tool, sizes=r['sizes'])
        if sizes or any(len(g) != w for g, w in zip(groups, widths)):
            row['error'] = f'sizes {r["sizes"]} do not match band widths {widths}'
            out.write(json.dumps(row) + '\n')
            print(json.dumps(row))
            continue
        d = new / case / f'eval_{tool}'
        shutil.rmtree(d, ignore_errors=True)
        d.mkdir(parents=True)
        shutil.copy(_ws.resource(v3 / 'input.c'), d)
        cmd = (_ws.resource(v3 / 'command.txt')).read_text().split()
        cmd[0] = V3
        env = {**os.environ, 'PLUTO_TSS_EVAL': ';'.join(','.join(map(str, g)) for g in groups)}
        p = subprocess.run(cmd, cwd=d, capture_output=True, text=True, timeout=900, preexec_fn=limit, env=env)
        (_ws.resource(d / 'pluto.log')).write_text(p.stdout + p.stderr)
        row['rc'] = p.returncode
        if p.returncode == 0:
            c = subprocess.run([sys.executable, str(_ws.resource(_workspace_root / 'tools/pluto_tss/tools/check_lines.py')), str(d), case, '--json',
                                str(_ws.resource(d / 'check_lines.json'))], capture_output=True, text=True,
                               preexec_fn=limit, timeout=3600)
            (_ws.resource(d / 'check_lines.txt')).write_text(c.stdout + c.stderr)
            row['check_rc'] = c.returncode
            if (_ws.resource(d / 'check_lines.json')).exists():
                row['result'] = json.loads((_ws.resource(d / 'check_lines.json')).read_text())
        out.write(json.dumps(row) + '\n')
        out.flush()
        res = row.get('result') or {}
        print(case, tool, row.get('rc'), [(b['sizes'], b['real_worst_tile_sum'], b['model_sum'])
                                         for b in res.get('bands', [])], flush=True)


if __name__ == '__main__':
    main()

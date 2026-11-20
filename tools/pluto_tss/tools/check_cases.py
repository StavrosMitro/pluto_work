#!/usr/bin/env python3
"""check_lines.py on every case of a run_cases.py output directory.

    check_cases.py RUNS_DIR [case ...] [--base SPEC] [--tag NAME]
        --base is passed to check_lines.py (array base offsets, e.g. '*=16');
        --tag NAME writes check_lines_NAME.{txt,json} instead of check_lines.*

One case at a time under a 2 GiB address-space limit; writes
RUNS_DIR/<case>/v3/check_lines.{txt,json} and RUNS_DIR/check_lines.jsonl.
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

import json, resource, sys, time; from workspace_paths import subprocess
from pathlib import Path

HERE = _ws.resource(_workspace_root / 'tools/pluto_tss/tools')
sys.path.insert(0, str(HERE))
from kernels import CASES  # noqa: E402


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))


args = sys.argv[1:]
base, tag = None, ''
if '--base' in args:
    i = args.index('--base'); base = args[i + 1]; del args[i:i + 2]
if '--tag' in args:
    i = args.index('--tag'); tag = '_' + args[i + 1]; del args[i:i + 2]
runs = _ws.resource(Path(args[0]))
names = args[1:] or [c for c in CASES if (_ws.resource(_ws.resource(_ws.resource(runs / c) / 'v3') / 'pluto.log')).exists()]
with open(_ws.resource(runs / f'check_lines{tag}.jsonl'), 'a') as out:
    for c in names:
        d = _ws.resource(_ws.resource(runs / c) / 'v3')
        t0 = time.time()
        js = _ws.resource(d / f'check_lines{tag}.json')
        cmd = [sys.executable, str(_ws.resource(_workspace_root / 'tools/pluto_tss/tools/check_lines.py')), str(d), c, '--json', str(js)]
        if base:
            cmd += ['--base', base]
        r = subprocess.run(cmd, capture_output=True, text=True, preexec_fn=limit, timeout=3600)
        (_ws.resource(d / f'check_lines{tag}.txt')).write_text(r.stdout + r.stderr)
        res = json.loads(js.read_text()) if js.exists() else None
        row = dict(case=c, rc=r.returncode, seconds=round(time.time() - t0, 1), base=base, result=res)
        out.write(json.dumps(row) + '\n')
        out.flush()
        print(c, r.returncode, row['seconds'], 's', (r.stdout.strip().splitlines() or [r.stderr[-300:]])[-1])

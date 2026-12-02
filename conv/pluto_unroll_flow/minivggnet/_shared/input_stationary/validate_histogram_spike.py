#!/usr/bin/env python3
"""Replay the exact original pilot ELFs with the histogram-enabled Spike."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/input_stationary'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import concurrent.futures, hashlib, json, re; from workspace_paths import subprocess
from pilot import ROOT,limit
from process import run
out=_ws.resource(_workspace_root / 'experiments/input_stationary/spike/histogram_validation');out.mkdir(exist_ok=True)
binary=_ws.resource(_workspace_root / 'artifacts/conv/input_stationary/spike/trace_bin/spike')
pilot=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/spike/pilot_summary.json')).read_text())
def one(record):
    elf=__import__('pathlib').Path(record['command'][-1])
    assert hashlib.sha256(elf.read_bytes()).hexdigest()==record['elf_sha256']
    cmd=[str(binary),'-g',*record['command'][1:]]
    log=_ws.resource(out/(elf.parent.name+f'_v{record["vlen"]}.log'))
    with log.open('w') as f:r=run(cmd,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=180)
    text=log.read_text();assert 'PC Histogram size:' in text
    results={m[0]:(m[1],int(m[2]),int(m[3])) for m in re.findall(r'^RESULT (\S+) (PASS|FAIL) (\d+) (\d+)$',text,re.M)}
    assert results=={r['kernel']:(r['result'],r['instructions'],r['mismatches']) for r in record['kernels']}
    print('MATCH',elf.parent.name,record['vlen'],len(results),flush=True)
    return dict(vlen=record['vlen'],kernels=len(results),same_instructions=True,correctness='PASS',elf_sha256=record['elf_sha256'],log=str(_ws.relative(log, ROOT)))
with concurrent.futures.ThreadPoolExecutor(2) as pool:results=list(pool.map(one,pilot['results']))
(_ws.resource(out/'summary.json')).write_text(json.dumps(dict(passed=True,checks=sum(r['kernels'] for r in results),histogram_spike_sha256=hashlib.sha256(binary.read_bytes()).hexdigest(),results=results),indent=2)+'\n')
print('VALIDATED',sum(r['kernels'] for r in results),'exact instruction-count and numerical matches',flush=True)

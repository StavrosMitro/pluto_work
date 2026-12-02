#!/usr/bin/env python3
"""Build an isolated tracing-capable Spike without changing ~/ara."""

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

import json, time, shutil; from workspace_paths import os, subprocess
from pathlib import Path
from pilot import ROOT,limit
from process import run
source=_ws.resource(Path.home()/'ara/toolchain/riscv-isa-sim')
out=_ws.resource(Path('/tmp/conv-spike-trace-build'))
out.mkdir(parents=True,exist_ok=True)
env=dict(os.environ,CC='/usr/bin/gcc',CXX='/usr/bin/g++',CFLAGS='-O2 -g0',CXXFLAGS='-O2 -g0')
configure=[str(_ws.resource(source/'configure')),'--prefix='+str(_ws.resource(out/'install')),'--enable-commitlog','--enable-histogram','--without-boost','--without-boost-asio','--without-boost-regex']
start=time.monotonic()
with (_ws.resource(out/'configure.log')).open('w') as f:
    run(configure,cwd=out,env=env,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=180)
with (_ws.resource(out/'make.log')).open('w') as f:
    # One compiler under one shared heavy slot; benchmark may use the other.
    run(['make','-j1','spike'],cwd=out,env=env,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=7200)
(_ws.resource(out/'build_record.json')).write_text(json.dumps(dict(source=str(source),configure=configure,make=['make','-j1','spike'],seconds=time.monotonic()-start,source_modified=False,trace_only=True),indent=2)+'\n')
artifact=_ws.resource(_workspace_root / 'experiments/input_stationary/spike/trace_bin');artifact.mkdir(parents=True,exist_ok=True)
for name in ('spike','build_record.json','config.h'):shutil.copy2(_ws.resource(out/name),_ws.resource(artifact/name))
print('BUILT',_ws.resource(artifact/'spike'),flush=True)

#!/usr/bin/env python3
"""Actual automatic Pluto tiling and independent native dInput validation."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dinput'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse, concurrent.futures, csv, datetime, hashlib, json, re, resource, sys, time; from workspace_paths import os, subprocess
from pathlib import Path
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
HERE=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')
sys.path.insert(0,str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary')))
from process import run
# 2026-12-02: the private patched Pluto (toolchains/dinput) was deleted; stock Pluto, free schedule.
PLUTO=_ws.resource(Path.home() / 'pluto/polycc')
STOCK_FLAGS=['--coeff-bound=2048']  # lets Pluto skew so every loop enters the band (no tile-model crash)
LAYERS={'conv1_2':dict(C=32,K=32,P=32,Q=32),'conv2_2':dict(C=64,K=64,P=16,Q=16)}
CACHE=2097152

def digest(data):return hashlib.sha256(data).hexdigest()
def stamp():return datetime.datetime.now(datetime.timezone(datetime.timedelta(hours=2))).isoformat(timespec='seconds')
def limit():resource.setrlimit(resource.RLIMIT_AS,(2<<30,2<<30))
def event(case,step,**details):
    row=dict(time=stamp(),case=case,step=step,**details)
    with (_ws.resource(_workspace_root / 'results/conv/dinput/validation/events.jsonl')).open('a') as f:f.write(json.dumps(row)+'\n')
    print(case,step,json.dumps(details),flush=True)

def operation(command,directory,log,timeout):
    with log.open('w') as f:
        return run(command,cwd=directory,stdout=f,stderr=subprocess.STDOUT,preexec_fn=limit,timeout=timeout).returncode

CATALOGUE=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/catalogue')
TILED=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/tiled_scalar')
VALIDATION=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/validation')

def case_dir(row):
    baseline=all(row['factors'][a]==1 for a in ('n','c','h','w','k'))
    return _ws.resource(_ws.resource(_ws.resource(HERE/('vectorized' if baseline else 'unrolled'))/row['group'])/row['name'])

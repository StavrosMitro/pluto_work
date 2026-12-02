#!/usr/bin/env python3
"""Finish local preparation after the Pluto grid is complete; never access hardware."""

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

from pathlib import Path
import argparse, json, sys, time; from workspace_paths import subprocess
HERE=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary')

def main():
    steps=('vectorize','check','build','report')
    ap=argparse.ArgumentParser();ap.add_argument('--from-step',choices=steps,default='vectorize');args=ap.parse_args()
    while not (_ws.resource(_workspace_root / 'experiments/input_stationary/pluto_grid.json')).exists():time.sleep(1)
    grid=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/pluto_grid.json')).read_text());assert len(grid)==3488
    for step in steps[steps.index(args.from_step):]:
        print('START',step,flush=True)
        with (_ws.resource(HERE/(step+'_full.log'))).open('w') as log:
            subprocess.run([sys.executable,str(_ws.resource(HERE/(step+'.py')))],cwd=HERE.parent,stdout=log,stderr=subprocess.STDOUT,check=True)
        print('DONE',step,flush=True)
    print('ALL_LOCAL_PREPARATION_COMPLETE; FPGA not run',flush=True)
if __name__=='__main__':main()

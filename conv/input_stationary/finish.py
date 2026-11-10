#!/usr/bin/env python3
"""Finish local preparation after the Pluto grid is complete; never access hardware."""
from pathlib import Path
import argparse,json,subprocess,sys,time
HERE=Path(__file__).resolve().parent

def main():
    steps=('vectorize','check','build','report')
    ap=argparse.ArgumentParser();ap.add_argument('--from-step',choices=steps,default='vectorize');args=ap.parse_args()
    while not (HERE/'pluto_grid.json').exists():time.sleep(1)
    grid=json.loads((HERE/'pluto_grid.json').read_text());assert len(grid)==3488
    for step in steps[steps.index(args.from_step):]:
        print('START',step,flush=True)
        with (HERE/(step+'_full.log')).open('w') as log:
            subprocess.run([sys.executable,str(HERE/(step+'.py'))],cwd=HERE.parent,stdout=log,stderr=subprocess.STDOUT,check=True)
        print('DONE',step,flush=True)
    print('ALL_LOCAL_PREPARATION_COMPLETE; FPGA not run',flush=True)
if __name__=='__main__':main()

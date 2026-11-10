#!/usr/bin/env python3
"""Actual automatic Pluto tiling and independent native dInput validation."""
import argparse,concurrent.futures,csv,datetime,hashlib,json,os,re,resource,subprocess,sys,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
HERE=ROOT/'dinput'
sys.path.insert(0,str(ROOT/'input_stationary'))
from process import run
PLUTO=HERE/'toolchain/polycc'
LAYERS={'conv1_2':dict(C=32,K=32,P=32,Q=32),'conv2_2':dict(C=64,K=64,P=16,Q=16)}
CACHE=2097152

def digest(data):return hashlib.sha256(data).hexdigest()
def stamp():return datetime.datetime.now(datetime.timezone(datetime.timedelta(hours=2))).isoformat(timespec='seconds')
def limit():resource.setrlimit(resource.RLIMIT_AS,(2<<30,2<<30))
def event(case,step,**details):
    row=dict(time=stamp(),case=case,step=step,**details)
    with (HERE/'validation/events.jsonl').open('a') as f:f.write(json.dumps(row)+'\n')
    print(case,step,json.dumps(details),flush=True)

def operation(command,directory,log,timeout):
    with log.open('w') as f:
        return run(command,cwd=directory,stdout=f,stderr=subprocess.STDOUT,preexec_fn=limit,timeout=timeout).returncode

CATALOGUE=HERE/'catalogue'
TILED=HERE/'tiled_scalar'
VALIDATION=HERE/'validation'

def case_dir(row):
    baseline=all(row['factors'][a]==1 for a in ('n','c','h','w','k'))
    return HERE/('vectorized' if baseline else 'unrolled')/row['group']/row['name']

#!/usr/bin/env python3
"""Authentic Pluto IS grid, two bounded workers, resumable and auditable."""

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

from concurrent.futures import ThreadPoolExecutor,as_completed
from pathlib import Path
import argparse, hashlib, json, re, time; from workspace_paths import subprocess
from pilot import ROOT,ROOTS,LAYERS,limit
from process import run as heavy_run

def groups():
    for variant in ROOTS:
        for layer in LAYERS:
            for b in ([0] if variant=='nchw' else ([8,16,32] if layer=='conv1_2' else [8,16,32,64])):
                yield variant,layer,b

def run(variant,layer,b,schedule,u,profile,band=None):
    c,p,ref=LAYERS[layer];group=layer+(f'_B{b}' if b else '')
    name=f'{group}_{schedule}_{profile}_u{u}'
    d=_ws.resource(_ws.resource(ROOTS[variant]/'grid')/name);d.mkdir(parents=True,exist_ok=True)
    meta_file=_ws.resource(d/'metadata.json')
    if meta_file.exists():
        try:cached=json.loads(meta_file.read_text())
        except json.JSONDecodeError:cached={}
        if cached.get('tile_io_version')==2:return cached
    start=time.monotonic()
    subprocess.run(['gcc','-E','-P',f'-DC={c}',f'-DK={c}',f'-DP={p}',f'-DQ={p}',f'-DB={b or 1}','-DN=1',str(_ws.resource(ROOTS[variant]/'conv.c')),'-o',str(_ws.resource(d/'input.c'))],check=True)
    tiles={}
    for dim in band or []:
        value=1
        if dim=='oi' and variant=='nchw':value=p
        if dim=='kk' and variant=='nchwc_output':value=b
        if dim=='cc' and variant=='nchwc_input':value=b
        if profile=='channel' and dim in ('k','kb' if variant=='nchwc_output' else 'kk'):value=u
        if profile=='spatial' and dim=='oj':value=u
        if profile=='full' and dim in ('k','kb','kk'):
            value=c//b if dim=='kb' else c if dim=='k' else b
        # SIMD axis must retain full strip in both profiles.
        if (dim=='oi' and variant=='nchw') or (dim=='kk' and variant=='nchwc_output') or (dim=='cc' and variant=='nchwc_input'):value=p if variant=='nchw' else b
        tiles[dim]=value
    # Pluto lib/tile.c read_tile_sizes consumes NO entry for scalar schedule dimensions.
    # The diagnostic "Reading N sizes" counts those dimensions nevertheless.
    consumed=[x for x in band or [] if not re.fullmatch(r'-?\d+',x)]
    if band is not None:(_ws.resource(d/'tile.sizes')).write_text(''.join(str(tiles[x])+'\n' for x in consumed))
    cmd=[str(_ws.resource(Path.home()/'pluto/polycc')),'input.c','--pet','--noparallel',*(['--identity','--nointratileopt'] if schedule=='preserved' else []),'--nounrolljam' if u==1 else f'--ufactor={u}','--debug','-o','out.c']
    meta=dict(tile_io_version=2,variant=variant,layer=layer,block=b,group=group,name=name,schedule=schedule,profile=profile,ufactor=u,band=band,consumed_tile_dimensions=consumed,tiles=[tiles[x] for x in consumed],command=cmd)
    try:
        with (_ws.resource(d/'out.log')).open('w') as f:r=heavy_run(cmd,cwd=d,stdout=f,stderr=subprocess.STDOUT,preexec_fn=limit,timeout=30)
        meta['pluto_rc']=r.returncode
        if not r.returncode:
            log=(_ws.resource(d/'out.log')).read_text();s=re.findall(r'^T\(S1\): (.*)$',log,re.M)
            pre=s[0][1:-1].split(', ')
            bm=re.search(r'Outermost tilable bands\n\((.*?)\)',log)
            indices=[int(x)-1 for x in re.findall(r't(\d+)',bm[1])] if bm else []
            meta.update(pre_tile_schedule=s[0],final_schedule=s[-1],actual_band=[pre[x] for x in indices],out_sha256=hashlib.sha256((_ws.resource(d/'out.c')).read_bytes()).hexdigest(),out_bytes=(_ws.resource(d/'out.c')).stat().st_size)
            if band is not None and meta['actual_band']!=band:raise ValueError('Pluto band changed')
    except subprocess.TimeoutExpired:meta['pluto_rc']='TIMEOUT_30S'
    meta['seconds']=round(time.monotonic()-start,3);meta_file.write_text(json.dumps(meta,indent=2)+'\n')
    return meta

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--pilot',action='store_true');args=ap.parse_args()
    allgroups=list(groups());probes={};rows=[]
    with ThreadPoolExecutor(2) as pool:
        fs={pool.submit(run,v,l,b,s,1,'probe'): (v,l,b,s) for v,l,b in allgroups for s in ('preserved','scheduled')}
        for f in as_completed(fs):
            m=f.result();rows.append(m);assert m['pluto_rc']==0,m;probes[fs[f]]=m['actual_band']
        jobs=[(v,l,b,s,u,profile,probes[v,l,b,s]) for v,l,b in allgroups for s in ('preserved','scheduled') for profile in ('channel','spatial','full') for u in ((1,3) if args.pilot else range(1,65 if b==64 else 33))]
        for i,f in enumerate(as_completed([pool.submit(run,*j) for j in jobs]),1):
            m=f.result();rows.append(m)
            if i%20==0 or args.pilot:print(i,len(jobs),m['variant'],m['name'],m['pluto_rc'],flush=True)
    (_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary')/('corrected_pilot.json' if args.pilot else 'pluto_grid.json'))).write_text(json.dumps(rows,indent=2)+'\n')
    print('COMPLETE',len(rows),flush=True)
if __name__=='__main__':main()

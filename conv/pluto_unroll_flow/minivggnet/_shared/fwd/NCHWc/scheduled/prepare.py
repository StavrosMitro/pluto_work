#!/usr/bin/env python3
"""Prepare scheduler/unroll NCHWc candidates, without accessing any FPGA.

Full ufactor=1..32, or 1..64 at B64. Tiling switches independently expose
kb, p, q and cc to Pluto unroll-and-jam. Exact grid and exclusions are saved.
At most two workers, each subprocess limited to 2 GiB. Resume by input hash.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/scheduled'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
import csv
import hashlib
import itertools
import json
from pathlib import Path
import re
import resource
from workspace_paths import subprocess
import time

import vectorize
HERE=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled')
PLUTO=_ws.resource(Path.home()/'pluto/polycc')
LAYERS={'conv1_2':dict(C=32,K=32,P=32,Q=32,blocks=(8,16,32),checksum='checksum -6895.0'),
        'conv2_2':dict(C=64,K=64,P=16,Q=16,blocks=(8,16,32,64),checksum='checksum -1477.0')}

def limit():resource.setrlimit(resource.RLIMIT_AS,(2<<30,2<<30))
def call(args,d,log,timeout=120):
    with (_ws.resource(d/log)).open('w') as f:
        try:return subprocess.run(list(map(str,args)),cwd=d,stdout=f,stderr=subprocess.STDOUT,timeout=timeout,preexec_fn=limit).returncode
        except subprocess.TimeoutExpired:return 'timeout'

def run(job):
    layer,b,u,axes,tiles=job
    group=f'{layer}_B{b}'
    name=f'{group}_a{axes or "none"}_u{u}'
    d=_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/pluto')/name);d.mkdir(parents=True,exist_ok=True)
    shape=LAYERS[layer]
    defs=[f'-D{k}={shape[k]}' for k in ('C','K','P','Q')]+['-DN=1',f'-DB={b}']
    command=[str(PLUTO),'input.c','--pet','--noparallel', '--nounrolljam' if u==1 else f'--ufactor={u}','--debug','-o','out.c']
    fingerprint=hashlib.sha256((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/conv_nchwc.c')).read_bytes()+json.dumps([defs,command,tiles]).encode()).hexdigest()
    meta=_ws.resource(d/'metadata.json')
    if meta.exists():
        prev=json.loads(meta.read_text())
        if prev.get('fingerprint')==fingerprint and prev.get('finished'):
            return prev
    res=dict(name=name,group=group,layer=layer,B=b,ufactor=u,axes=axes,tiles=tiles,fingerprint=fingerprint)
    began=time.monotonic()
    subprocess.run(['gcc','-E','-P',*defs,str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/conv_nchwc.c')),'-o',str(_ws.resource(d/'input.c'))],check=True)
    if tiles is not None:(_ws.resource(d/'tile.sizes')).write_text(''.join(f'{n}\n' for n in tiles))
    (_ws.resource(d/'command.json')).write_text(json.dumps(dict(preprocess=['gcc','-E','-P',*defs,str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/conv_nchwc.c')),'-o','input.c'],pluto=command),indent=2)+'\n')
    # Delete stale outputs before a changed input can be mistaken for success.
    (_ws.resource(d/'out.c')).unlink(missing_ok=True)
    res['pluto_rc']=call(command,d,'out.log')
    if res['pluto_rc']==0 and (_ws.resource(d/'out.c')).exists():
        text=(_ws.resource(d/'out.c')).read_text()
        schedules=re.findall(r'^T\(S1\): (.*)$',(_ws.resource(d/'out.log')).read_text(),re.M)
        res['schedule']=schedules[-1] if schedules else ''
        res['pre_tile_schedule']=schedules[0] if schedules else ''
        res['scalar_build_rc']=call(['gcc','-w','-O0','out.c','-o','scalar_check'],d,'scalar_build.log')
        if res['scalar_build_rc']==0:
            res['scalar_rc']=call([_ws.resource(d/'scalar_check')],d,'scalar_check.log',60)
            res['checksum_ok']=res['scalar_rc']==0 and (_ws.resource(d/'scalar_check.log')).read_text().strip()==shape['checksum']
            (_ws.resource(d/'scalar_check')).unlink(missing_ok=True)
        res['out_sha256']=hashlib.sha256(text.encode()).hexdigest()
    res.update(finished=True,seconds=round(time.monotonic()-began,3))
    meta.write_text(json.dumps(res,indent=2)+'\n')
    return res

def configs(baselines):
    exclusions=[]; jobs=[]
    for base in baselines:
        layer,b=base['layer'],base['B'];s=LAYERS[layer]
        dims=base['pre_tile_schedule'].strip('()').split(', ')
        expected={'kb','oj','oi','kk','cb','r','2r+s','cc','2cb+r','6cb+2r+s'}
        if not set(dims)<=expected:raise ValueError('Unexpected scheduler dimensions: '+str(dims))
        available={'p':('oj',s['P']),'q':('oi',s['Q']),'c':('cc',b)}
        if s['K']//b>1:available['k']=('kb',s['K']//b)
        for u in range(1,(64 if b==64 else 32)+1):
            seen=set()
            for mask in itertools.product((False,True),repeat=len(available)):
                enabled={axis for axis,on in zip(available,mask) if on and u<=available[axis][1]}
                effective=1
                for axis in enabled-{'c'}:effective*=u
                axes=''.join(sorted(enabled))
                # Full spatial/channel-block unrolls that would require more
                # than 31 simultaneous output vectors cannot fit even m1/ld.
                if effective>31:
                    exclusions.append(dict(group=base['group'],ufactor=u,axes=axes,reason='requested full-tile output block exceeds 31 accumulators',accumulators=effective))
                    continue
                mapping={'kk':b,'r':65,'2r+s':193,'2cb+r':65,'6cb+2r+s':193,'cb':1,'kb':1,'oj':1,'oi':1,'cc':1}
                for axis in enabled:mapping[available[axis][0]]=u
                tiles=tuple(mapping[x] for x in dims)
                if tiles in seen:continue
                seen.add(tiles);jobs.append((layer,b,u,axes,list(tiles)))
    exclusions=list({(r['group'],r['ufactor'],r['axes']):r for r in exclusions}.values())
    (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/grid_exclusions.json')).write_text(json.dumps(exclusions,indent=2)+'\n')
    return jobs

def generate(results):
    report=[];kept=[];tables={};seen={}
    for path in _ws.glob_paths(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/kernels'), '*/*.c'):
        if path.name=='table.c' or path.read_text().startswith('// GENERATED by scheduled/vectorize.py;'):
            path.unlink()
    for result in sorted(results,key=lambda r:r['name']):
        if not result.get('checksum_ok'):
            report.append(dict(run=result['name'],status='scalar_or_pluto_failed'));continue
        group=result['group'];d=_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/pluto')/result['name'])
        for m in (1,2,4,8):
            for mode in ('ld','db'):
                name=f'p_sched_{result["name"]}_m{m}_{mode}'
                row=dict(run=result['name'],group=group,kernel=name,lmul=m,mode=mode,ufactor=result['ufactor'],axes=result['axes'])
                try:source,details=vectorize.emit(_ws.resource(d/'out.c'),name,m,mode)
                except (vectorize.v.Unsupported,vectorize.v.NoFit) as e:
                    row.update(status=type(e).__name__,reason=str(e));report.append(row);continue
                # Exact emitted-code identity, ignoring function/provenance.
                body=source[source.index('void dse_'):].replace('dse_'+name,'dse_KERNEL',1)
                key=(group,m,mode,hashlib.sha256(body.encode()).hexdigest())
                if key in seen:
                    row.update(status='duplicate',duplicate_of=seen[key]);report.append(row);continue
                seen[key]=name
                kdir=_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/kernels')/group);kdir.mkdir(parents=True,exist_ok=True)
                (_ws.resource(kdir/(name+'.c'))).write_text(source)
                row.update(status='generated',**details,source_sha256=hashlib.sha256(source.encode()).hexdigest())
                report.append(row);kept.append(row);tables.setdefault(group,[]).append(row)
    for group,rows in tables.items():
        lines=['#include "../../dse.h"']+[f'void dse_{r["kernel"]}(void);' for r in rows]
        lines+=['const dse_kernel_t dse_kernels[] = {']
        lines += ['  {"%s",dse_%s,%d,0,0,%d},'%(r['kernel'],r['kernel'],r['lmul'],r['mode']=='db') for r in rows]
        lines+=['};',f'const int dse_num_kernels={len(rows)};']
        (_ws.resource(_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/kernels')/group)/'table.c')).write_text('\n'.join(lines)+'\n')
    (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/vectorization_report.json')).write_text(json.dumps(report,indent=2)+'\n')
    (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/manifest.json')).write_text(json.dumps(dict(fpga_run=False,manual_register_blocking=False,kernels=kept,groups={g:len(rs) for g,rs in tables.items()}),indent=2)+'\n')
    print('GENERATED',len(kept),'kernels', {g:len(rs) for g,rs in tables.items()},flush=True)

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--baseline-only',action='store_true')
    ap.add_argument('--generate-only',action='store_true')
    args=ap.parse_args()
    if args.generate_only:
        results=[json.loads(p.read_text()) for p in _ws.glob_paths(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/pluto'), '*/metadata.json')]
        return generate(results)
    initial=[(l,b,1,'baseline',None) for l,s in LAYERS.items() for b in s['blocks']]
    with ThreadPoolExecutor(2) as pool:baselines=list(pool.map(run,initial))
    if not all(r.get('checksum_ok') for r in baselines):raise RuntimeError('Baseline scalar validation failed')
    if args.baseline_only:return generate(baselines)
    jobs=configs(baselines)
    (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/grid.json')).write_text(json.dumps(jobs,indent=2)+'\n')
    print('GRID',len(jobs),'Pluto runs; ufactor 1..32 / B64 1..64',flush=True)
    results=list(baselines)
    with ThreadPoolExecutor(2) as pool:
        for i,future in enumerate(as_completed([pool.submit(run,j) for j in jobs]),1):
            r=future.result();results.append(r)
            print('PLUTO',i,'/',len(jobs),r['name'],'rc',r['pluto_rc'],'checksum',r.get('checksum_ok'),flush=True)
    (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/pluto_summary.json')).write_text(json.dumps(results,indent=2)+'\n')
    generate(results)

if __name__=='__main__':main()

#!/usr/bin/env python3
"""Generate fixed-schedule, batch-only Pluto tiles for dInput and dWeights.

Python selects the maximal TN under a declared logical working-set bound.
Pluto applies manual tile.sizes; its automatic tile-size heuristic is disabled.
All other original dimensions remain complete. No compiler changes.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/conv'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import concurrent.futures
import copy
import hashlib
import json
from workspace_paths import os
from pathlib import Path
import re
import resource
import shutil
import sys
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
sys.path.insert(0,str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary')))
from process import run
CACHE=2**21
LAYERS={'conv1_2':dict(C=32,K=32,P=32,Q=32),
        'conv2_2':dict(C=64,K=64,P=16,Q=16)}

def sha(p):return hashlib.sha256(_ws.resource(Path(p)).read_bytes()).hexdigest()
def save(p,v):_ws.resource(Path(p)).write_text(json.dumps(v,indent=2)+'\n')
def limit():resource.setrlimit(resource.RLIMIT_AS,(2<<30,2<<30))

def footprint(kind,layout,shape,tn):
    c,k,p,q=(shape[x] for x in ('C','K','P','Q'))
    if layout=='flat':
        t=p*(q+2)
        spatial_input=t+2*(q+2)+2
        spatial_output=t
    else:
        spatial_input=(p+2)*(q+2)
        spatial_output=p*q
    if kind=='di':
        parts=dict(I=tn*k*spatial_input*4,W=c*k*9*4,O=tn*c*spatial_output*4)
    else:
        parts=dict(I=tn*c*spatial_input*4,G=tn*k*spatial_output*4,O=k*c*9*4)
    return dict(**parts,total=sum(parts.values()))

def choose_batch(kind,layout,shape):
    choices=[n for n in range(1,shape['N']+1) if footprint(kind,layout,shape,n)['total']<=CACHE]
    if not choices:raise ValueError(f'One sample exceeds budget: {kind} {layout} {shape}')
    return max(choices)

def operation(command,directory,log,timeout=180):
    with (directory/log).open('w') as output:
        result=run(command,cwd=directory,stdout=output,stderr=-2,timeout=timeout,preexec_fn=limit)
    text=(directory/log).read_text()
    assert result.returncode==0,(command,result.returncode,text[-1200:])
    assert 'runtime error:' not in text,text[-1200:]
    return text

def generate(job):
    kind,layout,layer,n=job
    folder='dinput' if kind=='di' else 'dweights'
    policy='noskew' if kind=='di' else 'reduction' if layout!='nhwc' else 'output_stationary'
    baseline=_ws.resource(_ws.resource(ROOT/folder)/('tiled_scalar' if kind=='di' else 'batch_only'))
    baseline=_ws.resource(baseline/f'{layout}_{layer}_n{n}') if kind=='di' else _ws.resource(_ws.resource(baseline/policy)/f'{layout}_{layer}_n{n}')
    old=json.loads((_ws.resource(baseline/'metadata.json')).read_text())
    shape=old['shape'];tn=choose_batch(kind,layout,shape)
    out=_ws.resource(_ws.resource(ROOT/folder)/('tiled_scalar' if kind=='di' else 'batch_only'))
    out=_ws.resource(out/f'{layout}_{layer}_n{n}') if kind=='di' else _ws.resource(_ws.resource(out/policy)/f'{layout}_{layer}_n{n}');out.mkdir(parents=True,exist_ok=True)
    bands=copy.deepcopy(old.get('tile_bands',old.get('automatic_tile_bands')))
    assert len(bands)==1
    extents=dict(n=tn,c=shape['C'],k=shape['K'],h=shape['P'],w=shape['Q'],
                 t=shape['P']*(shape['Q']+2),r=3,s=3)
    sizes=[]
    for tile in bands[0]['tiles']:
        axis=tile['schedule_coordinate']
        if axis in extents:
            tile['size']=extents[axis];sizes.append(str(tile['size']))
        else:tile['size']=42
    command=[x for x in old['pluto_command'] if x!='--determine-tile-size']
    command[0]=str(_ws.resource(_workspace_root / 'toolchains/dinput/polycc'))
    assert '--identity' in command
    # Keep the already selected per-layout intra-tile policy, and verify it.
    raw=_ws.resource(_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/scalar')/f'{layout}_{layer}_n{n}')/'input.c') if kind=='di' else _ws.resource(baseline/'input.c')
    inputs=dict(input_sha256=sha(raw),generator_sha256=sha(__file__),
                compiler_sha256=sha(_ws.resource(_workspace_root / 'toolchains/dinput/pluto')))
    key=hashlib.sha256(json.dumps([inputs,command,sizes],sort_keys=True).encode()).hexdigest()
    record=_ws.resource(out/'metadata.json')
    if record.exists():
        previous=json.loads(record.read_text())
        if previous.get('key')==key and previous.get('complete') and all(sha(_ws.resource(out/p))==h for p,h in previous['artifacts'].items()):return previous
    if kind!='di' and raw!=_ws.resource(out/'input.c'):shutil.copyfile(raw,_ws.resource(out/'input.c'))
    if kind=='di':shutil.copyfile(raw,_ws.resource(out/'input.c'))
    (_ws.resource(out/'tile.sizes')).write_text('\n'.join(sizes)+'\n')
    log=operation(command,out,'pluto.log')
    schedules=re.findall(r'^T\(S1\): (.*)$',re.sub(r'\[CLooG\][^\n]*\n','',log),re.M)
    coords=schedules[-1].strip('()').split(', ')
    assert all(re.fullmatch(r'-?\d+|(?:n|c|k|r|s|h|w|t)(?:/\d+)?|zT\d+',c) for c in coords)
    vector_axis='t' if layout=='flat' else 'w' if layout=='nchw' else 'c'
    assert [c for c in coords if c in extents][-1]==vector_axis
    for c in coords:
        match=re.fullmatch(r'([nckrhwt s])/(\d+)',c)
        if match and match[1]!='n':assert int(match[2])>=extents[match[1]],c
    sampled=(layout,layer,n) in {('nchw','conv1_2',16),('nchw','conv2_2',32),
                               ('flat','conv1_2',64),('nhwc','conv2_2',64)}
    check=dict(result='not_sampled')
    if sampled:
        if 'compile_command' in old:compile_command=old['compile_command']
        else:
            defs=[f'-D{k}={v}' for k,v in dict(**shape,LAYOUT={'nchw':0,'nhwc':1,'flat':2}[layout]).items()]
            compile_command=['gcc','-O2','-std=c99','-fno-fast-math','-ffp-contract=off',
                '-fsanitize=undefined,bounds','-Wno-unknown-pragmas',*defs,
                '-I'+str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights')),'out.c',str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/check.c')),'-o','check']
        if kind=='di':
            checker=_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')/('scalar/flat/check_flat.c' if layout=='flat' else 'validation/check.c'))
            defs=[f'-D{k}={v}' for k,v in dict(**shape,NHWC=int(layout=='nhwc')).items()]
            compile_command=['gcc','-O2','-std=c99','-fno-fast-math','-ffp-contract=off','-Wno-unknown-pragmas',*defs,'out.c',str(checker),'-o','check']
        text=operation(compile_command,out,'compile.log')
        text=operation([str(_ws.resource(out/'check'))],out,'check.log')
        assert 'RESULT PASS' in text,text[-1200:]
        check=dict(result='PASS',log=text.strip())
    row=dict(key=key,kind=kind,name=f'{policy}_{layout}_{layer}_n{n}',mode='noskew',policy=policy,
             layout=layout,layer=layer,shape=shape,complete=True,cache_bytes=CACHE,
             element_bytes=4,batch_tile=tn,footprint=footprint(kind,layout,shape,tn),
             next_batch_footprint=footprint(kind,layout,shape,tn+1) if tn<n else None,
             tiling_policy='batch_only',size_selection='Python closed-form bound; manual tile.sizes applied by Pluto',
             tile_bands=bands,pre_tile_schedule=schedules[0],final_schedule=schedules[-1],
             pluto_command=command,check=check,baseline_metadata=str(_ws.resource(_ws.relative(baseline, ROOT)/'metadata.json')),
             provenance=inputs,output=str(_ws.relative(_ws.resource(out/'out.c'), ROOT)),fpga_run=False)
    if kind=='di':
        (_ws.resource(out/'input.c')).unlink()
        row['scalar_input']=str(_ws.relative(raw, ROOT))
    row['artifacts']={p.name:sha(p) for p in _ws.iterdir(out) if p.is_file() and p.name!='metadata.json'}
    save(record,row)
    print(kind,layout,layer,n,'TN',tn,'bound',row['footprint']['total'],'check',check['result'],flush=True)
    return row

def main():
    os.environ['UBSAN_OPTIONS']='halt_on_error=1:print_stacktrace=1'
    # NHWC dW (RSCK) is produced by dweights/produce_nhwc.py.
    jobs=[(kind,layout,layer,n) for kind in ('di','dw') for layout in ('nchw','flat','nhwc')
          for layer in LAYERS for n in (16,32,64) if (kind,layout)!=('dw','nhwc')]
    with concurrent.futures.ThreadPoolExecutor(2) as workers:rows=list(workers.map(generate,jobs))
    for kind,folder in [('di','dinput'),('dw','dweights')]:
        out=_ws.resource(_ws.resource(ROOT/folder)/('tiled_scalar' if kind=='di' else 'batch_only'));selected=[r for r in rows if r['kind']==kind]
        save(_ws.resource(out/'summary.json'),dict(complete=True,results=selected,scalar_sources=len(selected),
                                    sampled_native_checks=sum(r['check']['result']=='PASS' for r in selected),
                                    cache_bytes=CACHE,policy='batch_only',compiler_modified=False))
        lines=['# Batch-only Pluto scalar schedules','',
               'Batch size selected by a Python logical footprint formula; Pluto applies manual tile.sizes. '
               'All other dimensions are complete. No compiler modification or automatic Pluto size-selection claim.','',
               '| Layout | Layer | N | TN | Bound bytes | Sample |','|---|---|---:|---:|---:|---|']
        for r in selected:lines.append(f"| {r['layout']} | {r['layer']} | {r['shape']['N']} | {r['batch_tile']} | {r['footprint']['total']} | {r['check']['result']} |")
        if kind=='dw':lines+=['','NHWC (RSCK dW): stock Pluto, `output_stationary/nhwc_*`, every output checked; '
                             'see [../NHWC_PLUTO.md](../NHWC_PLUTO.md) (dweights/produce_nhwc.py).']
        (_ws.resource(out/'README.md')).write_text('\n'.join(lines)+'\n')
    print('COMPLETE',len(rows),'batch-only scalar schedules.',flush=True)

if __name__=='__main__':main()

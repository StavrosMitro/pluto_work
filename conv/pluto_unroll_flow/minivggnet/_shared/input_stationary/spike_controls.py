#!/usr/bin/env python3
"""Small matched-reduction-tile controls; never rewrite the accepted IS pool."""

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

import concurrent.futures, hashlib, json, shutil; from workspace_paths import subprocess
from pathlib import Path
import lower,spike
from pilot import ROOT,ROOTS,LAYERS,limit
from process import run
OUT=_ws.resource(_workspace_root / 'experiments/input_stationary/spike/matched_controls')
OUT.mkdir(exist_ok=True)
grid=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/pluto_grid.json')).read_text())

def generate(variant,profile,u):
    block=0 if variant=='nchw' else 16;c,p,_=LAYERS['conv1_2'];cb=c//(block or 1)
    entry=next(r for r in grid if r['variant']==variant and r['layer']=='conv1_2' and r['block']==block and r['profile']==profile and r['schedule']=='scheduled' and r['ufactor']==u)
    original=_ws.resource(_ws.resource(ROOTS[variant]/'grid')/entry['name']);name=f'{variant}_{profile}_full_reduction_u{u}'
    out=_ws.resource(OUT/name);out.mkdir(exist_ok=True)
    shutil.copy2(_ws.resource(original/'input.c'),_ws.resource(out/'input.c'))
    mapping=dict(zip(entry['consumed_tile_dimensions'],entry['tiles']))
    full={'c':c,'cb':cb,'r':3,'s':3,'2c+r':2*c+1,'6c+2r+s':6*c+1,
          '2cb+r':2*cb+1,'6cb+2r+s':6*cb+1,'2r+s':7}
    for dim in mapping:
        if dim in full:mapping[dim]=full[dim]
    (_ws.resource(out/'tile.sizes')).write_text(''.join(f'{mapping[d]}\n' for d in entry['consumed_tile_dimensions']))
    command=entry['command']
    with (_ws.resource(out/'pluto.log')).open('w') as f:run(command,cwd=out,stdout=f,stderr=subprocess.STDOUT,preexec_fn=limit,timeout=30,check=True)
    mode='ld' if variant=='nchw' else 'db';kernel='is_control_'+name+'_m1_'+mode
    source,metrics=lower.emit(_ws.resource(out/'out.c'),kernel,variant,1,mode,c,block)
    dest=_ws.resource(out/(kernel+'.c'));dest.write_text(source)
    complete=metrics.get('mac_statements_with_complete_output_retention',0)==metrics.get('mac_statements',0)
    stationarity='output-stationary convergence' if complete else 'contains input reuse across output loops' if metrics.get('input_hoists_across_output_loops') else 'partial-update schedule; no proven cross-loop input retention'
    row=dict(variant=variant,group=entry['group'],layer='conv1_2',block=block,kernel=kernel,lmul=1,mode=mode,profile=profile,ufactor=u,stationarity=stationarity,source=str(_ws.relative(dest, ROOT)),source_sha256=spike.digest(source.encode()),pluto_source=str(_ws.relative(_ws.resource(out/'out.c'), ROOT)),pluto_sha256=spike.digest((_ws.resource(out/'out.c')).read_bytes()),original_tiles=entry['tiles'],control_tiles=[mapping[d] for d in entry['consumed_tile_dimensions']],tile_dimensions=entry['consumed_tile_dimensions'],command=command,max_avl=p if variant=='nchw' else block,max_avl_is_upper_bound=True,**metrics)
    (_ws.resource(out/'metadata.json')).write_text(json.dumps(row,indent=2)+'\n')
    print('CONTROL',name,stationarity,flush=True);return row

jobs=[(v,profile,u) for v in ROOTS for profile,u in [('channel',2),('spatial',4)]]
with concurrent.futures.ThreadPoolExecutor(2) as pool:rows=list(pool.map(lambda j:generate(*j),jobs))
(_ws.resource(OUT/'manifest.json')).write_text(json.dumps(dict(diagnostic_only=True,changes_accepted_pool=False,kernels=rows),indent=2)+'\n')
rt=spike.runtime();results=[]
with concurrent.futures.ThreadPoolExecutor(2) as pool:
    futures=[pool.submit(spike.execute,[row],rt,vl,180) for row in rows for vl in (256,4096)]
    for future in concurrent.futures.as_completed(futures):
        r=future.result();assert r['complete'];results.append(r)
(_ws.resource(OUT/'summary.json')).write_text(json.dumps(dict(diagnostic_only=True,checks=sum(len(r['kernels']) for r in results),datasets=1,metric='retired_instructions',results=results),indent=2)+'\n')
print('COMPLETE',len(results),'matched-control checks',flush=True)

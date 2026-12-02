#!/usr/bin/env python3
"""Small authentic Pluto pilots; no board or Spike access."""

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
import hashlib, json, re, resource, time; from workspace_paths import subprocess
from pathlib import Path
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
LAYERS={'conv1_2':(32,32,-6895),'conv2_2':(64,16,-1477)}
ROOTS={'nchw':_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHW/input_stationary'),'nchwc_output':_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/input_stationary/output_vector'),'nchwc_input':_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/input_stationary/input_vector')}
def limit():resource.setrlimit(resource.RLIMIT_AS,(2<<30,2<<30))
def run(variant,layer,block,schedule,u):
 c,p,ref=LAYERS[layer];root=ROOTS[variant]
 group=layer+(f'_B{block}' if block else '')
 name=f'{group}_{schedule}_u{u}';d=_ws.resource(_ws.resource(root/'pluto')/name);d.mkdir(parents=True,exist_ok=True)
 defs=[f'-DC={c}',f'-DK={c}',f'-DP={p}',f'-DQ={p}',f'-DB={block or 1}','-DN=1']
 dims=['c','r','s','oj','oi','k'] if variant=='nchw' else (['cb'] if c//block>1 else [])+(['r','s','cc','oj','oi'] if variant=='nchwc_output' else ['r','s','oj','oi','cc'])+(['kb'] if c//block>1 else [])+['kk']
 tiles={'c':1,'r':3,'s':3,'oj':1,'oi':16 if variant=='nchw' else 1,'k':4,'cc':1 if variant=='nchwc_output' else block,'kb':2,'cb':1,'kk':block}
 (_ws.resource(d/'tile.sizes')).write_text(''.join(f'{tiles[x]}\n' for x in dims))
 cmd=[str(_ws.resource(Path.home()/'pluto/polycc')),'input.c','--pet','--noparallel',*(['--identity'] if schedule=='identity' else []),'--nounrolljam' if u==1 else f'--ufactor={u}','--debug','-o','out.c']
 pp=['gcc','-E','-P',*defs,str(_ws.resource(root/'conv.c')),'-o',str(_ws.resource(d/'input.c'))]
 start=time.monotonic();subprocess.run(pp,check=True)
 with (_ws.resource(d/'out.log')).open('w') as f:r=subprocess.run(cmd,cwd=d,stdout=f,stderr=subprocess.STDOUT,preexec_fn=limit,timeout=120)
 meta=dict(variant=variant,layer=layer,block=block,group=group,name=name,command=cmd,preprocess=pp,tiles=[tiles[x] for x in dims],dimensions=dims,pluto_rc=r.returncode,ufactor=u,schedule=schedule)
 if r.returncode==0:
  with (_ws.resource(d/'scalar_build.log')).open('w') as f:r=subprocess.run(['gcc','-O0','-w','out.c','-o','scalar_check'],cwd=d,stdout=f,stderr=subprocess.STDOUT,preexec_fn=limit,timeout=120)
  meta['scalar_build_rc']=r.returncode
  if r.returncode==0:
   r=subprocess.run([str(_ws.resource(d/'scalar_check'))],capture_output=True,text=True,preexec_fn=limit,timeout=60);(_ws.resource(d/'scalar_check.log')).write_text(r.stdout+r.stderr)
   meta['checksum_ok']=r.returncode==0 and r.stdout.strip()==f'checksum {ref}.0'
   (_ws.resource(d/'scalar_check')).unlink()
  log=(_ws.resource(d/'out.log')).read_text();s=re.findall(r'^T\(S1\): (.*)$',log,re.M)
  meta.update(pre_tile_schedule=s[0] if s else '',final_schedule=s[-1] if s else '',out_sha256=hashlib.sha256((_ws.resource(d/'out.c')).read_bytes()).hexdigest())
 meta['seconds']=round(time.monotonic()-start,3);(_ws.resource(d/'metadata.json')).write_text(json.dumps(meta,indent=2)+'\n')
 return meta
if __name__=='__main__':
 jobs=[(v,l,0 if v=='nchw' else b,s,u) for v in ROOTS for l,b in [('conv1_2',16),('conv2_2',64)] for s in ('identity','scheduled') for u in (1,3)]
 results=[]
 with ThreadPoolExecutor(2) as pool:
  for f in as_completed([pool.submit(run,*j) for j in jobs]):
   m=f.result();results.append(m);print(m['variant'],m['name'],'Pluto',m['pluto_rc'],'checksum',m.get('checksum_ok'),'pre',m.get('pre_tile_schedule'),flush=True)
 (_ws.resource(_workspace_root / 'experiments/input_stationary/pilot_summary.json')).write_text(json.dumps(results,indent=2)+'\n')
 assert all(m.get('checksum_ok') for m in results)

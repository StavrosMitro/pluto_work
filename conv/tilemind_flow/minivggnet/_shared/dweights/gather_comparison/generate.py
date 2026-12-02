#!/usr/bin/env python3
"""Matched direct-gather comparison: change cache schedule, preserve RVV factors.
Stock Pluto emits the full-extent baseline; no LLC feasibility is claimed.
"""
import hashlib,importlib.util,json,shutil,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[6];HERE=Path(__file__).resolve().parent
DIRECT=HERE.parent/'direct_gather';ORIGINAL=DIRECT/'fpga_single_sweep'
sys.path.insert(0,str(ROOT/'tools/tilemind'))
from flow import tile
from frontend import evaluate
spec=importlib.util.spec_from_file_location('gather_lowering',DIRECT/'unroll_gather.py');g=importlib.util.module_from_spec(spec);spec.loader.exec_module(g)
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 original=json.loads((ORIGINAL/'READY.json').read_text());byid={t['task_id']:t for t in original['tasks']}
 summary=json.loads((ORIGINAL/'board_runs/SUMMARY.json').read_text())['groups']
 matched=json.loads((ORIGINAL/'matched/task_plan.json').read_text())['runs']
 rows=[];proof=[]
 for layer in ['conv1_1','conv1_2','conv2_1','conv2_2']:
  base=ROOT/f'conv/patched_pluto_flow/minivggnet/{layer}/dWeights/NCHW/history';old=base/'direct_gather/n32_fp32';new=base/'direct_gather_untiled/n32_fp32';new.mkdir(parents=True,exist_ok=True)
  shutil.copytree(old/'reference',new/'reference',dirs_exist_ok=True)
  target=new/'flow';target.mkdir(exist_ok=True)
  model=json.loads((old/'lut_flow/tilemind/model.json').read_text())
  for info in model.get('inputs',{}).values():
   if not Path(info['path']).exists():
    relocated=Path(info['path'].replace('/implementations/im2col_gather/','/history/direct_gather/').replace('/implementations/','/history/'))
    assert relocated.exists() and sha(relocated)==info['sha256']
    info['path']=str(relocated)
  if (target/'pluto').exists() and not any((target/'pluto').iterdir()):(target/'pluto').rmdir()
  chosen={'tiles':[model['extents'][axis] for axis in model['band']]}
  full_bytes,_=evaluate(model,chosen['tiles'])
  resultfile=target/'result.json'
  if not resultfile.exists():
   result=tile(target/'pluto',model,chosen,Path.home()/'pluto/polycc',90)
   shape=json.loads((new/'reference/contract.json').read_text())
   result.update(source_contract_sha256=sha(new/'reference/contract.json'),tiles_original={'k':shape['K'],'n':shape['N'],'h':shape['H'],'w':shape['W'],'c':shape['C'],'r':3,'s':3},
    TN=shape['N'],cache_tiling=False,selection='All tile widths equal full extents; no TileMind capacity selection',logical_full_footprint_bytes=full_bytes,budget_bytes=model['budget_bytes'],fits_cache_model=full_bytes<=model['budget_bytes'])
   resultfile.write_text(json.dumps(result,indent=2)+'\n')
   (target/'original_tiled_model.json').write_text(json.dumps(model,indent=2)+'\n')
  full=g.read_schedule(target,new/'reference/contract.json');tiled=g.read_schedule(old/'lut_flow',old/'reference/contract.json')
  assert full['rows']==full['shape']['K'] and full['batch']==32
  for tag,vlen in [('L2_V1024',1024),('L4_V2048',2048),('L2_V4096',4096),('L4_V4096',4096),('L4_V512',512)]:
   if layer in ['conv1_2','conv2_2']:
    oldrow=next(r for r in matched if r['layer']==layer and r['bitstream']==tag and r['implementation']=='gather')
   else:
    group=next(r for r in summary if r['layer']==layer and r['bitstream']==tag);assert group['best_pass']
    oldrow=byid[group['best_pass']['task_id']]['row']
   m,r,s=(oldrow[x] for x in ['lmul','rows','strips'])
   assert g.Emitter(tiled,vlen,m,r,s).source(oldrow['entry'])==(ROOT/oldrow['source']).read_text(),'Tiled source no longer reproduces with shared emitter'
   name=f'v{vlen}_m{m}_uk{r}_uvd{s}_upq2_db_gather_untiled';entry=layer+'_dweights_'+name;folder=new/'kernels'/name;folder.mkdir(parents=True,exist_ok=True)
   rvv=g.Emitter(full,vlen,m,r,s).source(entry);host=g.Emitter(full,vlen,m,r,s,True).source(entry)
   for filename,text in [('rvv.c',rvv),('host.c',host)]:
    p=folder/filename
    if p.exists():assert p.read_text()==text
    else:p.write_text(text)
   row=dict(oldrow,implementation='direct_gather_untiled',name=name,entry=entry,source=str((folder/'rvv.c').relative_to(ROOT)),rvv_sha256=sha(folder/'rvv.c'),host_sha256=sha(folder/'host.c'),
    reference_tiled_source=oldrow['source'],reference_tiled_sha256=oldrow['rvv_sha256'],reference_tiled_entry=oldrow['entry'],scalar_sha256=full['scalar_sha256'],compiled=False,numerically_validated=False,
    full_extent_flow_sha256=sha(resultfile),cache_tiling=False,C=full['shape']['C'],K=full['shape']['K'],H=full['shape']['H'],W=full['shape']['W'],N=32,outputs=full['shape']['K']*full['shape']['C']*9)
   row.pop('task_id',None);row.pop('repeat',None)
   (folder/'metadata.json').write_text(json.dumps(row,indent=2)+'\n')
   tiledrow=dict(oldrow,implementation='direct_gather_tiled',cache_tiling=True,reference_tiled_source=oldrow['source'],reference_tiled_sha256=oldrow['rvv_sha256'],full_extent_flow_sha256=sha(resultfile))
   tiledrow.pop('task_id',None);tiledrow.pop('repeat',None)
   for rep in range(1,4):
    order=[tiledrow,row] if rep!=2 else [row,tiledrow]
    for candidate in order:rows.append(dict(candidate,task_id=len(rows),repeat=rep))
   proof.append(dict(layer=layer,bitstream=tag,vlen=vlen,lmul=m,rows=r,strips=s,tiled_source=oldrow['source'],tiled_source_sha256=oldrow['rvv_sha256'],untiled_source=row['source'],untiled_source_sha256=row['rvv_sha256'],same_emitter_verified=True))
 # Sort architecture order, preserving paired execution order per layer/repeat.
 tags=['L2_V1024','L4_V2048','L2_V4096','L4_V4096','L4_V512'];rows.sort(key=lambda r:tags.index(r['bitstream']))
 for i,row in enumerate(rows):row['task_id']=i
 (HERE/'fpga_single_sweep/task_plan.json').write_text(json.dumps({'runs':rows,'timeout_seconds':60,'pairing':'same R/S/LMUL/emitter and driver; three repetitions, alternating order','timing_scope':'dense-X padding plus direct gather dWeights; LUT setup outside timer'},indent=2)+'\n')
 (HERE/'shared_microkernel_proof.json').write_text(json.dumps(proof,indent=2)+'\n')
 print('GENERATED',len(rows),'paired run slots; same RVV factors, tiled versus full-extent gather')
if __name__=='__main__':main()

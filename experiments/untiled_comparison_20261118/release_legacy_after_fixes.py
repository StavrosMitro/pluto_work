"""Merge validated main/tail and singleton-view revisions, then release the queue."""
from pathlib import Path
import json,subprocess,time,sys
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
REMOTE='coroni:/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/untiled_comparison_20261118/'
state={'phase':'waiting_validation_manifests'}
def save():
 state['updated_unix']=time.time();p=HERE/'LEGACY_MERGE_STATUS.json';t=p.with_suffix('.tmp');t.write_text(json.dumps(state,indent=2)+'\n');t.replace(p)
def fetch(name,out):
 r=subprocess.run(['rsync','-az',REMOTE+name,str(HERE/out)],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 return json.loads((HERE/out).read_text()) if r.returncode==0 else None
try:
 while True:
  if (HERE/'STOP').exists():state['phase']='stopped';save();sys.exit(0)
  base=fetch('BUILT_LEGACY_FIXED_PLAN.json','BUILT_LEGACY_FIXED_BASE.json')
  views=fetch('BUILT_LEGACY_VIEWS_PLAN.json','BUILT_LEGACY_VIEWS_PLAN.json')
  gemm=fetch('BUILT_LEGACY_GEMM_PLAN.json','BUILT_LEGACY_GEMM_PLAN.json')
  if base is not None and views is not None and gemm is not None:break
  save();time.sleep(20)
 assert views['status']=='READY',views.get('failures')
 assert gemm['status']=='READY',gemm.get('failures')
 images={x['image_key']:x for x in base['images']+views['images']+gemm['images']}
 plans=json.loads((HERE/'LEGACY_FIXED_PLAN.json').read_text());missing=[]
 for row in plans:
  match=[i for i in images.values() if any(a['case']==row['case'] and a['vlen']==int(row['architecture'].split('_V')[1]) and a['source_sha256']==row['untiled_sha256'] for a in i['aliases'])]
  if not match:missing.append(dict(case=row['case'],architecture=row['architecture'],comparison_id=row['comparison_id']))
 assert not missing,missing
 # Old watcher consumed the intentionally incomplete base revision and exits.
 # Wait before replacing its local target with the merged READY manifest.
 while True:
  p=HERE/'LEGACY_STAGE_STATUS.json';old=json.loads(p.read_text()) if p.exists() else {}
  if old.get('phase') not in ('waiting_remote_validation',):break
  time.sleep(5)
 merged=dict(status='READY',images=list(images.values()),replaced_failures=base.get('failures',[]),merged_validation=True,required_fpga_tasks=80)
 target=HERE/'BUILT_LEGACY_FIXED_PLAN.json';tmp=target.with_suffix('.tmp');tmp.write_text(json.dumps(merged,indent=2)+'\n');tmp.replace(target)
 state.update(phase='staging_verified_images',images=len(images),runs=80);save()
 subprocess.run([sys.executable,'-u','-B',str(HERE/'run_legacy_when_ready.py'),'--local-built'],cwd=ROOT,check=True)
 state['phase']='finished';save()
except BaseException as e:state.update(phase='error',error=repr(e));save();raise

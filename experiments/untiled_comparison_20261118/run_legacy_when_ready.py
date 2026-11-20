"""Stage verified corrected legacy images, then release the already-running queue."""
from pathlib import Path
import json,subprocess,time,sys
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
REMOTE='coroni:/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/'
state={'phase':'waiting_remote_validation'}
def save():
 state['updated_unix']=time.time();p=HERE/'LEGACY_STAGE_STATUS.json';t=p.with_suffix('.tmp');t.write_text(json.dumps(state,indent=2)+'\n');t.replace(p)
def call(cmd):subprocess.run(list(map(str,cmd)),cwd=ROOT,check=True)
try:
 save();target=HERE/'BUILT_LEGACY_FIXED_PLAN.json'
 while True:
  if '--local-built' in sys.argv:
   assert json.loads(target.read_text())['status']=='READY'
   break
  if (HERE/'STOP').exists():state['phase']='stopped';save();sys.exit(0)
  r=subprocess.run(['rsync','-az',REMOTE+'experiments/untiled_comparison_20261118/BUILT_LEGACY_FIXED_PLAN.json',str(target)],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
  if r.returncode==0:
   built=json.loads(target.read_text())
   if built['status']!='READY':raise RuntimeError('Corrected legacy validation has failures: '+str(built.get('failures')))
   break
  if r.returncode not in (12,23,255):raise RuntimeError(r.stderr.decode())
  time.sleep(20)
 state['phase']='fetch_pinned_inputs';save()
 call([sys.executable,'-B',HERE/'stage_verified.py','LEGACY_FIXED_PLAN'])
 call(['rsync','-az','--files-from='+str(HERE/'fetch_LEGACY_FIXED_PLAN.txt'),REMOTE,str(ROOT)+'/'])
 call([sys.executable,'-B',HERE/'stage_verified.py','LEGACY_FIXED_PLAN','--link'])
 call([sys.executable,'-B',HERE/'make_ready.py','LEGACY_FIXED_PLAN','LEGACY_FIXED_PLAN.json'])
 ready=HERE/'READY_legacy_fixed_plan.json';r=json.loads(ready.read_text());assert r['runs']==80
 destination=HERE/'READY_legacy_plan.json';assert not destination.exists(),'Do not overwrite a consumed READY'
 ready.replace(destination)
 state.update(phase='released_to_fpga_queue',runs=r['runs']);save()
 # Preserve comparison records after the last worker has finalized all outputs.
 while True:
  q=json.loads((HERE/'QUEUE_STATUS.json').read_text())
  if q['phase'] in ('finished','error','stopped'):
   call([sys.executable,'-B',HERE/'report.py']);state['queue_outcome']=q['phase'];save();break
  time.sleep(20)
except BaseException as e:state.update(phase='error',error=repr(e));save();raise

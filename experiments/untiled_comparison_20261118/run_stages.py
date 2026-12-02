"""Sequential FPGA stages; direct process, no systemd, common worker owns lock."""
from pathlib import Path
import subprocess,json,time,sys
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
state={'phase':'waiting','stage':None}
def save():
 state['updated_unix']=time.time();p=HERE/'QUEUE_STATUS.json';tmp=p.with_suffix('.tmp');tmp.write_text(json.dumps(state,indent=2)+'\n');tmp.replace(p)
stages=[('DENSE_PLAN','dense_board'),('UPDATE_PLAN','update_board'),('LEGACY_PLAN','legacy_board')]
try:
 while True:
  s=HERE/'operators_board/status.json'
  if s.exists():
   status=json.loads(s.read_text())
   if status['phase']=='finished':break
   if status['phase'] in ('error','stopped'):raise RuntimeError('Operator worker needs attention')
  save();time.sleep(10)
 for name,folder in stages:
  state.update(phase='waiting_ready',stage=name);save();ready=HERE/('READY_'+name.lower()+'.json')
  while not ready.exists():
   if (HERE/'STOP').exists():state['phase']='stopped';save();sys.exit(0)
   time.sleep(10);save()
  state.update(phase='executing',stage=name);save()
  with (HERE/(folder+'.log')).open('a') as f:subprocess.run([sys.executable,'-u','-B',str(ROOT/'experiments/tilemind_flow/operators/fpga_register_sweep_20261117/worker.py'),'--ready',str(ready),'--out-dir',str(HERE/folder),'--execute'],stdout=f,stderr=subprocess.STDOUT,check=True)
  s=json.loads((HERE/folder/'status.json').read_text());assert s['phase']=='finished',s
 state['phase']='finished';save()
except BaseException as e:state.update(phase='error',error=repr(e));save();raise

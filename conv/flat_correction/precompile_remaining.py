from pathlib import Path
import json,subprocess,datetime,sys
B=Path(__file__).resolve().parent;Q=B/'precompile_queue'; plan=json.loads((Q/'plan.json').read_text()); ids=plan['precompile_ids']; server='/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project'; remote=server+'/conv/tilemind_prepared_20261113'; lock='/tmp/conv_singleton_compile.lock'
def save(**kw):
 kw['updated_utc']=datetime.datetime.now(datetime.timezone.utc).isoformat();p=Q/'status.tmp';p.write_text(json.dumps(kw,indent=2));p.replace(Q/'status.json')
try:
 for n,ident in enumerate(ids):
  if (Q/'STOP').exists():save(phase='stopped',completed=n,total=len(ids));sys.exit(0)
  save(phase='building',completed=n,total=len(ids),current_id=ident,batch=n//100+1,within_batch=n%100+1)
  command=f'cd {server} && flock {lock} /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/venv/bin/python conv/minivggnet/_shared/measurement_suite/prepare.py --out-dir conv/tilemind_prepared_20261113 --ara-root /home/smitropoulos/ara_alnet --fpga-runtime conv/tilemind_prepared_20261113/runtime --spike-runtime /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime --jobs 1 --stage images --ids {ident}'
  with (Q/'current_build.log').open('w') as f:subprocess.run(['ssh','-o','BatchMode=yes','coroni',command],stdout=f,stderr=subprocess.STDOUT,check=True,timeout=900)
  d=remote+f'/images/custom_{ident}/fpga'; clean='rm -f '+ ' '.join(d+'/'+x for x in ['study.elf','table.o','table.c','table.log','link.log','copy.log'])
  subprocess.run(['ssh','-o','BatchMode=yes','coroni',clean],check=True,timeout=60)
  save(phase='building',completed=n+1,total=len(ids),batch=n//100+1,within_batch=n%100+1,last_id=ident)
 save(phase='finished',completed=len(ids),total=len(ids));(Q/'DONE').write_text('finished\n')
except Exception as e:
 save(phase='error',completed=n,total=len(ids),current_id=ident,error=repr(e));raise

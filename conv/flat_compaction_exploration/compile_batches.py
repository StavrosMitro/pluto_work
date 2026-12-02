"""Compile outstanding singleton FPGA images without using the board."""
import csv,hashlib,json,os,pathlib,shutil,subprocess,sys,time
B=pathlib.Path(__file__).resolve().parent; Q=B/'single_sweep'; W=B/'compile_batches'; W.mkdir(exist_ok=True)
E=pathlib.Path('/home/stavros/pluto_work/experiments/tilemind_flow/tilemind/minivgg_double_buffer_20261112'); T=B/'four_v2048'; P=B.parent/'history/tilemind_prepared_20261113'
server='/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project'; remote=server+'/conv/tilemind_prepared_20261113'; archive='/home/smitropoulos/pluto_work_runs/singleton_batches_20261114'
rows=json.loads((Q/'task_plan.json').read_text())['run']; lookup={(r['bitstream'],r['case'],r['variant']):int(r['id']) for r in csv.DictReader((P/'runs.csv').open())}
def sha(p):
 h=hashlib.sha256()
 with p.open('rb') as f:
  for chunk in iter(lambda:f.read(1048576),b''):h.update(chunk)
 return h.hexdigest()
def ssh(cmd): return subprocess.check_output(['ssh','-o','BatchMode=yes','coroni',cmd],text=True)
def state(**kw):
 p=W/'status.json'; t=W/'status.tmp'; t.write_text(json.dumps(kw,indent=2)); t.replace(p)
def done(i):
 p=Q/f'g{i:04d}'/'board_run/status.json'
 try:return json.loads(p.read_text()).get('phase')=='finished'
 except (OSError,ValueError):return False
tasks=[(i,r) for i,r in enumerate(rows) if r['bitstream']!='L4_V512' and (not r['case'].endswith('_flat_fwd') or not done(i))]
ssh('mkdir -p '+archive)
for n,(i,r) in enumerate(tasks):
 if (W/'STOP').exists():state(phase='stopped',completed=n,total=len(tasks));sys.exit(0)
 state(phase='building',completed=n,total=len(tasks),batch=n//100+1,within_batch=n%100+1,index=i,bitstream=r['bitstream'],case=r['case'],variant=r['variant'])
 if r['case'].endswith('_flat_fwd'):
  d=W/'work'; d.mkdir(exist_ok=True); c=d/'case'; c.mkdir(exist_ok=True); layer=r['case'].split('_flat')[0]; h,C,K=(32,3,32) if layer=='conv1_1' else (16,32,64)
  (c/'common.h').write_text((T/'case/common.h').read_text().replace('#define FC_H 32',f'#define FC_H {h}').replace('#define FC_C 3',f'#define FC_C {C}').replace('#define FC_K 32',f'#define FC_K {K}'))
  data=(E/r['source']).read_bytes(); assert hashlib.sha256(data).hexdigest()==r['rvv_sha256']; (c/'kernel_0.c').write_bytes(data)
  (c/'separate.c').write_text('#include "common.h"\n#define O B\nextern unsigned active_kernel;\nconst unsigned kernel_count=1;\n#define kernel compute_0\n#include "kernel_0.c"\n#undef kernel\nvoid run_case(void){switch(active_kernel){case 0:compute_0();break;default:break;}compact_output();}\n')
  (d/'driver_four.c').write_text((T/'driver_four.c').read_text()); case=dict(operation='fwd',layer=layer,kernel='group',batch=32,h=h,channels=K,directory=str(c.relative_to(B)),bitstreams=[r['bitstream']],sources={p.name:sha(p) for p in c.iterdir()})
  (d/'selection.json').write_text(json.dumps({'cases':[case],'selections':[r]},indent=2))
  with (W/'current_build.log').open('w') as log: subprocess.run(['python3',str(B/'build.py'),'--target','fpga','--ara-root','/home/stavros/ara','--jobs','1','--methods','separate','--suite',str(d/'selection.json'),'--driver-source',str(d/'driver_four.c'),'--output-dir',str(d/'build')],stdout=log,stderr=subprocess.STDOUT,check=True)
  binary=d/'build/fwd'/layer/'group/separate/check.fpga.bin'; digest=sha(binary); dest=archive+f'/flat/g{i:04d}'; ssh('mkdir -p '+dest)
  subprocess.run(['rsync','-a',str(binary),'coroni:'+dest+'/study.bin'],check=True)
  assert ssh('sha256sum '+dest+'/study.bin').split()[0]==digest
  manifest={'index':i,'row':r,'binary_sha256':digest,'binary_bytes':binary.stat().st_size,'driver_sha256':sha(d/'driver_four.c'),'kind':'flat_single'}
  m=W/f'g{i:04d}.json';m.write_text(json.dumps(manifest,indent=2));subprocess.run(['rsync','-a',str(m),'coroni:'+dest+'/manifest.json'],check=True);m.unlink();shutil.rmtree(d)
 else:
  ident=lookup[(r['bitstream'],r['case'],r['variant'])]; dest=remote+f'/images/custom_{ident}/fpga'; command=f'cd {server} && /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/venv/bin/python conv/tilemind_flow/minivggnet/_shared/measurement_suite/prepare.py --out-dir conv/tilemind_prepared_20261113 --ara-root /home/smitropoulos/ara_alnet --fpga-runtime conv/tilemind_prepared_20261113/runtime --spike-runtime /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime --jobs 1 --stage images --ids {ident}'
  with (W/'current_build.log').open('w') as log:subprocess.run(['ssh','-o','BatchMode=yes','coroni',command],stdout=log,stderr=subprocess.STDOUT,check=True,timeout=900)
  manifest=json.loads(ssh('cat '+dest+'/manifest.json')); assert len(manifest['group']['rows'])==1 and manifest['group']['rows'][0]['rvv_sha256']==r['rvv_sha256']; assert ssh('sha256sum '+dest+'/study.bin').split()[0]==manifest['binary_sha256']
  # Delete only disposable files generated in this exact image directory. Preserve binary and manifest.
  ssh('rm -f '+dest+'/study.elf '+dest+'/study.bin.gz '+dest+'/table.o '+dest+'/table.c '+dest+'/table.log '+dest+'/link.log '+dest+'/copy.log')
 state(phase='building',completed=n+1,total=len(tasks),batch=n//100+1,within_batch=n%100+1,last_index=i)
state(phase='finished',completed=len(tasks),total=len(tasks))

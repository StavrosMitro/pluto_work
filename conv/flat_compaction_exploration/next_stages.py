"""Consume prepared suite drivers and remote single-ID builds after Flat Forward."""
from pathlib import Path
import json,csv,subprocess,hashlib,gzip,os,shutil,datetime,time,fcntl
B=Path(__file__).resolve().parent;ROOT=B.parent;Q=B/'next_stages';Q.mkdir(exist_ok=True)
PREP=ROOT/'history/tilemind_prepared_20261113'
previous=json.loads((B/'single_sweep/status.json').read_text())
assert previous.get('phase')=='flat_forward_finished_other_contracts_pending', 'Flat Forward has not completed; inspect its runner before starting next stages'
lookup={(r['bitstream'],r['case'],r['variant']):r for r in csv.DictReader((PREP/'runs.csv').open())}
tasks=[r for r in json.loads((B/'single_sweep/task_plan.json').read_text())['run'] if not r['case'].endswith('_flat_fwd') and r['bitstream']!='L4_V512']
precompile_dir=B/'precompile_queue'
precompile_plan=json.loads((precompile_dir/'plan.json').read_text()) if (precompile_dir/'plan.json').exists() else None
precompile_ids=set(precompile_plan['precompile_ids']) if precompile_plan else set()
state={'phase':'running','total':len(tasks),'completed':0,'protocol':'single kernel; same PL within bitstream; 8s; LMUL 1 timeout: reprogram and skip; other timeouts: fresh PL then one retry'}
def save():
 state['updated_utc']=datetime.datetime.now(datetime.timezone.utc).isoformat();(Q/'status.json').write_text(json.dumps(state,indent=2))
def call(args,log,**kw):
 with log.open('w') as f:subprocess.run(args,stdout=f,stderr=subprocess.STDOUT,check=True,**kw)
server='/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project';remote=server+'/conv/tilemind_prepared_20261113'
last=None
save()
for ix,r in enumerate(tasks):
 if (Q/'STOP').exists():state['phase']='stopped';save();break
 row=lookup[(r['bitstream'],r['case'],r['variant'])];ident=int(row['id']);d=Q/f'id{ident:04d}';d.mkdir(exist_ok=True)
 final=d/'FINAL.json'
 if final.exists():state['completed']+=1;continue
 state.update(current_id=ident,bitstream=r['bitstream'],case=r['case'],variant=r['variant'],phase='building_remote');save()
 if ident in precompile_ids:
  while not (precompile_dir/'DONE').exists():
   state['phase']='waiting_for_precompilation';save()
   if (Q/'STOP').exists():state['phase']='stopped';save();raise SystemExit(0)
   try: compilation=json.loads((precompile_dir/'status.json').read_text())
   except (FileNotFoundError,ValueError):compilation={}
   if compilation.get('phase') in ('error','stopped'):raise RuntimeError('Precompilation did not finish: '+str(compilation))
   time.sleep(5)
  state['phase']='fetching_precompiled';save()
 else:
  command=f'cd {server} && flock /tmp/conv_singleton_compile.lock /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/venv/bin/python conv/tilemind_flow/minivggnet/_shared/measurement_suite/prepare.py --out-dir conv/tilemind_prepared_20261113 --ara-root /home/smitropoulos/ara_alnet --fpga-runtime conv/tilemind_prepared_20261113/runtime --spike-runtime /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime --jobs 1 --stage images --ids {ident}'
  call(['ssh','-o','BatchMode=yes','coroni',command],d/'remote_build.log',timeout=600)
 image=remote+f'/images/custom_{ident}/fpga/'
 call(['rsync','-az','coroni:'+image+'manifest.json','coroni:'+image+'study.bin.gz',str(d)+'/'],d/'fetch.log',timeout=180)
 m=json.loads((d/'manifest.json').read_text());assert len(m['group']['rows'])==1
 compressed=d/'study.bin.gz'
 with gzip.open(compressed,'rb') as f,(d/'study.bin').open('wb') as out:shutil.copyfileobj(f,out)
 (d/'source_rows.json').write_text(json.dumps([r],indent=2))
 template=(B/'four_v2048/run.py').read_text().replace('BASE=Path(__file__).resolve().parent.parent',repr('BASE_DUMMY'))
 template=template.replace(repr('BASE_DUMMY'),"BASE=Path('/home/stavros/pluto_work/conv/flat_compaction_exploration')")
 template=template.replace('build/fwd/conv1_1/four_v2048/separate/check.fpga.bin','study.bin').replace('L4_V2048',r['bitstream']).replace('four2048_conv1_1','next_single_staging').replace("'kernel_count':4","'kernel_count':1").replace('len(values)==4','len(values)==1').replace("{'0','1','2','3'}","{'0'}")
 # User requested no binary hash comparisons during transfer and loading.
 template=template.replace("r=step(f'/tmp/conv_memread 0x4E000000 {len(data)} > /tmp/four2048.tar.gz; md5sum /tmp/four2048.tar.gz',60);assert md5(OUT/'package.tar.gz') in r", "step(f'/tmp/conv_memread 0x4E000000 {len(data)} > /tmp/four2048.tar.gz',60)")
 template=template.replace(" assert md5(binary) in step(f'md5sum {remote}/study.bin')\n", "")
 template=template.replace(" assert md5(binary) in step('( '+'; '.join(reads)+' ) | md5sum',90)\n", "")
 line=" call(['bash',BASE/'board_helper.sh','program','"+r['bitstream']+"'],'program.log')"
 assert line in template;template=template.replace(line," if __import__('os').environ.get('PROGRAM_PL')=='1':"+line.lstrip())
 template=template.replace("'old_driver':str(BASE/'driver.c')","'prepared_driver':"+repr(str((lambda l,y,p:ROOT/'minivggnet'/l/{'fwd':'fwd','dinput':'dInput','dweights':'dWeights'}[p]/y.upper()/'harness'/'driver.c')(*r['case'].rsplit('_',2)))))
 (d/'run.py').write_text(template);state['phase']='executing';save()
 for attempt in range(2):
  env=dict(os.environ,PROGRAM_PL='1' if attempt or last!=r['bitstream'] else '0')
  call(['python3',str(d/'run.py')],d/f'attempt{attempt+1}.log',env=env,timeout=600)
  last=r['bitstream'];outcome=json.loads((d/'board_run/status.json').read_text())
  if outcome.get('result')!='TIMEOUT':break
  if int(r['lmul'])==1:
   shutil.copytree(d/'board_run',d/'before_reprogram',dirs_exist_ok=True)
   state['phase']='reprogram_after_lmul1_timeout';save()
   with (Path('/home/stavros/pluto_work/results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock')).open('a') as controller:
    fcntl.flock(controller,fcntl.LOCK_EX|fcntl.LOCK_NB)
    call(['bash',B/'board_helper.sh','program',r['bitstream']],d/'timeout_reprogram.log',timeout=180)
   break
  if attempt==0:shutil.copytree(d/'board_run',d/'before_reprogram',dirs_exist_ok=True)
 final.write_text(json.dumps({'id':ident,'row':r,'attempts':attempt+1,'result':outcome.get('result'),'values':outcome.get('values',[]),'manifest':str(d/'manifest.json')},indent=2))
 # Raw image remains available on coroni; retain compact provenance/results locally.
 for f in [d/'study.bin',d/'study.bin.gz',d/'board_run/payload.bin',d/'board_run/package.tar.gz',d/'before_reprogram/payload.bin',d/'before_reprogram/package.tar.gz']:
  if f.exists():f.unlink()
 state['completed']+=1;save()
else:state['phase']='finished';save()

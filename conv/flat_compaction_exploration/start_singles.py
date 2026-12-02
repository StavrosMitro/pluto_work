import json,pathlib,subprocess,hashlib,time
B=pathlib.Path(__file__).resolve().parent
E=pathlib.Path('/home/stavros/pluto_work/experiments/tilemind_flow/tilemind/minivgg_double_buffer_20261112')
T=B/'four_v2048'; Q=B/'single_sweep';Q.mkdir(exist_ok=True)
rows=json.loads((B/'single_sweep/task_plan.json').read_text())['run']
groups=[[r] for r in rows]
(Q/'plan.json').write_text(json.dumps(groups,indent=2))
last_bitstream=None
status={'total_runs':sum(len(g) for g in groups),'total_groups':len(groups),'completed':0,'pending_other_contracts':True}
def save(): (Q/'status.json').write_text(json.dumps(status,indent=2))
save()
for ix,rr in enumerate(groups):
 if (Q/'STOP').exists():break
 if rr[0]['bitstream']=='L4_V512':continue
 # Reuse only the verified Flat Forward memory contract. Other contracts stay pending.
 if not rr[0]['case'].endswith('_flat_fwd'):continue
 d=Q/f'g{ix:04d}';d.mkdir(exist_ok=True)
 if (d/'board_run/status.json').exists() and json.loads((d/'board_run/status.json').read_text()).get('phase')=='finished':
  previous=json.loads((d/'source_rows.json').read_text());assert previous==rr, 'Group mapping changed'
  status['completed']+=len(rr);continue
 status.update(phase='building',group=ix,bitstream=rr[0]['bitstream'],case=rr[0]['case']);save()
 c=d/'case';c.mkdir(exist_ok=True)
 layer=rr[0]['case'].split('_flat')[0];h,C,K=(32,3,32) if layer=='conv1_1' else (16,32,64)
 header=(T/'case/common.h').read_text().replace('#define FC_H 32',f'#define FC_H {h}').replace('#define FC_C 3',f'#define FC_C {C}').replace('#define FC_K 32',f'#define FC_K {K}')
 (c/'common.h').write_text(header)
 wrapper='#include "common.h"\n#define O B\nextern unsigned active_kernel;\nconst unsigned kernel_count='+str(len(rr))+';\n'
 for j,r in enumerate(rr):
  data=(E/r['source']).read_bytes();assert hashlib.sha256(data).hexdigest()==r['rvv_sha256'];(c/f'kernel_{j}.c').write_bytes(data)
  wrapper+=f'#define kernel compute_{j}\n#include "kernel_{j}.c"\n#undef kernel\n'
 wrapper+='void run_case(void){switch(active_kernel){\n'+''.join(f'case {j}:compute_{j}();break;\n' for j in range(len(rr)))+'default:break;}compact_output();}\n'
 (c/'separate.c').write_text(wrapper);(d/'driver_four.c').write_text((T/'driver_four.c').read_text());(d/'source_rows.json').write_text(json.dumps(rr,indent=2))
 case=dict(operation='fwd',layer=layer,kernel='group',batch=32,h=h,channels=K,directory=str(c.relative_to(B)),bitstreams=[rr[0]['bitstream']],sources={p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in c.iterdir()})
 (d/'selection.json').write_text(json.dumps({'cases':[case],'selections':rr},indent=2))
 with (d/'build.log').open('w') as f:
  subprocess.run(['python3',str(B/'build.py'),'--target','fpga','--ara-root','/home/stavros/ara','--jobs','1','--methods','separate','--suite',str(d/'selection.json'),'--driver-source',str(d/'driver_four.c'),'--output-dir',str(d/'build')],stdout=f,stderr=subprocess.STDOUT,check=True)
 runner=(T/'run.py').read_text().replace('k4_app_poll.sh 8','k4_app_poll.sh '+'8').replace("BASE=Path(__file__).resolve().parent.parent","BASE=Path('/home/stavros/pluto_work/conv/flat_compaction_exploration')").replace('build/fwd/conv1_1/four_v2048/separate/check.fpga.bin',f'build/fwd/{layer}/group/separate/check.fpga.bin').replace('L4_V2048',rr[0]['bitstream']).replace('four2048_conv1_1',f'groups_g{ix:04d}').replace("'kernel_count':4",f"'kernel_count':{len(rr)}").replace('len(values)==4',f'len(values)=={len(rr)}').replace("{'0','1','2','3'}",repr(set(map(str,range(len(rr))))))
 (d/'run.py').write_text(runner)
 program_line=" call(['bash',BASE/'board_helper.sh','program','L4_V2048'],'program.log')".replace('L4_V2048',rr[0]['bitstream'])
 runner=runner.replace(program_line," if __import__('os').environ.get('PROGRAM_PL')=='1':"+program_line.lstrip())
 (d/'run.py').write_text(runner)
 status['phase']='running';save()
 import os
 env=dict(os.environ,PROGRAM_PL='1' if last_bitstream!=rr[0]['bitstream'] else '0')
 with (d/'run.log').open('w') as f:subprocess.run(['python3',str(d/'run.py')],stdout=f,stderr=subprocess.STDOUT,check=True,env=env)
 last_bitstream=rr[0]['bitstream']
 outcome=json.loads((d/'board_run/status.json').read_text())
 if outcome.get('result')=='TIMEOUT':
  import shutil
  shutil.copytree(d/'board_run',d/'before_reprogram',dirs_exist_ok=True)
  with (d/'retry.log').open('w') as f:subprocess.run(['python3',str(d/'run.py')],stdout=f,stderr=subprocess.STDOUT,check=True,env=dict(os.environ,PROGRAM_PL='1'))
  outcome=json.loads((d/'board_run/status.json').read_text())
  (d/'RETRY_RESULT.json').write_text(json.dumps({'first':'TIMEOUT','after_fresh_pl':outcome.get('result')},indent=2))
 status['completed']+=len(rr);save()
status['phase']='flat_forward_finished_other_contracts_pending';save()

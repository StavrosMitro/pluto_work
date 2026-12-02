#!/usr/bin/env python3
import sys,json,csv,re,hashlib,subprocess,fcntl,os,time,uuid
from pathlib import Path
from datetime import datetime
ROOT=Path('/home/stavros/pluto_work');BASE=Path(__file__).resolve().parent;OLD=BASE/'split_p2_measurements/board_runs';OUT=BASE/'split_p2_measurements/retry_incomplete'
sys.path.insert(0,str(ROOT/'tools/fpga'))
from probe_flat import board_step
state=dict(phase='starting',pid=os.getpid(),attempts=[],measurements=[])
def save():
 state['updated']=datetime.now().astimezone().isoformat();tmp=OUT/'status.tmp';tmp.write_text(json.dumps(state,indent=2));tmp.replace(OUT/'status.json')
 if state['measurements']:
  with (OUT/'measurements.csv').open('w') as f:
   w=csv.DictWriter(f,fieldnames=list(state['measurements'][0]));w.writeheader();w.writerows(state['measurements'])
def mark(token):return "printf '\\n%s%s\\n' '"+token[:len(token)//2]+"' '"+token[len(token)//2:]+"'"
def step(cmd,timeout=30):
 token='RETRY_DONE_'+uuid.uuid4().hex;cmd+='; '+mark(token)
 assert len(cmd)<500,len(cmd)
 return board_step(cmd,token,timeout)
def call(args,name,timeout=120):
 with (OUT/name).open('w') as f:subprocess.run(list(map(str,args)),stdout=f,stderr=subprocess.STDOUT,check=True,timeout=timeout)
def main():
 OUT.mkdir(exist_ok=True);lock=(ROOT/'results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
 original=json.loads((OLD/'status.json').read_text());assert original['phase']=='finished'
 selected=[r for r in original['attempts'] if r['result']=='FAIL'];assert [r['run'] for r in selected]==[13,14,21,23,24,29,30]
 plan=json.loads((OLD/'ordered_plan.json').read_text());files={r['binary']:f'case_{i:02d}.bin' for i,r in enumerate({r['binary']:r for r in plan}.values())};remote='/mnt/sd/conv/flat_split_p2_20261112'
 (OUT/'selection.json').write_text(json.dumps(selected,indent=2));save()
 call([sys.executable,BASE/'ensure_xilinx_servers.py'],'servers.log',90)
 call(['bash',BASE/'board_helper.sh','console'],'console.log',30)
 step('echo 1 > /sys/class/gpio/gpio412/value; stty -echo; echo READY')
 for r in selected:
  n=r['run'];state.update(phase='running',current_run=n,current=r);save()
  assert hashlib.sha256((BASE/r['binary']).read_bytes()).hexdigest()==r['binary_sha256']
  call(['bash',BASE/'board_helper.sh','program',r['bitstream']],f'{n:02d}_program.log')
  name=files[r['binary']];digest=hashlib.md5((BASE/r['binary']).read_bytes()).hexdigest()
  assert digest in step(f'md5sum {remote}/{name}')
  response=step(f'echo 1 > /sys/class/gpio/gpio412/value; sh {remote}/prep.sh {remote}/{name} > /tmp/retry_prep 2>&1; grep -E "LOAD_EXIT|K4_APP_PREP_DONE|FATAL" /tmp/retry_prep; echo RESET=$(cat /sys/class/gpio/gpio412/value)',90)
  assert 'LOAD_EXIT=0 ' in response and 'K4_APP_PREP_DONE' in response and '\nRESET=1\n' in response
  step('devmem 0x50000050 32 0')
  path=f'/mnt/sd/conv/results/p2_retry_{n:02d}.txt'
  response=step(f'sh /mnt/sd/k4_app_poll.sh 20; echo 1 > /sys/class/gpio/gpio412/value; /mnt/sd/conv/condump > {path}; sync',60)
  (OUT/f'{n:02d}_board.log').write_text(response)
  assert 'POLL_DONE' in response,'No confirmed polling completion'
  begin='B_'+uuid.uuid4().hex;end='E_'+uuid.uuid4().hex
  fetched=step(mark(begin)+f'; cat {path}; '+mark(end)+f'; md5sum {path}',40)
  raw=re.search(r'^'+begin+r'\n(.*?)^'+end+r'\n',fetched,re.M|re.S)[1]
  # printf emits a leading newline before END; that separator is not file data.
  assert raw.endswith('\n');raw=raw[:-1]
  expected=re.search(r'^([0-9a-f]{32})  '+re.escape(path)+r'$',fetched,re.M)[1]
  assert hashlib.md5(raw.encode()).hexdigest()==expected,'Result MD5 mismatch'
  (OUT/f'{n:02d}_result.txt').write_text(raw)
  values=re.findall(r'^RESULT data=(\d+) total=(\d+) outputs=(\d+) bad=(\d+)$',raw,re.M)
  if re.search(r'^trap_flag 0x7[aA]7[aA]7[aA]7[aA]$',raw,re.M):status='TRAP'
  elif 'still running/hung' in response:status='TIMEOUT'
  elif 'CHECK FAIL' in raw or any(int(v[3]) for v in values):status='NUMERICAL_FAIL'
  elif 'CHECK PASS' in raw and len(values)==r['datasets'] and re.search(r'^sentinel 0x0+$',raw,re.M):status='PASS'
  else:status='INCOMPLETE'
  record=dict(r);record.update(result=status,result_sha256=hashlib.sha256(raw.encode()).hexdigest(),poll_completion_verified=True)
  state['attempts'].append(record)
  for dataset,cycles,outputs,bad in values:state['measurements'].append(dict(run=n,bitstream=r['bitstream'],operation=r['operation'],layer=r['layer'],kernel=r['kernel'],mode=r['mode'],dataset=int(dataset),cycles=int(cycles),outputs=int(outputs),bad=int(bad),result='PASS' if int(bad)==0 else 'FAIL'))
  save();print('RETRY',n,status,'datasets',len(values),flush=True)
 state['phase']='finished';save()
if __name__=='__main__':
 try:main()
 except BaseException as e:state.update(phase='error',error=repr(e));save();raise

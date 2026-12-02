#!/usr/bin/env python3
import csv,json,hashlib,subprocess,sys,time,tarfile,fcntl,os,re
from pathlib import Path
from datetime import datetime
ROOT=Path('/home/stavros/pluto_work');HERE=Path(__file__).resolve().parent;OUT=HERE/'board_runs_p2';TOOLS=ROOT/'tools/fpga'
sys.path.insert(0,str(TOOLS))
from deploy_uart_jtag import step,XSDB,BASE
state={'phase':'starting','attempts':[],'measurements':[],'pid':os.getpid()}
def save():
 state['updated']=datetime.now().astimezone().isoformat();p=OUT/'status.tmp';p.write_text(json.dumps(state,indent=2)+'\n');p.replace(OUT/'status.json')
 if state['measurements']:
  with (OUT/'measurements.csv').open('w') as f:
   w=csv.DictWriter(f,fieldnames=list(state['measurements'][0]));w.writeheader();w.writerows(state['measurements'])
def call(args,name,timeout=180):
 with (OUT/name).open('w') as f:subprocess.run(list(map(str,args)),stdout=f,stderr=subprocess.STDOUT,check=True,timeout=timeout)
def md5(p):return hashlib.md5(p.read_bytes()).hexdigest()
def main():
 OUT.mkdir(exist_ok=True)
 lock=(ROOT/'results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
 plan=json.loads((HERE/'run_plan.json').read_text());assert len(plan)==32
 order=['L4_V512','L2_V1024','L4_V2048','L2_V4096']
 plan.sort(key=lambda r:(order.index(r['bitstream']),['fwd','dinput'].index(r['operation']),r['layer'],['separate','split'].index(r['method'])))
 for r in plan:assert hashlib.sha256((HERE/r['binary']).read_bytes()).hexdigest()==r['binary_sha256'] and r['datasets']==2
 previous=OUT/'ordered_plan.json'
 if previous.exists():
  keys=('bitstream','operation','layer','kernel','method','binary_sha256','datasets')
  assert [[r[k] for k in keys] for r in json.loads(previous.read_text())]==[[r[k] for k in keys] for r in plan], 'Cached results belong to different binaries; use a fresh output directory'
 previous.write_text(json.dumps(plan,indent=2))
 files={r['binary']:f'case_{i:02d}.bin' for i,r in enumerate({r['binary']:r for r in plan}.values())}
 remote='/mnt/sd/conv/flat_correction_20261112_p2'
 if '--deployed' not in sys.argv:
  state['phase']='deploying';save()
  call([sys.executable,HERE/'ensure_xilinx_servers.py'],'servers.log',90)
  call(['bash',HERE/'board_helper.sh','console'],'console.log',30)
  reply=step('echo 1 > /sys/class/gpio/gpio412/value; mkdir -p /mnt/sd; mountpoint -q /mnt/sd || mount -t vfat /dev/mmcblk0p1 /mnt/sd; cat /proc/iomem')
  for a,b in re.findall(r'^([0-9a-f]+)-([0-9a-f]+) : System RAM$',reply,re.M):assert not(int(a,16)<0x4f000000 and int(b,16)>=BASE)
  helper=ROOT/'experiments/fpga/memread'
  if md5(helper)+'  /tmp/conv_memread' not in step('md5sum /tmp/conv_memread 2>/dev/null'):
   step(': > /tmp/conv_memread');data=helper.read_bytes()
   for i in range(0,len(data),40):step("printf '"+''.join('\\\\%03o'%b for b in data[i:i+40])+"' >> /tmp/conv_memread")
   assert md5(helper)+'  /tmp/conv_memread' in step('md5sum /tmp/conv_memread');step('chmod 700 /tmp/conv_memread')
  original=step('echo PREP_BEGIN; cat /mnt/sd/k4_app_prep.sh; echo PREP_END');prep=re.search(r'^PREP_BEGIN\n(.*?)^PREP_END$',original,re.M|re.S)[1]
  assert prep.count('/mnt/sd/load "$BIN"')==1
  remote='/mnt/sd/conv/flat_correction_20261112_p2'
  (OUT/'prep.sh').write_text(prep.replace('/mnt/sd/load "$BIN"',f'sh {remote}/load_aligned.sh "$BIN"'))
  with tarfile.open(OUT/'package.tar.gz','w:gz') as tar:
   for src,name in files.items():tar.add(HERE/src,arcname=name)
   tar.add(OUT/'prep.sh',arcname='prep.sh');tar.add(TOOLS/'load_aligned.sh',arcname='load_aligned.sh')
  data=(OUT/'package.tar.gz').read_bytes();assert len(data)<12<<20
  payload=OUT/'payload.bin';payload.write_bytes(data+bytes(-len(data)%4))
  tcl=OUT/'transfer.tcl';tcl.write_text(f'connect -url tcp:127.0.0.1:3121\nafter 500\ntargets -set -filter {{name =~ "PSU"}}\nmwr -force -bin -file {{{payload}}} 0x{BASE:X} {payload.stat().st_size//4}\ndisconnect\n')
  call([XSDB,'-no-ini',tcl],'transfer.log',240)
  reply=step(f'/tmp/conv_memread 0x{BASE:X} {len(data)} > /tmp/flat_correction.tar.gz; md5sum /tmp/flat_correction.tar.gz',60);assert md5(OUT/'package.tar.gz') in reply
  reply=step(f'mkdir -p {remote} /mnt/sd/conv/results; tar -xzf /tmp/flat_correction.tar.gz -C {remote}; echo EXTRACT=$?; sync',90);assert '\nEXTRACT=0\n' in reply
  for src,name in files.items():assert md5(HERE/src) in step(f'md5sum {remote}/{name}')
 if '--deployed' in sys.argv:
  for src,name in files.items():assert md5(HERE/src) in step(f'md5sum {remote}/{name}'), 'Deployed binary is not the current P2 build'
 force_program=True
 for i,r in enumerate(plan):
  if (OUT/'STOP').exists():state['phase']='paused';save();return
  state.update(phase='running',current_run=i+1,current=r);save()
  cached=OUT/f'{i+1:02d}_result.txt'
  if cached.exists():
   raw=cached.read_text();reply=(OUT/f'{i+1:02d}_board.log').read_text()
  else:
   if i%2==0 or force_program:call(['bash',HERE/'board_helper.sh','program',r['bitstream']],f'{i+1:02d}_program.log',120)
   force_program=False
   reply=step(f'echo 1 > /sys/class/gpio/gpio412/value; sh {remote}/prep.sh {remote}/{files[r["binary"]]} > /tmp/fc_prep 2>&1; grep -E "LOAD_EXIT|K4_APP_PREP_DONE|FATAL" /tmp/fc_prep; echo RESET=$(cat /sys/class/gpio/gpio412/value)',90)
   assert 'LOAD_EXIT=0 ' in reply and 'K4_APP_PREP_DONE' in reply and '\nRESET=1\n' in reply
   step('devmem 0x50000050 32 0')
   name=f'flatcorr_p2_{i+1:02d}';stem=r['bitstream']+'_'+name
   reply=step(f'sh /mnt/sd/k4_app_poll.sh 20; echo 1 > /sys/class/gpio/gpio412/value; /mnt/sd/conv/condump > /mnt/sd/conv/results/{stem}.txt; sync',50)
   (OUT/f'{i+1:02d}_board.log').write_text(reply)
   call([sys.executable,HERE/'fetch_results.py',r['bitstream'],name],f'{i+1:02d}_fetch.log',90)
   from workspace_paths import resource
   rawpath=resource(OUT/'fetched'/(stem+'.txt'))
   if not rawpath.exists():rawpath=ROOT/'results/conv/fpga'/(stem+'.txt')
   raw=rawpath.read_text();(OUT/f'{i+1:02d}_result.txt').write_text(raw)
  matches=re.findall(r'^RESULT data=(\d+) total=(\d+) outputs=(\d+) bad=(\d+)$',raw,re.M)
  status='TIMEOUT' if 'still running/hung' in reply else 'TRAP' if re.search(r'trap_flag 0x7[aA]7[aA]7[aA]7[aA]',raw) else 'PASS' if 'CHECK PASS' in raw else 'FAIL'
  state['attempts'].append(dict(run=i+1,**r,result=status,result_sha256=hashlib.sha256(raw.encode()).hexdigest()))
  for dataset,cycles,outputs,bad in matches:state['measurements'].append(dict(run=i+1,bitstream=r['bitstream'],operation=r['operation'],layer=r['layer'],kernel=r['kernel'],method=r['method'],dataset=int(dataset),cycles=int(cycles),outputs=int(outputs),bad=int(bad),result='PASS' if int(bad)==0 else 'FAIL'))
  save();print('RUN',i+1,status,'datasets',len(matches),flush=True)
  if status!='PASS':
   force_program=True
   continue
  assert len(matches)==2 and {x[0] for x in matches}=={'0','1'} and all(int(x[3])==0 for x in matches)
  # Ara may report vlenb=0; architecture provenance is the successful PL program log.
  reported=int(re.search(r'VLEN=(\d+)',raw)[1])
  assert reported in (0,int(r['bitstream'].split('_V')[1]))
  assert re.search(r'^sentinel 0x0+$',raw,re.M)
  assert f'method={r["method"]}' in raw and f'{r["operation"]}/{r["layer"]}/{r["kernel"]}' in raw
 state['phase']='finished';save()
if __name__=='__main__':
 try:main()
 except BaseException as e:state.update(phase='error',error=repr(e));save();raise

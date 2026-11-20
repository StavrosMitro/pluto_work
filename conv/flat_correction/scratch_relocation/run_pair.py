#!/usr/bin/env python3
import sys,json,hashlib,re,uuid,fcntl,tarfile,subprocess,os
from pathlib import Path
from datetime import datetime
P=Path(__file__).resolve().parent;BASE=P.parent;ROOT=BASE.parent.parent;OUT=P/'board_run'
sys.path.insert(0,str(BASE))
import retry_split_incomplete as helper
helper.OUT=OUT
helper.mark=lambda token: "echo; echo \""+token[:len(token)//2]+"\"\""+token[len(token)//2:]+"\""
step=helper.step;call=helper.call;mark=helper.mark
state=dict(phase='starting',pid=os.getpid(),attempts=[])
def save():
 state['updated']=datetime.now().astimezone().isoformat();tmp=OUT/'status.tmp';tmp.write_text(json.dumps(state,indent=2));tmp.replace(OUT/'status.json')
def md5(p):return hashlib.md5(p.read_bytes()).hexdigest()
def fetch(remote):
 begin='BEGIN_'+uuid.uuid4().hex;end='END_'+uuid.uuid4().hex
 data=step(mark(begin)+f'; cat {remote}; '+mark(end)+f'; md5sum {remote}',40)
 raw=re.search(r'^'+begin+r'\n(.*?)^'+end+r'\n',data,re.M|re.S)[1][:-1]
 expected=re.search(r'^([0-9a-f]{32})  '+re.escape(remote)+r'$',data,re.M)[1]
 assert hashlib.md5(raw.encode()).hexdigest()==expected
 return raw

def main():
 OUT.mkdir(exist_ok=True);lock=(ROOT/'results/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
 plan=json.loads((P/'run_plan.json').read_text());manifest=json.loads((P/'manifest.json').read_text())
 for r in plan:assert hashlib.sha256((BASE/r['binary']).read_bytes()).hexdigest()==r['binary_sha256']
 original=(P/'baseline/check.fpga.bin').read_bytes();changed=bytearray((P/'relocated/check.fpga.bin').read_bytes())
 for patch in manifest['patches']:
  off=patch['binary_offset'];before=int.from_bytes(original[off:off+4],'little');after=int.from_bytes(changed[off:off+4],'little');mask=int(patch['allowed_mask'],16)
  assert not ((before^after)&~mask);changed[off:off+4]=original[off:off+4]
 assert bytes(changed)==original
 save();call([sys.executable,BASE/'ensure_xilinx_servers.py'],'servers.log',90);call(['bash',BASE/'board_helper.sh','console'],'console.log',30)
 reply=step('stty -echo; echo 1 > /sys/class/gpio/gpio412/value; cat /proc/iomem')
 for a,b in re.findall(r'^([0-9a-f]+)-([0-9a-f]+) : System RAM$',reply,re.M):assert not(int(a,16)<0x4f000000 and int(b,16)>=0x4e000000)
 assert md5(ROOT/'experiments/fpga/memread') in step('md5sum /tmp/conv_memread')
 with tarfile.open(OUT/'package.tar.gz','w:gz') as tar:
  for variant in ['baseline','relocated']:tar.add(P/variant/'check.fpga.bin',arcname=variant+'.bin')
 data=(OUT/'package.tar.gz').read_bytes();assert len(data)<16<<20
 payload=OUT/'payload.bin';payload.write_bytes(data+bytes(-len(data)%4))
 tcl=OUT/'transfer.tcl';tcl.write_text(f'connect -url tcp:127.0.0.1:3121\nafter 500\ntargets -set -filter {{name =~ "PSU"}}\nmwr -force -bin -file {{{payload}}} 0x4E000000 {payload.stat().st_size//4}\ndisconnect\n')
 call(['/tools/Xilinx/Vivado_Lab/2021.1/bin/xsdb','-no-ini',tcl],'transfer.log',180)
 remote='/mnt/sd/conv/scratch_relocation_20261112'
 reply=step(f'/tmp/conv_memread 0x4E000000 {len(data)} > /tmp/scratch_pair.tar.gz; md5sum /tmp/scratch_pair.tar.gz',60);assert md5(OUT/'package.tar.gz') in reply
 reply=step(f'mkdir -p {remote}; tar -xzf /tmp/scratch_pair.tar.gz -C {remote}; echo EXTRACT=$?; sync',60);assert re.search(r'(?:^|\n)EXTRACT=0(?:\n|$)',reply)
 def execute(variant,number):
  state.update(phase='running',variant=variant,attempt=number);save()
  stem=f'{number:02d}_{variant}'
  call(['bash',BASE/'board_helper.sh','program','L4_V512'],stem+'_program.log',120)
  assert md5(P/variant/'check.fpga.bin') in step(f'md5sum {remote}/{variant}.bin')
  prep='/mnt/sd/conv/flat_split_p2_20261112/prep.sh'
  reply=step(f'echo 1 > /sys/class/gpio/gpio412/value; sh {prep} {remote}/{variant}.bin > /tmp/scratch_prep 2>&1; grep -E "LOAD_EXIT|K4_APP_PREP_DONE|FATAL" /tmp/scratch_prep; echo RESET=$(cat /sys/class/gpio/gpio412/value)',90)
  assert 'LOAD_EXIT=0 ' in reply and 'K4_APP_PREP_DONE' in reply and '\nRESET=1\n' in reply
  assert md5(P/variant/'check.fpga.bin') in step(f'/tmp/conv_memread 0x40000000 {len(original)} | md5sum',60)
  step('devmem 0x50000050 32 0')
  result=f'{remote}/{stem}.txt'
  reply=step(f'sh /mnt/sd/k4_app_poll.sh 20; echo 1 > /sys/class/gpio/gpio412/value; /mnt/sd/conv/condump > {result}; sync',60)
  (OUT/(stem+'_board.log')).write_text(reply);assert 'POLL_DONE' in reply
  raw=fetch(result);(OUT/(stem+'_result.txt')).write_text(raw)
  values=re.findall(r'^RESULT data=(\d+) total=(\d+) outputs=(\d+) bad=(\d+)$',raw,re.M)
  trap=bool(re.search(r'^trap_flag 0x7[aA]7[aA]7[aA]7[aA]$',raw,re.M))
  status='TRAP' if trap else 'TIMEOUT' if 'still running/hung' in reply else 'FAIL' if 'CHECK FAIL' in raw or any(int(v[3]) for v in values) else 'PASS' if 'CHECK PASS' in raw and len(values)==1 and re.search(r'^sentinel 0x0+$',raw,re.M) else 'INCOMPLETE'
  state['attempts'].append(dict(variant=variant,number=number,status=status,datasets=values,trap=trap,watchdog_seconds=20,raw_sha256=hashlib.sha256(raw.encode()).hexdigest()))
  save();print(stem,status,values,flush=True);return status
 a=execute('baseline',1);b=execute('relocated',2)
 if a!=b:
  print('Different outcomes: confirming in reverse order',flush=True)
  execute('relocated',3);execute('baseline',4)
 state['phase']='finished';save()
if __name__=='__main__':
 try:main()
 except BaseException as e:state.update(phase='error',error=repr(e));save();raise

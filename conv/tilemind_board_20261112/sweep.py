#!/usr/bin/env python3
"""Prepared total-layer harness + bounded 4-kernel FPGA doses for the supplied plan."""
import csv,fcntl,hashlib,importlib.util,json,math,os,re,resource,subprocess,sys,tarfile,time,uuid
from pathlib import Path
from datetime import datetime
from collections import defaultdict,Counter
ROOT=Path('/home/stavros/pluto_work');HERE=Path(__file__).resolve().parent
SOURCE=ROOT/'experiments/tilemind/minivgg_double_buffer_20261112';TOOLS=ROOT/'tools/fpga';FLAT=ROOT/'conv/flat_correction'
sys.path.insert(0,str(FLAT));import retry_split_incomplete as io
io.mark=lambda t:'echo; echo "'+t[:len(t)//2]+'""'+t[len(t)//2:]+'"'
mark=io.mark
def step(cmd,timeout=30):return io.step("echo; "+cmd,timeout)
from harness import driver
ARA=Path('/home/stavros/ara');LLVM=ARA/'install/riscv-llvm/bin';APPS=ARA/'apps';SYSROOT=ARA/'install/riscv-llvm/riscv64-unknown-elf';RTRES=ARA/'install/riscv-llvm-fp16only-rt/resource-dir'
TAGS=['L4_V512','L2_V1024','L4_V2048','L2_V4096']
STATE={'phase':'starting','results':{},'binaries':[],'pid':os.getpid(),'datasets':1,'kernels_per_binary':4,'resume_after_timeout':False}
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def md5(p):return hashlib.md5(Path(p).read_bytes()).hexdigest()
def save():
 STATE['updated']=datetime.now().astimezone().isoformat();counts=Counter(r['status'] for r in STATE['results'].values());STATE['counts']=dict(counts);STATE['attempted']=len(STATE['results']);STATE['pending']=3808-len(STATE['results'])
 temp=HERE/'status.tmp';temp.write_text(json.dumps(STATE,indent=2));temp.replace(HERE/'status.json')
 if STATE['results']:
  with (HERE/'measurements.csv').open('w') as f:
   keys=['id','bitstream','case','variant','status','cycles','checked','bad','evidence'];w=csv.DictWriter(f,fieldnames=keys);w.writeheader();w.writerows({k:r.get(k,'') for k in keys} for r in STATE['results'].values())
def call(args,log,timeout=600,limited=True):
 log=Path(log);log.parent.mkdir(parents=True,exist_ok=True)
 if limited:args=['prlimit','--as=2147483648','--',*args]
 with log.open('w') as f:subprocess.run(list(map(str,args)),stdout=f,stderr=subprocess.STDOUT,check=True,timeout=timeout)
def flags(spike=False):
 args=['-march=rv64gcv_zfh_zvfh' if spike else '-march=rv64imafc_zve64f','-mabi=lp64d' if spike else '-mabi=lp64','-mno-relax','-fuse-ld=lld','--sysroot='+str(SYSROOT),'-fno-vectorize','-fno-slp-vectorize','-mllvm','-scalable-vectorization=off','-mllvm','-riscv-v-vector-bits-min=0','-mno-implicit-float','-mcmodel=medany','-O3','-ffast-math','-fno-common','-fno-builtin-printf','-ffunction-sections','-fdata-sections','-std=gnu99','-Wno-unused-command-line-argument','-I'+str(APPS/'common'),'-D'+('SPIKE=1' if spike else 'FPGA=1')]
 if not spike:args+=['-resource-dir='+str(RTRES)]
 else:args+=['-I'+str(APPS/'riscv-tests/benchmarks/common'),'-I'+str(APPS/'riscv-tests/env')]
 return args

def table(path,rows):
 code=['void tm_'+r['rvv_sha256'][:20]+'(void);' for r in rows]
 code+=['void invoke(unsigned i){switch(i){']+['case '+str(i)+':tm_'+r['rvv_sha256'][:20]+'();break;' for i,r in enumerate(rows)]+['default:break;}}',f'const unsigned count={len(rows)};']
 path.write_text('\n'.join(code))
def compile_kernel(row,spike=False):
 source=(SOURCE/row['source']).resolve();assert sha(source)==row['rvv_sha256'],source
 directory=HERE/('obj_spike' if spike else 'objects');directory.mkdir(exist_ok=True)
 obj=directory/(row['rvv_sha256']+'.o')
 if not obj.exists():call([LLVM/'clang',*flags(spike),'-Dkernel=tm_'+row['rvv_sha256'][:20],'-c',source,'-o',obj],obj.with_suffix('.log'))
 return obj

def link(directory,rows,context,spike=False):
 directory.mkdir(parents=True,exist_ok=True);tablefile=directory/'table.c';table(tablefile,rows);obj=directory/'table.o'
 call([LLVM/'clang',*flags(spike),'-fno-jump-tables','-c',tablefile,'-o',obj],directory/'table.log')
 rt=APPS/'riscv-tests/benchmarks/common'
 runtime=[rt/'crt.S.o.spike',rt/'syscalls.c.o.spike',*[APPS/'common'/(x+'.c.o.spike') for x in ['util','printf','serial']]] if spike else [APPS/'common'/x for x in ['crt0.S.o.fpga16','printf.c.o.fpga16','string.c.o.fpga16','serial.c.o.fpga16','util.c.o.fpga16']]
 linker=rt/'test.ld' if spike else FLAT/'link.fpga.ld';lib=SYSROOT/('lib/rv64imafdc/lp64d' if spike else 'lib/rv64imac/lp64')
 elf=directory/'study.elf';main=context/('driver_spike.o' if spike else 'driver.o');ref=context/('reference_spike.o' if spike else 'reference.o')
 args=[LLVM/'clang',*flags(spike),*runtime,main,ref,obj,*[compile_kernel(r,spike) for r in rows],'-static','-nostartfiles','-nostdlib','-T'+str(linker),'-Wl,--gc-sections','-L'+str(lib),'-lm']
 if not spike:args+=[RTRES/'lib/libclang_rt.builtins-riscv64.a']
 call([*args,'-o',elf],directory/'link.log')
 if not spike:
  symbols=subprocess.check_output([LLVM/'llvm-nm','-n',elf],text=True);sym={x[2]:int(x[0],16) for l in symbols.splitlines() if len(x:=l.split())==3}
  assert sym['_stack_top']==0x5ff00000 and sym['timer']<0x4e000000
  binary=directory/'study.bin';call([LLVM/'llvm-objcopy','-O','binary',elf,binary],directory/'copy.log')
  assert binary.stat().st_size<0x0e000000
  return binary
 return elf

def prepare_case(name,allrows):
 case=json.loads((SOURCE/name/'case.json').read_text());context=HERE/'cases'/name;context.mkdir(parents=True,exist_ok=True)
 (context/'case.json').write_text(json.dumps(case,indent=2));cdriver=context/'driver.c';content=driver(case)
 if cdriver.exists():assert cdriver.read_text()==content,'Driver changed during resume'
 else:cdriver.write_text(content)
 if not (context/'READY.json').exists():
  STATE.update(phase='preparing_case',case=name);save()
  sys.path.insert(0,str(ROOT/'conv/minivggnet/_shared/tilemind_suite'));from kernels import harness
  program=harness(case,SOURCE/name/'input.c')
  program=program.replace('return bad!=0;',f'if(bad)return 1; FILE *f=fopen("{context}/expected.bin","wb"); if(!f)return 2; if(fwrite(O,1,sizeof(O),f)!=sizeof(O))return 3; fclose(f); return 0;')
  native=context/'reference_check.c';native.write_text(program)
  call(['gcc','-O2',native,'-lm','-o',context/'reference_check'],context/'native_build.log');call([context/'reference_check'],context/'native_check.log',1200)
  assert 'bad=0' in (context/'native_check.log').read_text()
  count=math.prod(case['arrays']['O']);assert (context/'expected.bin').stat().st_size==4*count
  assembly=context/'reference.S';assembly.write_text('.section .rodata\n.balign 64\n.global expected\nexpected:\n.incbin "'+str(context/'expected.bin')+'"\n')
  for spike in [False,True]:
   suffix='_spike' if spike else ''
   for src,stem in [(cdriver,'driver'),(assembly,'reference')]:call([LLVM/'clang',*flags(spike),'-c',src,'-o',context/(stem+suffix+'.o')],context/(stem+suffix+'.log'))
  prior=json.loads((SOURCE/name/'validation/result.json').read_text()).get('checks',{})
  tested={v['spike']['rvv_sha256'] for v in prior.values() if v.get('spike',{}).get('all_outputs')}
  pilot=next((r for r in allrows if r['rvv_sha256'] in tested),allrows[0]);elf=link(context/'pilot',[pilot],context,True)
  vl=pilot['vlen'];call([ARA/'install/riscv-isa-sim/bin/spike','-m128','--isa=rv64gcv_zfh',f'--varch=vlen:{vl},elen:64',elf],context/'pilot_spike.log',1200)
  raw=(context/'pilot_spike.log').read_text();assert re.search(r'^CASE 0 PASS cycles=\d+ checked=\d+ bad=0$',raw,re.M) and 'COMPLETE failures=0' in raw
  ready=dict(case=name,driver_sha256=sha(cdriver),reference_sha256=sha(context/'expected.bin'),native_full_output_check=True,spike_sample=pilot['variant'],spike_vlen=vl,spike_pass=True)
  (context/'READY.json').write_text(json.dumps(ready,indent=2));print('CASE_READY',name,flush=True)
 else:assert json.loads((context/'READY.json').read_text())['driver_sha256']==sha(cdriver)
 return context

REMOTE='/mnt/sd/conv/tilemind_db_20261112'
def stage(package,label):
 data=package.read_bytes();assert len(data)<12<<20
 payload=HERE/'deploy'/f'{label}.bin';payload.parent.mkdir(exist_ok=True);payload.write_bytes(data+bytes(-len(data)%4))
 tcl=payload.with_suffix('.tcl');tcl.write_text(f'connect -url tcp:127.0.0.1:3121\nafter 500\ntargets -set -filter {{name =~ "PSU"}}\nmwr -force -bin -file {{{payload}}} 0x4E000000 {payload.stat().st_size//4}\ndisconnect\n')
 call(['/tools/Xilinx/Vivado_Lab/2021.1/bin/xsdb','-no-ini',tcl],payload.with_suffix('.log'),240,False)
 reply=step(f'/tmp/conv_memread 0x4E000000 {len(data)} > /tmp/tilemind_package.tar.gz; md5sum /tmp/tilemind_package.tar.gz',60);assert md5(package) in reply
 reply=step(f'mkdir -p {REMOTE} /mnt/sd/conv/results; tar -xzf /tmp/tilemind_package.tar.gz -C {REMOTE}; echo EXTRACT=$?; sync',120);assert '\nEXTRACT=0\n' in reply

def setup_board():
 call([sys.executable,FLAT/'ensure_xilinx_servers.py'],HERE/'servers.log',90,False);call(['bash',FLAT/'board_helper.sh','console'],HERE/'console.log',30,False)
 reply=step('stty -echo; echo 1 > /sys/class/gpio/gpio412/value; mkdir -p /mnt/sd; mountpoint -q /mnt/sd || mount -t vfat /dev/mmcblk0p1 /mnt/sd; cat /proc/iomem',30)
 for a,b in re.findall(r'^([0-9a-f]+)-([0-9a-f]+) : System RAM$',reply,re.M):assert not(int(a,16)<0x4f000000 and int(b,16)>=0x4e000000)
 helper=ROOT/'experiments/fpga/memread'
 if md5(helper) not in step('md5sum /tmp/conv_memread 2>/dev/null'):
  step(': > /tmp/conv_memread');data=helper.read_bytes()
  for i in range(0,len(data),40):step("printf '"+''.join('\\\\%03o'%v for v in data[i:i+40])+"' >> /tmp/conv_memread")
  assert md5(helper) in step('md5sum /tmp/conv_memread');step('chmod 700 /tmp/conv_memread')
 original=step('echo PREP_BEGIN; cat /mnt/sd/k4_app_prep.sh; echo PREP_END');text=re.search(r'^PREP_BEGIN\n(.*?)^PREP_END$',original,re.M|re.S)[1];assert text.count('/mnt/sd/load "$BIN"')==1
 (HERE/'prep.sh').write_text(text.replace('/mnt/sd/load "$BIN"',f'sh {REMOTE}/load_aligned.sh "$BIN"'))
 package=HERE/'helpers.tar.gz'
 with tarfile.open(package,'w:gz') as tar:
  tar.add(HERE/'prep.sh',arcname='prep.sh');tar.add(TOOLS/'load_aligned.sh',arcname='load_aligned.sh');tar.add(HERE/'watch.sh',arcname='watch.sh')
 stage(package,'helpers');(HERE/'board_ready.json').write_text(json.dumps({'helpers_hash':sha(HERE/'watch.sh'),'scope':'reset; excluded DDR staging verified; MD5 helper transfer'}))

def fetch(path):
 begin='BEGIN_'+uuid.uuid4().hex;end='END_'+uuid.uuid4().hex
 reply=step(mark(begin)+f'; cat {path}; '+mark(end)+f'; md5sum {path}',60)
 raw=re.search(r'^'+begin+r'\n(.*?)^'+end+r'\n',reply,re.M|re.S)[1][:-1];digest=re.search(r'^([0-9a-f]{32})  '+re.escape(path)+r'$',reply,re.M)[1]
 assert hashlib.md5(raw.encode()).hexdigest()==digest;return raw

def execute(group,binary):
 rows=group['rows'];pending=[i for i,r in enumerate(rows) if str(r['id']) not in STATE['results']]
 while pending:
  if (HERE/'STOP').exists():STATE['phase']='paused';save();return False
  start=pending[0];stamp=datetime.now().strftime('%Y%m%d_%H%M%S_')+uuid.uuid4().hex[:4];directory=HERE/'runs'/f'{group["name"]}_{start}_{stamp}';directory.mkdir(parents=True)
  STATE.update(phase='running',active_binary=group['name'],active_case=rows[0]['case'],active_tag=group['tag'],start_index=start);save()
  call(['bash',FLAT/'board_helper.sh','program',group['tag']],directory/'program.log',120,False)
  reply=step(f'echo 1 > /sys/class/gpio/gpio412/value; sh {REMOTE}/prep.sh {REMOTE}/{group["name"]}.bin > /tmp/tm_prep 2>&1; grep -E "LOAD_EXIT|K4_APP_PREP_DONE|FATAL" /tmp/tm_prep; echo RESET=$(cat /sys/class/gpio/gpio412/value)',90)
  assert 'LOAD_EXIT=0 ' in reply and 'K4_APP_PREP_DONE' in reply and '\nRESET=1\n' in reply
  reads=[f'/tmp/conv_memread 0x{0x40000000+off:X} {min(16<<20,binary.stat().st_size-off)}' for off in range(0,binary.stat().st_size,16<<20)]
  assert md5(binary) in step('( '+'; '.join(reads)+' ) | md5sum',90)
  step(f'devmem 0x50000050 32 0; devmem 0x50000060 32 0; devmem 0x50000064 32 0; devmem 0x50000070 32 {start}')
  remote=f'/mnt/sd/conv/results/tm_{stamp}.txt';reply=step(f'sh {REMOTE}/watch.sh {remote}',700)
  (directory/'board.log').write_text(reply);raw=fetch(remote);(directory/'result.txt').write_text(raw)
  evidence=str((directory/'result.txt').relative_to(HERE));captures=re.findall(r'^CASE (\d+) (PASS|FAIL) cycles=(\d+) checked=(\d+) bad=(\d+)$',raw,re.M)
  assert f'TILEMIND case={rows[0]["case"]} N=32 DATASETS=1' in raw or not captures
  for i,status,cycles,checked,bad in captures:
   row=rows[int(i)];assert str(row['id']) not in STATE['results'];STATE['results'][str(row['id'])]=dict(row,status=status,cycles=int(cycles),checked=int(checked),bad=int(bad),evidence=evidence)
  timeout=re.search(r'BINARY_TIMEOUT index=(\d+) phase=(\d+)',reply);trap='BINARY_TRAP' in reply
  if timeout or trap:
   if timeout:i,phase=map(int,timeout.groups())
   else:
    prog=re.findall(r'PROGRESS index=(\d+) phase=(\d+)',reply);assert prog;i,phase=map(int,prog[-1])
   if phase not in (1,2):
    STATE['binaries'].append(dict(name=group['name'],start=start,status='INFRASTRUCTURE_TIMEOUT',reported_index=i,phase=phase,evidence=evidence));save()
    raise RuntimeError('Timeout outside measured kernel/validation; inspect harness before continuing')
   assert i<len(rows) and str(rows[i]['id']) not in STATE['results']
   row=rows[i];status='TRAP' if trap else 'TIMEOUT' if phase==1 else 'CHECK_TIMEOUT' if phase==2 else 'SETUP_TIMEOUT'
   STATE['results'][str(row['id'])]=dict(row,status=status,evidence=evidence,phase=phase)
   STATE['binaries'].append(dict(name=group['name'],start=start,status=status,failed_index=i,evidence=evidence))
   save();print('DOSE_'+status,group['name'],row['variant'],flush=True)
  else:
   assert 'BINARY_DONE' in reply and 'COMPLETE failures=' in raw and len(captures)==len(rows)-start
   STATE['binaries'].append(dict(name=group['name'],start=start,status='COMPLETE',evidence=evidence))
   save();print('DOSE_COMPLETE',group['name'],'attempted',STATE['attempted'],'pending',STATE['pending'],flush=True)
  pending=[i for i,r in enumerate(rows) if str(r['id']) not in STATE['results']]
  if pending and (HERE/'SKIP_REMAINDER').exists():
   for i in pending:STATE['results'][str(rows[i]['id'])]=dict(rows[i],status='NOT_REACHED',evidence=evidence)
   save();break
 return True

def main():
 lock=(ROOT/'results/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
 if (HERE/'status.json').exists():
  assert '--resume' in sys.argv,'Existing state: use --resume after checking STOP and owner'
  STATE.update(json.loads((HERE/'status.json').read_text()));STATE['pid']=os.getpid();STATE.pop('error',None)
 plan=json.loads((SOURCE/'run_plan.json').read_text());rows=[]
 for i,r in enumerate(plan['runs']):
  assert r['bitstream'] in TAGS;row=dict(r,id=i);assert sha((SOURCE/row['source']).resolve())==r['rvv_sha256'];rows.append(row)
 assert len(rows)==3808
 groups=[];bykey=defaultdict(list)
 for row in rows:bykey[row['bitstream'],row['case']].append(row)
 # Start with already validated candidates when available; retain every row.
 for (tag,case),items in bykey.items():
  prior=json.loads((SOURCE/case/'validation/result.json').read_text()).get('checks',{})
  known={v['spike']['rvv_sha256'] for v in prior.values() if v.get('spike',{}).get('all_outputs')}
  items.sort(key=lambda r:(r['rvv_sha256'] not in known,r['id']))
 keys=sorted(bykey,key=lambda x:(TAGS.index(x[0]),x[1].split('_')[0],['fwd','dinput','dweights'].index(x[1].split('_')[-1]),['flat','nchw','nhwc'].index(x[1].split('_')[-2])))
 for tag,case in keys:
  for offset in range(0,len(bykey[tag,case]),4):groups.append(dict(name=f'tm{len(groups):04d}',tag=tag,case=case,rows=bykey[tag,case][offset:offset+4]))
 assert len(groups)==982
 (HERE/'group_plan.json').write_text(json.dumps(groups,indent=2));STATE.update(planned_kernels=3808,planned_binaries=982,resume_after_timeout=False,source_plan_sha256=sha(SOURCE/'run_plan.json'));save()
 setup_board()
 for tag,case in keys:
  batch=[g for g in groups if g['tag']==tag and g['case']==case and any(str(r['id']) not in STATE['results'] for r in g['rows'])]
  if not batch:continue
  if (HERE/'STOP').exists():STATE['phase']='paused';save();return
  case_rows=[r for r in rows if r['case']==case];context=prepare_case(case,case_rows)
  STATE.update(phase='building',active_tag=tag,active_case=case);save()
  images=[]
  for g in batch:
   d=HERE/'images'/g['name'];binary=d/'study.bin'
   if not (d/'manifest.json').exists():
    binary=link(d,g['rows'],context);(d/'manifest.json').write_text(json.dumps(dict(group=g,binary_sha256=sha(binary),driver_sha256=sha(context/'driver.c'),reference_sha256=sha(context/'expected.bin')),indent=2))
   else:assert sha(binary)==json.loads((d/'manifest.json').read_text())['binary_sha256']
   images.append((g,binary))
  # Keep transfers bounded even for cases with large reference tables.
  for first in range(0,len(images),8):
   chunk=images[first:first+8];package=HERE/'deploy'/f'{tag}_{case}_{first}.tar.gz';package.parent.mkdir(exist_ok=True)
   with tarfile.open(package,'w:gz') as tar:
    for g,binary in chunk:tar.add(binary,arcname=g['name']+'.bin')
   STATE['phase']='deploying';save();step('echo 1 > /sys/class/gpio/gpio412/value');stage(package,f'{tag}_{case}_{first}')
   for g,binary in chunk:assert md5(binary) in step(f'md5sum {REMOTE}/{g["name"]}.bin')
   for g,binary in chunk:
    if not execute(g,binary):return
 STATE['phase']='finished';save();assert len(STATE['results'])==3808
 print('SWEEP_FINISHED',STATE['counts'],flush=True)
if __name__=='__main__':
 try:main()
 except BaseException as e:STATE.update(phase='error',error=repr(e));save();raise

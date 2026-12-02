from run import *
import importlib.util
import sys
import re
import shutil
from concurrent.futures import ThreadPoolExecutor,as_completed
forward=HERE.parent/'maxpool_forward_20261117'
sys.path.insert(0,str(forward))
spec=importlib.util.spec_from_file_location('compile_support',forward/'rvv_check.py');support=importlib.util.module_from_spec(spec);spec.loader.exec_module(support)
OUT=HERE/'rvv_checks';OUT.mkdir(exist_ok=True)
CC=support.CC;SPIKE=support.SPIKE
BUILTINS=Path.home()/'ara/install/riscv-llvm/lib/linux/libclang_rt.builtins-riscv64.a'
def call(cmd,log,timeout=180):
 with log.open('w') as f:subprocess.run(list(map(str,cmd)),stdout=f,stderr=subprocess.STDOUT,check=True,timeout=timeout)
jobs=[];builds=[]
soft=OUT/'softfloat_lp64';soft.mkdir(exist_ok=True)
builtin_source=Path.home()/'ara/toolchain/riscv-llvm/compiler-rt/lib/builtins'
soft_objects=[]
for function in ['adddf3','extendsfdf2','truncdfsf2','fp_mode']:
 obj=soft/(function+'.o')
 call([CC,*support.flags('fpga'),'-I'+str(builtin_source),'-c',builtin_source/(function+'.c'),'-o',obj],soft/(function+'.log'))
 soft_objects.append(obj)
for name,C,S in [('bn1_bn2',32,1024),('bn3_bn4',64,256)]:
 folder=OUT/name;folder.mkdir(exist_ok=True)
 simple=cell(name,'generated')/'simple.c'
 if not simple.exists():simple=cell(name,'rvv')/'simple.c'
 for file,src in [('simple.c',simple),('scalar.c',cell(name,'scalar')/'scalar.c'),('tiled.c',cell(name,'pluto')/'tiled.c')]:shutil.copyfile(src,folder/file)
 shutil.copyfile(HERE/'rvv_driver.c',folder/'driver.c')
 defines=[f'-DC={C}',f'-DS={S}']
 call(['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-Wno-unknown-pragmas',*defines,'-DNATIVE=1',folder/'driver.c','-lm','-o',folder/'native'],folder/'native_build.log')
 call([folder/'native',folder/'expected.bin'],folder/'native.log')
 (folder/'expected.S').write_text('.section .rodata.expected,"a",@progbits\n.balign 64\n.global expected_data\nexpected_data:\n.incbin "'+str(folder/'expected.bin')+'"\n')
 for mode in ['spike','fpga']:
  flags=support.flags(mode)+['-fno-math-errno']
  call([CC,*flags,'-c',folder/'simple.c','-o',folder/(mode+'.o')],folder/(mode+'_build.log'))
  call([CC,*flags,'-S',folder/'simple.c','-o',folder/(mode+'.s')],folder/(mode+'_asm.log'))
  assembly=(folder/(mode+'.s')).read_text();inside=False;outside=[]
  for line in assembly.splitlines():
   if '#APP' in line:inside=True
   elif '#NO_APP' in line:inside=False
   elif not inside and re.match(r'\s*v[a-z][a-z0-9]*(?:\.[a-z0-9]+)*\s+',line):outside.append(line)
  assert not outside,outside
  assert not re.search(r'\b(?:vfdiv|vfrdiv|vfsqrt|vfmacc|vfmadd|vfredusum)\.',assembly)
  assert not re.search(r'\bv(?:s[1248]r|l[1248]re\d+)\.v',assembly)
  if mode=='fpga':assert not re.search(r'\b(?:fld|fsd|f[a-z]+\.d)\b',assembly)
  runtime=forward/('rvv_checks_all_layouts/runtime_'+mode)
  libs=[BUILTINS] if mode=='spike' else soft_objects
  call([CC,*flags,*defines,'-fuse-ld=lld',runtime/'crt.o',runtime/'syscalls.o',folder/'driver.c',folder/(mode+'.o'),folder/'expected.S','-static','-nostartfiles','-nostdlib','-Wl,--gc-sections','-T'+str(runtime/'test.ld'),*libs,'-o',folder/(mode+'.elf')],folder/(mode+'_link.log'))
  builds.append(dict(shape=name,mode=mode,status='PASS',source_sha256=hashlib.sha256((folder/'simple.c').read_bytes()).hexdigest(),outside_inline_asm=outside))
  print('BUILD',name,mode,'PASS',flush=True)
  for vlen in [128,512,1024,2048,4096]:jobs.append((name,folder,mode,vlen))
(OUT/'BUILDS.json').write_text(json.dumps(builds,indent=2)+'\n')
def run_job(job):
 name,folder,mode,vlen=job;log=folder/(mode+'_v'+str(vlen)+'.log')
 call([SPIKE,'-m128','--isa=rv64gcv_zfh','--varch=vlen:'+str(vlen)+',elen:64',folder/(mode+'.elf')],log,timeout=240)
 text=log.read_text();r=dict(shape=name,mode=mode,vlen=vlen,status='PASS' if text.count('bad=0\n')==5 and 'BN PASS' in text else 'FAIL');print(r,flush=True);return r
results=[]
with ThreadPoolExecutor(max_workers=4) as pool:
 for f in as_completed([pool.submit(run_job,j) for j in jobs]):
  results.append(f.result());(OUT/'CHECKS.json').write_text(json.dumps(dict(total=20,completed=len(results),passed=sum(r['status']=='PASS' for r in results),checks=results),indent=2)+'\n')
assert len(results)==20 and all(r['status']=='PASS' for r in results)

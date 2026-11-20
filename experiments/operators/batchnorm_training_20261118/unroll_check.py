#!/usr/bin/env python3
"""Compile exact register-blocked objects; execute both ABIs on Spike.

Reuse the pinned scalar/tiled native fixtures. Link large validation ELF files
in temporary directories, retaining source/object/ELF hashes and raw logs.
"""
from pathlib import Path
import importlib.util
from concurrent.futures import ThreadPoolExecutor,as_completed
import argparse,hashlib,json,re,subprocess,sys,tempfile
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[2]
forward=HERE.parent/'maxpool_forward_20261117';sys.path.insert(0,str(forward))
spec=importlib.util.spec_from_file_location('support',forward/'rvv_check.py');s=importlib.util.module_from_spec(spec);spec.loader.exec_module(s)
parser=argparse.ArgumentParser();parser.add_argument('--out-dir',default='pair_pipeline_checks');args=parser.parse_args()
OUT=HERE/args.out_dir;OUT.mkdir(exist_ok=True)
rows=[r for r in json.loads((HERE/'UNROLL_CATALOGUE.json').read_text()) if r['kind']=='unroll']
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def call(cmd,log,timeout=240):
 with log.open('w') as f:subprocess.run(list(map(str,cmd)),stdout=f,stderr=subprocess.STDOUT,check=True,timeout=timeout)
cache=OUT/'shared';cache.mkdir(exist_ok=True)
for shape,C,S in [('bn1_bn2',32,1024),('bn3_bn4',64,256)]:
 d=cache/shape;d.mkdir(exist_ok=True);expected=HERE/'rvv_checks'/shape/'expected.S'
 for mode in ('spike','fpga'):
  flags=s.flags(mode)+['-fno-math-errno']
  call([s.CC,*flags,'-c',expected,'-o',d/('expected_'+mode+'.o')],d/('expected_'+mode+'.log'))
  call([s.CC,*flags,f'-DC={C}',f'-DS={S}','-c',HERE/'rvv_driver.c','-o',d/('driver_'+mode+'.o')],d/('driver_'+mode+'.log'))
manifest=[];jobs=[]
for row in rows:
 source=ROOT/row['source'];assert sha(source)==row['source_sha256']
 folder=OUT/(row['shape']+'_'+source.parent.name);folder.mkdir(exist_ok=True)
 for mode in ('spike','fpga'):
  flags=s.flags(mode)+['-fno-math-errno']
  call([s.CC,*flags,'-c',source,'-o',folder/(mode+'.o')],folder/(mode+'_build.log'))
  call([s.CC,*flags,'-S',source,'-o',folder/(mode+'.s')],folder/(mode+'_asm.log'))
  assembly=(folder/(mode+'.s')).read_text();inside=False;outside=[]
  for line in assembly.splitlines():
   if '#APP' in line:inside=True
   elif '#NO_APP' in line:inside=False
   elif not inside and re.match(r'\s*v[a-z][a-z0-9]*(?:\.[a-z0-9]+)*\s+',line):outside.append(line)
  assert not outside,outside
  assert not re.search(r'\b(?:vfdiv|vfrdiv|vfsqrt|vfmacc|vfmadd|vfredusum)\.',assembly)
  assert not re.search(r'\bv(?:s[1248]r|l[1248]re\d+)\.v',assembly)
  if mode=='fpga':assert not re.search(r'\b(?:fld|fsd|f[a-z]+\.d)\b',assembly)
  manifest.append(dict(source=row['source'],source_sha256=sha(source),mode=mode,object_sha256=sha(folder/(mode+'.o')),status='PASS'))
  jobs.append((row,folder,mode))
(OUT/'BUILDS.json').write_text(json.dumps(manifest,indent=2)+'\n');print('BUILD',len(manifest),'PASS',flush=True)
def run(job):
 row,folder,mode=job;flags=s.flags(mode)+['-fno-math-errno'];runtime=forward/('rvv_checks_all_layouts/runtime_'+mode)
 libs=[Path.home()/'ara/install/riscv-llvm/lib/linux/libclang_rt.builtins-riscv64.a'] if mode=='spike' else list((HERE/'rvv_checks/softfloat_lp64').glob('*.o'))
 with tempfile.TemporaryDirectory(prefix='bn_register_check_') as temp:
  elf=Path(temp)/'validation.elf'
  call([s.CC,*flags,'-fuse-ld=lld',runtime/'crt.o',runtime/'syscalls.o',cache/row['shape']/('driver_'+mode+'.o'),folder/(mode+'.o'),cache/row['shape']/('expected_'+mode+'.o'),'-static','-nostartfiles','-nostdlib','-Wl,--gc-sections','-T'+str(runtime/'test.ld'),*libs,'-o',elf],folder/(mode+'_link.log'))
  digest=sha(elf);vlen=row['vlens'][0];log=folder/(mode+'_v'+str(vlen)+'.log')
  call([s.SPIKE,'-m128','--isa=rv64gcv_zfh','--varch=vlen:'+str(vlen)+',elen:64',elf],log)
  text=log.read_text();passed=text.count('bad=0\n')==5 and 'BN PASS' in text
 r=dict(shape=row['shape'],source=row['source'],source_sha256=row['source_sha256'],mode=mode,vlen=vlen,lmul=row['lmul'],factors=row['factors'],elf_sha256=digest,status='PASS' if passed else 'FAIL')
 print(row['shape'],mode,vlen,row['lmul'],r['status'],flush=True);return r
results=[]
with ThreadPoolExecutor(max_workers=4) as pool:
 for f in as_completed([pool.submit(run,j) for j in jobs]):
  results.append(f.result());(OUT/'CHECKS.json').write_text(json.dumps(dict(total=len(jobs),completed=len(results),passed=sum(r['status']=='PASS' for r in results),checks=results),indent=2)+'\n')
assert all(r['status']=='PASS' for r in results)

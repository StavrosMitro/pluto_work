#!/usr/bin/env python3
"""Check exact handwritten or blocked kernels; never generate vector code."""
from pathlib import Path
import importlib.util,json,hashlib,re,shutil,subprocess,sys,tempfile,argparse
from concurrent.futures import ThreadPoolExecutor,as_completed
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3];DEST=ROOT/'operators/tilemind_flow/minivggnet'
def cell(name,sub):
 m=re.match(r'(bn\d(?:_bn\d)?)_(NCHW|NC)_(forward|backward_full)$',name);return DEST/m[1]/('fwd' if m[3]=='forward' else 'bwd')/m[2]/sub
def simple_path(name):
 p=cell(name,'generated')/'simple.c';return p if p.exists() else cell(name,'rvv')/'simple.c'
forward=HERE.parent/'maxpool_forward_20261117';sys.path.insert(0,str(forward))
spec=importlib.util.spec_from_file_location('support',forward/'rvv_check.py');s=importlib.util.module_from_spec(spec);spec.loader.exec_module(s)
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def call(cmd,log,timeout=300):
 with log.open('w') as f:subprocess.run(list(map(str,cmd)),stdout=f,stderr=subprocess.STDOUT,check=True,timeout=timeout)
def main():
 a=argparse.ArgumentParser();a.add_argument('--unroll',action='store_true');a.add_argument('--out-dir');args=a.parse_args()
 OUT=HERE/(args.out_dir or ('unroll_checks' if args.unroll else 'simple_checks'));OUT.mkdir(exist_ok=False)
 rows=json.loads((HERE/'CASES.json').read_text());cache=HERE/'check_fixtures';cache.mkdir(exist_ok=True)
 for row in rows:
  d=cache/row['name'];d.mkdir(exist_ok=True);defs=[f'-DC={row["C"]}',f'-DS={row["S"]}',f'-DFORWARD={int(row["mode"]=="forward")}']
  if not (d/'expected.bin').exists():
   for file,src in [('scalar.c',cell(row['name'],'scalar')/'scalar.c'),('tiled.c',cell(row['name'],'pluto')/'tiled.c')]:shutil.copyfile(src,d/file)
   shutil.copyfile(HERE/'driver.c',d/'driver.c')
   call(['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-Wno-unknown-pragmas',*defs,'-DNATIVE=1',d/'driver.c','-lm','-o',d/'oracle'],d/'oracle_build.log')
   call([d/'oracle',d/'expected.bin'],d/'oracle.log')
   (d/'expected.S').write_text('.section .rodata.expected,"a",@progbits\n.balign 64\n.global expected_data\nexpected_data:\n.incbin "'+str(d/'expected.bin')+'"\n')
  for mode in ('spike','fpga'):
   flags=s.flags(mode)+['-fno-math-errno']
   if not (d/('driver_'+mode+'.o')).exists():call([s.CC,*flags,*defs,'-c',HERE/'driver.c','-o',d/('driver_'+mode+'.o')],d/('driver_'+mode+'.log'))
   if not (d/('expected_'+mode+'.o')).exists():call([s.CC,*flags,'-c',d/'expected.S','-o',d/('expected_'+mode+'.o')],d/('expected_'+mode+'.log'))
 if args.unroll:variants=[r for r in json.loads((HERE/'UNROLL_CATALOGUE.json').read_text()) if r['kind']=='unroll']
 else:variants=[dict(row,source=str(simple_path(row['name']).relative_to(ROOT)),vlens=[128,512,1024,2048,4096],lmul=1,kind='simple') for row in rows]
 builds=[];jobs=[]
 for row in variants:
  source=ROOT/row['source'];d=OUT/(row['name']+'_'+(source.parent.name if args.unroll else 'simple'));d.mkdir()
  for mode in ('spike','fpga'):
   flags=s.flags(mode)+['-fno-math-errno'];call([s.CC,*flags,'-c',source,'-o',d/(mode+'.o')],d/(mode+'_build.log'));call([s.CC,*flags,'-S',source,'-o',d/(mode+'.s')],d/(mode+'_asm.log'))
   assembly=(d/(mode+'.s')).read_text();inside=False;outside=[]
   for line in assembly.splitlines():
    if '#APP' in line:inside=True
    elif '#NO_APP' in line:inside=False
    elif not inside and re.match(r'\s*v[a-z][a-z0-9]*(?:\.[a-z0-9]+)*\s+',line):outside.append(line)
   assert not outside,outside
   assert not re.search(r'\b(?:vfdiv|vfrdiv|vfsqrt|vfmacc|vfmadd|vfredusum)\.',assembly)
   assert not re.search(r'\bv(?:s[1248]r|l[1248]re\d+)\.v',assembly)
   if mode=='fpga':assert not re.search(r'\b(?:fld|fsd|f[a-z]+\.d)\b',assembly)
   builds.append(dict(source=row['source'],source_sha256=sha(source),mode=mode,object_sha256=sha(d/(mode+'.o')),status='PASS'))
   for vlen in row['vlens']:jobs.append((row,d,mode,vlen))
 (OUT/'BUILDS.json').write_text(json.dumps(builds,indent=2)+'\n');print('BUILD',len(builds),'PASS',flush=True)
 def run(job):
  row,d,mode,vlen=job;flags=s.flags(mode)+['-fno-math-errno'];rt=forward/('rvv_checks_all_layouts/runtime_'+mode);fixture=cache/row['name']
  libs=[Path.home()/'ara/install/riscv-llvm/lib/linux/libclang_rt.builtins-riscv64.a'] if mode=='spike' else list((HERE.parent/'batchnorm_training_20261118/rvv_checks/softfloat_lp64').glob('*.o'))
  with tempfile.TemporaryDirectory(prefix='bn_full_check_') as temp:
   elf=Path(temp)/'validation.elf';call([s.CC,*flags,'-fuse-ld=lld',rt/'crt.o',rt/'syscalls.o',fixture/('driver_'+mode+'.o'),d/(mode+'.o'),fixture/('expected_'+mode+'.o'),'-static','-nostartfiles','-nostdlib','-Wl,--gc-sections','-T'+str(rt/'test.ld'),*libs,'-o',elf],d/(mode+'_v'+str(vlen)+'_link.log'))
   digest=sha(elf);log=d/(mode+'_v'+str(vlen)+'.log');call([s.SPIKE,'-m128','--isa=rv64gcv_zfh','--varch=vlen:'+str(vlen)+',elen:64',elf],log)
   text=log.read_text();passed=text.count('bad=0\n')==5 and 'BN PASS' in text
  r=dict(name=row['name'],source=row['source'],source_sha256=sha(ROOT/row['source']),mode=mode,vlen=vlen,lmul=row['lmul'],elf_sha256=digest,status='PASS' if passed else 'FAIL');print(row['name'],mode,vlen,r['status'],flush=True);return r
 checks=[]
 with ThreadPoolExecutor(max_workers=4) as pool:
  for f in as_completed([pool.submit(run,j) for j in jobs]):
   checks.append(f.result());(OUT/'CHECKS.json').write_text(json.dumps(dict(total=len(jobs),completed=len(checks),passed=sum(r['status']=='PASS' for r in checks),checks=checks),indent=2)+'\n')
 assert all(r['status']=='PASS' for r in checks)
if __name__=='__main__':main()

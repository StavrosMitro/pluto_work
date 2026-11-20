"""Coroni-only: independent scalar oracles, both actual ABIs, three Spike datasets."""
from pathlib import Path
import json,hashlib,subprocess,shutil,importlib.util,sys,os
from concurrent.futures import ThreadPoolExecutor,as_completed
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
def load(name,p):
 spec=importlib.util.spec_from_file_location(name,p);m=importlib.util.module_from_spec(spec);sys.modules[name]=m;spec.loader.exec_module(m);return m
b=load('untiled_dense_builder',ROOT/'experiments/operators/fpga_register_sweep_20261117/prepare.py')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def save(p,x):p.write_text(json.dumps(x,indent=2)+'\n')
def main():
 import argparse
 ap=argparse.ArgumentParser();ap.add_argument('--jobs',type=int,default=8);ap.add_argument('--plan',default='DENSE_PLAN.json');args=ap.parse_args()
 plans=json.loads((HERE/args.plan).read_text());jobs=[];reference={}
 for row in plans:
  d=ROOT/row['directory'];case=row['case']
  if case not in reference:
   rd=HERE/'native_oracles'/case;rd.mkdir(parents=True,exist_ok=True);expected=rd/'expected.bin';oracle=rd/'oracle'
   flags=['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-DNATIVE_REFERENCE=1','-DFC_REFERENCE=1','-I'+str(d),str(d/'source.c'),str(d/'oracle.c'),'-lm','-o',str(oracle)]
   with (rd/'build.log').open('w') as f:subprocess.run(flags,stdout=f,stderr=subprocess.STDOUT,check=True)
   with expected.open('wb') as f:subprocess.run([oracle],stdout=f,check=True,timeout=1800)
   assert expected.stat().st_size==row['outputs']*4*3
   save(rd/'ORACLE.json',dict(source_sha256=sha(d/'source.c'),oracle_sha256=sha(d/'oracle.c'),expected_sha256=sha(expected),datasets=3,outputs=row['outputs'],commands=flags));reference[case]=expected
  files=[p for p in d.iterdir() if p.is_file() and p.suffix in ('.c','.h','.S') and p.name!='untiled_scalar.c']
  hashes={p.name:sha(p) for p in files};hashes['expected.bin']=sha(reference[case])
  extra_flags=['-fno-unroll-loops']+(['-Werror=uninitialized'] if args.plan.startswith(('LEGACY','SPIKE_FIX')) else [])
  key=hashlib.sha256(json.dumps(dict(files=hashes,flags=extra_flags),sort_keys=True).encode()).hexdigest()
  target=b.HERE/'inputs'/key;target.mkdir(parents=True,exist_ok=True)
  for p in files:shutil.copyfile(p,target/p.name)
  shutil.copyfile(reference[case],target/'expected.bin')
  alias=dict(case=case,source=row['untiled_source'],source_sha256=row['untiled_sha256'],vlen=int(row['architecture'].split('_V')[1]),lmul=row['row']['lmul'],factors=row['row'].get('factors',{}),kind='matched_untiled')
  jobs.append(dict(identity='untiled_dense_'+str(row['comparison_id']),image_key=key,aliases=[alias],vlen=alias['vlen'],outputs=row['outputs'],input_hashes=hashes,extra_flags=extra_flags))
 unique={}
 for job in jobs:
  if job['image_key'] in unique:unique[job['image_key']]['aliases'].extend(job['aliases'])
  else:unique[job['image_key']]=job
 jobs=list(unique.values())
 for job in jobs:
  job['vlen']=min(a['vlen'] for a in job['aliases'])
 save(HERE/('jobs_'+Path(args.plan).stem.lower()+'.json'),jobs)
 a=argparse.Namespace(ara_root=Path('/home/smitropoulos/ara_alnet'))
 a.llvm=a.ara_root/'install/riscv-llvm/bin';a.cc=a.llvm/'clang';a.fpga_runtime=ROOT/'conv/tilemind_prepared_20261113/runtime';a.spike_runtime=Path('/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime');a.out_dir=ROOT/'artifacts/operators/fpga_register_sweep_20261117';a.out_dir.mkdir(parents=True,exist_ok=True)
 a.runtime_hashes={str(p):sha(p) for folder in (a.fpga_runtime,a.spike_runtime) for p in folder.rglob('*') if p.is_file()}
 os.environ['PATH']=str(a.ara_root/'install/riscv-isa-sim/bin')+os.pathsep+os.environ.get('PATH','')
 a.lp64_objects,a.lp64_manifest=b.lp64.build(a,a.out_dir)
 results=[];failures=[]
 with ThreadPoolExecutor(max_workers=args.jobs) as pool:
  fs={pool.submit(b.build,a,j):j for j in jobs}
  for f in as_completed(fs):
   j=fs[f]
   try:results.append(f.result())
   except Exception as e:failures.append(dict(identity=j['identity'],image_key=j['image_key'],error=repr(e)));print('FAILED',failures[-1],flush=True)
   save(HERE/('BUILD_PROGRESS_'+Path(args.plan).stem+'.json'),dict(completed=len(results),failed=len(failures),total=len(jobs),failures=failures))
 save(HERE/('BUILT_'+Path(args.plan).stem+'.json'),dict(status='READY' if not failures else 'PARTIAL',images=results,failures=failures))
 print('DONE',len(results),'failed',len(failures),flush=True)
if __name__=='__main__':main()

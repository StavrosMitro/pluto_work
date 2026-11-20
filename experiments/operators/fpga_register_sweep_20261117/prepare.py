#!/usr/bin/env python3
"""Coroni builder: exact RVV objects, 3-dataset Spike, single-call FPGA image."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import gzip
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[2]
def load(name,path):
 spec=importlib.util.spec_from_file_location(name,path);m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m);return m
common=load('operator_common_build',ROOT/'conv/minivggnet/_shared/dweights/direct_gather/fpga_single_sweep/prepare.py')
engine=load('operator_common_audit',HERE.parent/'vggnet_20261116/rvv_check.py')
lp64=load('operator_lp64_runtime',HERE/'lp64_runtime.py')
sha=common.sha;save=common.save

def call(cmd,d,name,timeout=1200):
 with (d/name).open('w') as f:subprocess.run(list(map(str,cmd)),cwd=d,stdout=f,stderr=subprocess.STDOUT,check=True,timeout=timeout)

def audit(a,elf,binary,row):
 syms=common.symbols(a,elf)
 assert syms['_start'][0]==0x40000000 and syms['_stack_top'][0]==0x5ff00000 and syms['eoc_address_reg'][0]==0x5ffff010
 start,end=syms['__bss_start'][0],syms['timer'][0];assert start<end<0x4e000000
 ins=common.instructions(elf,syms,'main');cycles=[]
 for j,(pc,word,length) in enumerate(ins):
  if length==4 and word&0x7f==0x73 and (word>>20)&0xfff==0xc00:
   assert j and ins[j-1][1]&0x7f==0x0f,'Missing cycle fence';cycles.append(pc)
 sites=common.calls(ins,syms['kernel'][0]);assert len(cycles)==2 and len(sites)==1 and cycles[0]<sites[0]<cycles[1]
 with binary.open('rb') as f:
  for region in json.loads((common.HERE/'runtime_contract.json').read_text())['regions']:
   f.seek(region['address']-0x40000000);assert f.read(len(bytes.fromhex(region['bytes_hex'])))==bytes.fromhex(region['bytes_hex']),region['name']
 return dict(timer_reads=cycles,kernel_calls=sites,bss_start=start,bss_end=end,runtime_contract_pass=True)

def build(a,row):
 source=HERE/'inputs'/row['image_key'];d=a.out_dir/row['image_key'];d.mkdir(parents=True,exist_ok=True)
 for name,h in row['input_hashes'].items():assert sha(source/name)==h
 inputs=dict(files=row['input_hashes'],builder_sha256=sha(Path(__file__)),compiler_sha256=sha(a.cc),runtime=a.runtime_hashes,
             lp64_runtime_builder_sha256=sha(HERE/'lp64_runtime.py'),lp64_runtime_manifest_sha256=sha(a.lp64_manifest),
             flags={mode:common.flags(a,mode=='spike')+row.get('extra_flags',[]) for mode in ('fpga','spike')})
 final=d/'manifest.json'
 if final.exists():
  old=json.loads(final.read_text())
  if old['inputs']==inputs and sha(d/'study.bin.gz')==old['gzip_sha256']:
   old['aliases']=row['aliases'];save(final,old);print('REUSE',row['identity'],flush=True);return old
 for name in row['input_hashes']:shutil.copyfile(source/name,d/name)
 result=dict(image_key=row['image_key'],identity=row['identity'],aliases=row['aliases'],inputs=inputs,compile={})
 for mode in ('spike','fpga'):
  opts=common.flags(a,mode=='spike')+row.get('extra_flags',[])+['-DRVV_EXECUTION=1','-DAPPROX_EXP=1']
  call([a.cc,*opts,'-c','source.c','-o',mode+'.o'],d,mode+'_build.log')
  call([a.cc,*opts,'-S','source.c','-o',mode+'.s'],d,mode+'_asm_build.log')
  checked=engine.machine_audit((d/(mode+'.s')).read_text());assert not checked['compiler_vector_instructions_outside_asm'] and checked['vector_instruction_sites']
  call([a.llvm/'llvm-objdump','-d',mode+'.o'],d,mode+'_asm.txt')
  assert not re.search(r'\bv(?:s[1248]r|l[1248]re\d+)\.v',(d/(mode+'_asm.txt')).read_text()),'Vector spill'
  result['compile'][mode]=dict(checked,source_object_sha256=sha(d/(mode+'.o')),assembly_sha256=sha(d/(mode+'.s')))
  rt,ld,libs=common.runtime(a,mode=='spike')
  def link(driver,out):
   call([a.cc,*opts,'-fuse-ld=lld',*rt,driver,mode+'.o','expected.S','-static','-nostartfiles','-nostdlib','-Wl,--gc-sections','-T'+str(ld),*libs,'-o',out],d,out+'.link.log')
  if mode=='spike':link('driver.c','validation.elf')
  link('measurement.c',mode+'.elf')
 spike=a.ara_root/'install/riscv-isa-sim/bin/spike'
 def simulate(elf,name):call([spike,'-m128','--isa=rv64gcv_zfh','--varch=vlen:'+str(row['vlen'])+',elen:64',elf],d,name,1800)
 simulate('validation.elf','spike_validation.log');text=(d/'spike_validation.log').read_text()
 assert len(re.findall(r'CHECK data=\d bad=0',text))==3 and 'OPERATORS PASS' in text,text[-1500:]
 # Numerically test the actual soft-ABI FPGA object and its math libraries,
 # with a same-ABI HTIF runtime. The lp64d Spike compile alone cannot do this.
 opts=common.flags(a,False)+row.get('extra_flags',[])+['-UFPGA','-DSPIKE=1','-DRVV_EXECUTION=1','-DAPPROX_EXP=1']
 _,ld,_=common.runtime(a,True);_,_,libs=common.runtime(a,False)
 call([a.cc,*opts,'-fuse-ld=lld',*a.lp64_objects,'driver.c','fpga.o','expected.S',
       '-static','-nostartfiles','-nostdlib','-Wl,--gc-sections','-T'+str(ld),*libs,'-o','actual_fpga_object.elf'],d,'actual_fpga_object.link.log')
 simulate('actual_fpga_object.elf','actual_fpga_object.log');text=(d/'actual_fpga_object.log').read_text()
 assert len(re.findall(r'CHECK data=\d bad=0',text))==3 and 'OPERATORS PASS' in text,text[-1500:]
 simulate('spike.elf','spike_measurement.log');text=(d/'spike_measurement.log').read_text()
 records=re.findall(r'RESULT kernel=0 data=0 total=(\d+) outputs=(\d+) bad=(\d+)',text)
 assert len(records)==1 and int(records[0][1])==row['outputs'] and records[0][2]=='0' and 'CHECK PASS' in text,text
 binary=d/'study.bin';call([a.llvm/'llvm-objcopy','-O','binary','fpga.elf',binary],d,'objcopy.log')
 checked=audit(a,d/'fpga.elf',binary,row)
 with binary.open('rb') as src,gzip.open(d/'study.bin.gz','wb',compresslevel=3) as out:shutil.copyfileobj(src,out)
 result.update(status='READY',binary_sha256=sha(binary),gzip_sha256=sha(d/'study.bin.gz'),elf_sha256=sha(d/'fpga.elf'),
  compressed_binary=str(d/'study.bin.gz'),elf=str(d/'fpga.elf'),binary_bytes=binary.stat().st_size,
  outputs=row['outputs'],single_kernel=True,dataset=0,spike_measurement_pass=True,spike_validation_datasets=3,spike_vlen=row['vlen'],
  validation_sha256=sha(d/'spike_validation.log'),elf_audit=checked)
 result.update(spike_actual_fpga_object_pass=True,spike_actual_fpga_object_sha256=sha(d/'actual_fpga_object.log'),
               lp64_runtime_manifest_sha256=sha(a.lp64_manifest))
 save(final,result);print('READY_IMAGE',row['identity'],row['image_key'][:12],flush=True);return result

def main():
 p=argparse.ArgumentParser();p.add_argument('--jobs',type=int,default=12);p.add_argument('--only');p.add_argument('--jobs-file',type=Path,default=HERE/'inputs/jobs.json');a=p.parse_args();assert 1<=a.jobs<=30
 a.ara_root=Path('/home/smitropoulos/ara_alnet');a.llvm=a.ara_root/'install/riscv-llvm/bin';a.cc=a.llvm/'clang'
 a.fpga_runtime=ROOT/'conv/tilemind_prepared_20261113/runtime';a.spike_runtime=Path('/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime')
 a.out_dir=ROOT/'artifacts/operators/fpga_register_sweep_20261117';a.out_dir.mkdir(parents=True,exist_ok=True)
 os.environ['PATH']=str(a.ara_root/'install/riscv-isa-sim/bin')+os.pathsep+os.environ.get('PATH','')
 a.runtime_hashes={str(p):sha(p) for folder in (a.fpga_runtime,a.spike_runtime) for p in folder.rglob('*') if p.is_file()}
 a.lp64_objects,a.lp64_manifest=lp64.build(a,a.out_dir)
 rows=json.loads(a.jobs_file.read_text())
 if a.only:rows=[r for r in rows if a.only in r['identity']]
 with ThreadPoolExecutor(max_workers=a.jobs) as pool:results=list(pool.map(lambda r:build(a,r),rows))
 save(a.out_dir/('BUILT_'+a.only+'.json' if a.only else 'BUILT.json'),dict(status='READY',images=results))
 print('BUILT',len(results),flush=True)
if __name__=='__main__':main()

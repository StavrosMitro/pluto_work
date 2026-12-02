#!/usr/bin/env python3
"""Compile and execute the handwritten C; never generate RVV or a host model."""
from pathlib import Path
import argparse
import hashlib
import importlib.util
import json
import os
import re
import shutil
import subprocess
from types import SimpleNamespace
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]
SOURCE=ROOT/'operators/tilemind_flow/minivggnet/history/softmax'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def save(p,x):p.write_text(json.dumps(x,indent=2)+'\n')
def call(cmd,cwd,log,timeout=180):
 with (cwd/log).open('w') as f:subprocess.run(list(map(str,cmd)),cwd=cwd,stdout=f,stderr=subprocess.STDOUT,check=True,timeout=timeout)
def prepare():
 d=HERE/'inputs';d.mkdir(exist_ok=True)
 for name in ['scalar.c','simple.c']:shutil.copyfile(SOURCE/name,d/name)
 shutil.copyfile(HERE/'history/simple_before_register_path.c',d/'baseline_simple.c')
 (d/'baseline_wrapper.c').write_text('#include "baseline_simple.c"\nfloat run_rvv_memory(float *delta, const float *input, const int *labels, int units, int batch) { return cross_entropy_loss(delta, input, labels, units, batch); }\n')
 shutil.copyfile(HERE/'driver.c',d/'driver.c')
 # Test scaffolding copies the literal production asm block; it does not
 # lower scalar C or generate a different vector implementation.
 text=(SOURCE/'simple.c').read_text()
 matches=list(re.finditer(r'asm volatile\(\s*"vfmv\.v\.f v2,',text))
 assert len(matches)==1
 blocks=[text[m.start():text.index('"memory");',m.start())+len('"memory");')] for m in matches]
 constants=text[text.index('    /* Constants'):text.index('    for (int p =')]
 test='#include <stddef.h>\nvoid exp_assembly_under_test(float *output,const float *input,size_t count){\n'+constants
 test+='for(size_t i=0;i<count;){size_t vl;asm volatile("vsetvli %0,%1,e32,m1,ta,ma":"=r"(vl):"r"(count-i):"memory");\n'
 test+='asm volatile("vle32.v v1,(%0)"::"r"(input+i):"v1","memory");\n'+blocks[0]
 test+='\nasm volatile("vse32.v v1,(%0)"::"r"(output+i):"memory");i+=vl;}}\n'
 (d/'exp_assembly_under_test.c').write_text(test)
 shutil.copyfile(Path.home()/'ara/apps/exp/kernel/exp.h',d/'ara_exp_reference.h')
 for name in ['exp_oracle.c','exp_parity.c']:shutil.copyfile(HERE/name,d/name)
 save(d/'PARITY_BINDING.json',dict(production_source_sha256=sha(SOURCE/'simple.c'),
  asm_block_sha256=hashlib.sha256(blocks[0].encode()).hexdigest(),production_exp_blocks=1,
  intrinsic_header_sha256=sha(d/'ara_exp_reference.h')))
 (d/'wrapper.c').write_text('#include "simple.c"\nfloat run_rvv(float *delta, const float *input, const int *labels, int units, int batch) { return cross_entropy_loss(delta, input, labels, units, batch); }\n')
 call(['gcc','-std=gnu99','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-DNATIVE_ORACLE=1','driver.c','-lm','-o','oracle'],d,'native_build.log')
 call([d/'oracle',d/'expected.bin'],d,'native.log')
 (d/'expected.S').write_text('.section .rodata.expected,"a",@progbits\n.balign 128\n.global expected_data\nexpected_data:\n.incbin "expected.bin"\n')
 save(d/'INPUTS.json',{name:sha(d/name) for name in ['scalar.c','simple.c','driver.c','wrapper.c','expected.bin','expected.S',
  'exp_assembly_under_test.c','ara_exp_reference.h','exp_oracle.c','exp_parity.c','PARITY_BINDING.json']})
 manifest=json.loads((d/'INPUTS.json').read_text())
 manifest.update({name:sha(d/name) for name in ['baseline_simple.c','baseline_wrapper.c']})
 save(d/'INPUTS.json',manifest)
 print((d/'native.log').read_text())
def remote():
 spec=importlib.util.spec_from_file_location('compile_only',ROOT/'conv/tilemind_flow/minivggnet/_shared/dweights/direct_gather/fpga_single_sweep/prepare.py');common=importlib.util.module_from_spec(spec);spec.loader.exec_module(common)
 spec=importlib.util.spec_from_file_location('lp64_runtime',HERE.parent/'fpga_register_sweep_20261117/lp64_runtime.py');lp64=importlib.util.module_from_spec(spec);spec.loader.exec_module(lp64)
 src=HERE/'inputs';manifest=json.loads((src/'INPUTS.json').read_text())
 for name,h in manifest.items():assert sha(src/name)==h
 a=SimpleNamespace(ara_root=Path('/home/smitropoulos/ara_alnet'),fpga_runtime=ROOT/'tools/fpga/runtime',spike_runtime=Path('/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime'))
 a.llvm=a.ara_root/'install/riscv-llvm/bin';a.cc=a.llvm/'clang'
 root=ROOT/'artifacts/operators/softmax_manual_20261117';d=root/manifest['simple.c'];d.mkdir(parents=True,exist_ok=True)
 for name in manifest:shutil.copyfile(src/name,d/name)
 rt64,_=lp64.build(a,root)
 spike=a.ara_root/'install/riscv-isa-sim/bin/spike';os.environ['PATH']=str(spike.parent)+os.pathsep+os.environ.get('PATH','')
 checks=[];builds={}
 for mode in ['spike','fpga']:
  flags=common.flags(a,mode=='spike')
  call([a.cc,*flags,'-c','wrapper.c','-o',mode+'.o'],d,mode+'_build.log')
  extra=[]
  for name in ['exp_assembly_under_test','exp_oracle','exp_parity','baseline_wrapper']:
   obj=name+'_'+mode+'.o';call([a.cc,*flags,'-c',name+'.c','-o',obj],d,obj+'.log');extra.append(obj)
  call([a.cc,*flags,'-S','wrapper.c','-o',mode+'.s'],d,mode+'_assembly.log')
  call([a.llvm/'llvm-objdump','-d',mode+'.o'],d,mode+'_disassembly.txt')
  asm=(d/(mode+'.s')).read_text();inline=False;outside=[]
  for line in asm.splitlines():
   if '#APP' in line:inline=True
   elif '#NO_APP' in line:inline=False
   elif re.match(r'\s*v[a-z][a-z0-9]*(?:\.[a-z0-9]+)*\s+',line) and not inline:outside.append(line.strip())
  assert not outside,outside
  machine=(d/(mode+'_disassembly.txt')).read_text()
  assert not re.search(r'\b(?:vfdiv|vfrdiv|vid)\.',machine)
  assert not re.search(r'\bv(?:s[1248]r|l[1248]re\d+)\.v',machine)
  rt,ld,libs=common.runtime(a,mode=='spike')
  if mode=='fpga':rt=rt64
  driverflags=flags+['-UFPGA','-DSPIKE=1']
  call([a.cc,*driverflags,'-fuse-ld=lld',*rt,'driver.c',mode+'.o',*extra,'expected.S','-static','-nostartfiles','-nostdlib','-Wl,--gc-sections','-T'+str(a.spike_runtime/'test.ld'),*libs,'-o',mode+'.elf'],d,mode+'_link.log')
  builds[mode]=dict(object_sha256=sha(d/(mode+'.o')),outside_inline_asm=outside,vector_divide_or_index=False,vector_spills=False)
  for vlen in [512,1024,2048,4096]:
   name=mode+'_v'+str(vlen)+'.log'
   call([spike,'-m128','--isa=rv64gcv_zfh','--varch=vlen:'+str(vlen)+',elen:64',d/(mode+'.elf')],d,name,600)
   out=(d/name).read_text();parity=len(re.findall(r'EXP_PARITY mode=\d cases=18 bad=0 flags_bad=0',out))==5 and 'EXP_INTRINSIC_PARITY PASS' in out
   register_parity='REGISTER_MEMORY_PARITY cases=192 bad=0' in out
   passed=parity and register_parity and len(re.findall(r'CHECK data=\d cases=64 bad=0',out))==3 and 'SOFTMAX_MANUAL PASS' in out
   checks.append(dict(abi='lp64d' if mode=='spike' else 'lp64',vlen=vlen,status='PASS' if passed else 'FAIL',cases=192,register_path_bit_exact_with_memory_path=register_parity,exp_bit_exact_with_intrinsics=parity,rounding_modes=5,output=out));save(d/'CHECKS.json',dict(inputs=manifest,builds=builds,checks=checks))
   print(mode,vlen,'PASS' if passed else out,flush=True);assert passed
 print('ALL_CHECKS',str(d/'CHECKS.json'),flush=True)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('stage',choices=['prepare','remote']);a=p.parse_args();prepare() if a.stage=='prepare' else remote()

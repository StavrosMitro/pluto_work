#!/usr/bin/env python3
"""Execute the actual lp64 FPGA object/math libraries in a real lp64 Spike RT.
The FPGA startup/LLC protocol remains separately audited and exercised on HW.
"""
import importlib.util
from pathlib import Path
import json
import os
import subprocess
import argparse
HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('operator_builder',HERE/'prepare.py');m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
p=argparse.ArgumentParser();p.add_argument('--only',default='bn1_NCHW_inference');a=p.parse_args()
a.ara_root=Path('/home/smitropoulos/ara_alnet');a.llvm=a.ara_root/'install/riscv-llvm/bin';a.cc=a.llvm/'clang'
a.fpga_runtime=m.ROOT/'conv/tilemind_prepared_20261113/runtime';a.spike_runtime=Path('/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime')
os.environ['PATH']=str(a.ara_root/'install/riscv-isa-sim/bin')+os.pathsep+os.environ.get('PATH','')
root=m.ROOT/'artifacts/operators/fpga_register_sweep_20261117'
rt,runtime_manifest=m.lp64.build(a,root)
for manifest in sorted(root.glob('*/manifest.json')):
 row=json.loads(manifest.read_text())
 if row['identity']!=a.only:continue
 d=manifest.parent;flags=m.common.flags(a,False)+['-UFPGA','-DSPIKE=1','-DRVV_EXECUTION=1','-DAPPROX_EXP=1']
 _,ld,_=m.common.runtime(a,True);_,_,libs=m.common.runtime(a,False)
 command=[a.cc,*flags,'-fuse-ld=lld',*rt,'driver.c','fpga.o','expected.S','-static','-nostartfiles','-nostdlib','-Wl,--gc-sections','-T'+str(ld),*libs,'-o','spike_actual_fpga_object.elf']
 m.call(command,d,'spike_actual_fpga_object_link.log')
 log=d/'spike_actual_fpga_object.log'
 with log.open('w') as f:r=subprocess.run([str(a.ara_root/'install/riscv-isa-sim/bin/spike'),'-m128','--isa=rv64gcv_zfh','--varch=vlen:'+str(row['spike_vlen'])+',elen:64','spike_actual_fpga_object.elf'],cwd=d,stdout=f,stderr=subprocess.STDOUT,timeout=1800)
 print(row['identity'],d.name,'EXIT',r.returncode,log.read_text(),flush=True)

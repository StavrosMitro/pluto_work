"""Build a uniform lp64 Spike runtime; execute the unmodified FPGA object.

Only startup/HTIF transport differs from FPGA; kernel object and math libraries
are byte-identical to the FPGA measurement executable. No mixed ABI flags.
"""
import hashlib
import json
import os
from pathlib import Path
import subprocess

def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def build(a,root):
 folder=root/'spike_lp64_runtime';folder.mkdir(parents=True,exist_ok=True)
 common=a.ara_root/'apps/common';test=a.ara_root/'apps/riscv-tests/benchmarks/common'
 sources=[('crt',test/'crt.S'),('syscalls',test/'syscalls.c'),('util',common/'util.c'),('printf',common/'printf.c'),('serial',common/'serial.c')]
 flags=['-march=rv64imafc_zve64f','-mabi=lp64','-mno-relax','--sysroot='+str(a.ara_root/'install/riscv-llvm/riscv64-unknown-elf'),
  '-resource-dir='+str(a.fpga_runtime/'resource-dir'),'-mcmodel=medany','-O3','-fno-fast-math','-ffp-contract=off',
  '-fno-vectorize','-fno-slp-vectorize','-mno-implicit-float','-ffunction-sections','-fdata-sections','-DSPIKE=1',
  '-I'+str(a.fpga_runtime/'include'),'-I'+str(common),'-I'+str(test)]
 header_hashes={str(p):sha(p) for directory in (common,test) for p in directory.glob('*.h')}
 metadata=dict(abi='lp64',sources={str(p):sha(p) for _,p in sources},headers=header_hashes,compiler_sha256=sha(a.cc),flags=flags)
 manifest=folder/'MANIFEST.json';objects=[folder/(name+'.o') for name,_ in sources]
 if manifest.exists():
  old=json.loads(manifest.read_text())
  if all(old.get(k)==value for k,value in metadata.items()) and all(p.exists() and old['objects'][str(p)]==sha(p) for p in objects):return objects,manifest
 for (name,src),obj in zip(sources,objects):
  with (folder/(name+'.log')).open('w') as f:subprocess.run([str(a.cc),*flags,'-c',str(src),'-o',str(obj)],stdout=f,stderr=subprocess.STDOUT,check=True)
 metadata['objects']={str(p):sha(p) for p in objects};manifest.write_text(json.dumps(metadata,indent=2)+'\n');return objects,manifest

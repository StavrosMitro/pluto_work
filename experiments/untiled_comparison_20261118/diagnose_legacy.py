"""Coroni diagnostic clone; original binaries and measurements stay immutable."""
from pathlib import Path
import json,shutil,hashlib,sys,subprocess,os
import build_dense
b=build_dense.b;ROOT=build_dense.ROOT;HERE=build_dense.HERE
os.environ['PATH']='/home/smitropoulos/ara_alnet/install/riscv-isa-sim/bin:'+os.environ.get('PATH','')
key='9bc94e85f3687c82e409666a2153fb5c396bc96f85e1b48d73641e9bfa115a90'
d=ROOT/'artifacts/operators/fpga_register_sweep_20261117'/key
nm=subprocess.check_output(['/home/smitropoulos/ara_alnet/install/riscv-llvm/bin/llvm-nm','-n',str(d/'validation.elf')],text=True)
for line in nm.splitlines():
 if line.endswith(' handle_trap'):address=line.split()[0];break
else:raise RuntimeError('No trap symbol')
cmd=HERE/'legacy_trap_commands.txt';cmd.write_text('until pc 0 0x'+address+'\nreg 0 mcause\nreg 0 mepc\nreg 0 mtval\nq\n')
with (HERE/'legacy_trap_debug.log').open('w') as f:
 subprocess.run(['/home/smitropoulos/ara_alnet/install/riscv-isa-sim/bin/spike','-d','--debug-cmd='+str(cmd),'-m128','--isa=rv64gcv_zfh','--varch=vlen:1024,elen:64',str(d/'validation.elf')],stdout=f,stderr=subprocess.STDOUT,timeout=300)
print((HERE/'legacy_trap_debug.log').read_text()[-2500:])

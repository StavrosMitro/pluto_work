#!/usr/bin/env python3
"""Run the TU/ordered-reduction/same-VL ReLU ISA regression on coroni."""
import json,os,subprocess
from pathlib import Path
here=Path(__file__).resolve().parent
report=json.loads((here.parent/'validation_simple_placement/CHECKS.json').read_text())
command=report['checks'][0]['link']['command']
command=[x for x in command if x!='expected.S']
command=['tu_reduction.c' if x=='spike.c' else 'tu.elf' if x=='spike.elf' else x for x in command]
if '-mno-implicit-float'not in command:
    command[1:1]=['-mllvm','-scalable-vectorization=off','-mllvm','-riscv-v-vector-bits-min=0','-mno-implicit-float']
r=subprocess.run(command,cwd=here,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,universal_newlines=True)
(here/'tu_build.log').write_text(r.stdout)
assert r.returncode==0,r.stdout
binary=Path('/home/smitropoulos/ara_alnet/install/riscv-isa-sim/bin')
env=dict(os.environ,PATH=str(binary)+':'+os.environ.get('PATH',''))
cmd=[str(binary/'spike'),'-m128','--isa=rv64gcv_zfh','--varch=vlen:512,elen:64',str(here/'tu.elf')]
r=subprocess.run(cmd,cwd=here,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,universal_newlines=True,timeout=60)
result=dict(status='PASS' if r.returncode==0 and 'TU_REDUCTION_RELU_PASS'in r.stdout else 'FAIL',
            command=cmd,compile_command=command,exit_code=r.returncode,output=r.stdout)
(here/'TU_CHECK.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result))

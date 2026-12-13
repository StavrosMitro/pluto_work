from pathlib import Path
import re
import resource
import subprocess
from experiment import DIR, source, run_check

path=DIR/'hybrid_mean'
path.mkdir()
resource.setrlimit(resource.RLIMIT_CORE,(0,0))
group='    {\n#pragma scop\n'
program=source('shaped_three_regions')
start=program.index(group)
between=program.index(group,start+len(group))
last=program.index(group,between+len(group))
normalization=program[last:]
convolution=program[start:between]
statistics=program[between:last]
variance=statistics.index('    for (int k = 0; k < 64; ++k)', statistics.index('mean[k] = sum[k]')+1)
statistics=group+statistics[variance:]
initial_sum='    for (int k = 0; k < 64; ++k)\n        sum[k] = 0.0f;\n\n'
commit_mean='\n    for (int k = 0; k < 64; ++k)\n        mean[k] = sum[k] * (1.0f / 8192);\n\n'
scop_shell=program[:start]+initial_sum+convolution+commit_mean+statistics+normalization
(path/'pluto_input.c').write_text(scop_shell)
flags='--pet --tile --determine-tile-size --cache-size=2097152 --data-element-size=4 --coeff-bound=2048 --maxfuse --intratileopt --prevector --noparallel --nodiamond-tile --nounrolljam --debug'.split()
command=['/home/stavros/pluto/polycc','pluto_input.c',*flags,'-o','tiled_pluto.c']
(path/'command.txt').write_text(' '.join(command)+'\n')
with (path/'pluto.log').open('w') as log:
    subprocess.run(command,cwd=path,stdout=log,stderr=subprocess.STDOUT,timeout=40,check=True)
generated=(path/'tiled_pluto.c').read_text()
result=re.compile(r'(?m)^([ \t]*)(R\[t\d+\]\[t\d+\]\[(t\d+)\]) = [^\n]*$')
generated,count=result.subn(lambda m:m[0]+f'\n{m[1]}sum[{m[3]}] += {m[2]};',generated)
assert count==1
(path/'tiled.c').write_text(generated)
source_epilogue=re.compile(r'(?m)^([ \t]*)R\[p\]\[w\]\[k\] = [^\n]*$')
patched,count=source_epilogue.subn(lambda m:m[0]+'\n'+m[1]+'sum[k] += R[p][w][k];',scop_shell)
assert count==1
(path/'scalar.c').write_text(patched)
run_check('hybrid_mean',path,DIR/'reference.c',path/'tiled.c')

from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import resource
import re
import shlex
import subprocess
import sys

HERE=Path(__file__).parent
sys.path.insert(0,'/tmp/pluto-flow-joined.ZWbK2JAG')
from verify import verify
from sweep import ROOT

REL=Path('conv/pluto_flow/minivggnet/conv2_2/fwd_fused_conv_relu/NHWC')
SOURCE=(Path('/tmp/pluto-flow-spatial.bbHSsJpl/nh_with_reduction')/REL/'scalar.c').read_text()
FLAGS=shlex.split((ROOT/REL/'pluto_command.txt').read_text().replace('\\\n',' '))
FLAGS.insert(-2,'--debug')

def source_for(kind):
    if kind=='separate_source_relu':
        return SOURCE
    scoped=SOURCE.index('#pragma scop')
    second=SOURCE.index('\n    for (int p', SOURCE.index('O[p][w][k] +=',scoped))
    relu=re.search(r'^\s*R\[p\].*;$',SOURCE[second:],re.M)[0].strip()
    first=SOURCE[:second].rstrip()
    if kind=='after_q':
        pos=first.rindex('}')
        return first[:pos]+'    '+relu+'\n                }\n#pragma endscop\n}\n'
    assert kind=='at_last_q'
    q=first.index('for (int q',scoped)
    first=first[:q]+first[q:].replace('++q)\n','++q) {\n',1)
    pos=first.rindex('}')
    return first[:pos]+'        if (q == 575)\n                            '+relu+'\n                    }\n                }\n#pragma endscop\n}\n'

def run(kind):
    path=HERE/kind
    path.mkdir()
    (path/'scalar.c').write_text(source_for(kind))
    (path/'command.txt').write_text(shlex.join(FLAGS)+'\n')
    with (path/'pluto.log').open('w') as log:
        proc=subprocess.run(FLAGS,cwd=path,stdout=log,stderr=subprocess.STDOUT,timeout=60)
    print(kind,'pluto',proc.returncode,sep='\t',flush=True)
    if proc.returncode==0:
        verify((kind,REL,path,path/'tiled.c',path/'scalar.c'))

if __name__=='__main__':
    resource.setrlimit(resource.RLIMIT_CORE,(0,0))
    with ThreadPoolExecutor(max_workers=3) as pool:
        list(pool.map(run,('separate_source_relu','after_q','at_last_q')))

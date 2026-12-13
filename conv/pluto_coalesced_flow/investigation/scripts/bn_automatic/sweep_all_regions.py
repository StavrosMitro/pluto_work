from concurrent.futures import ThreadPoolExecutor
from itertools import product
from pathlib import Path
import math
import re
import resource
import subprocess
import sys
import traceback

DIR=Path(__file__).parent
PREV=Path('/tmp/pluto-conv-relu-bn.ZnSZMcP1')
sys.path.insert(0,str(PREV))
from experiment import COMMON, STORE_MEAN, VARIANCE_COMMIT, NORMALIZE, run_check

REFERENCE=PREV/'reference.c'
OPT='--pet --tile --determine-tile-size --cache-size=2097152 --data-element-size=4 --intratileopt --prevector --noparallel --nodiamond-tile --nounrolljam'.split()

def begin_scop(body):
    return '    {\n#pragma scop\n'+body+'#pragma endscop\n    }\n'

def shape(body):
    return (body.replace('for (int j = 0; j < 8192; ++j)',
                         'for (int p = 0; p < 512; ++p)\n            for (int w = 0; w < 16; ++w)')
                .replace('j == 0', 'p == 0 && w == 0').replace('j == 8191', 'p == 511 && w == 15')
                .replace('R[j][k]', 'R[p][w][k]').replace('[j]', '[16*p + w]'))

def source(form, order, spatial):
    head=COMMON+'void forward_block(void)\n{\n'
    if spatial=='pw':
        head=head.replace('R[8192][64]', 'R[512][16][64]')
        pix='    for (int p = 0; p < 512; ++p)\n        for (int w = 0; w < 16; ++w)\n'
        o,r='O[p][w][k]','R[p][w][k]'
        prod='I[p/16][p%16 + q/192][w + (q/64)%3][q%64] * W[q/192][(q/64)%3][q%64][k]'
        first='p == 0 && w == 0'
    else:
        head=head.replace('O[512][16][64]', 'O[8192][64]')
        pix='    for (int j = 0; j < 8192; ++j)\n'
        o,r='O[j][k]','R[j][k]'
        prod='I[j/256][(j/16)%16 + q/192][j%16 + (q/64)%3][q%64] * W[q/192][(q/64)%3][q%64][k]'
        first='j == 0'
    conv=pix
    if order=='qk':
        conv+='            for (int q = 0; q < 576; ++q)\n                for (int k = 0; k < 64; ++k) {\n'
        conv+=f'                    if (q == 0) {o} = bias[k];\n'
    else:
        conv+=f'            for (int k = 0; k < 64; ++k) {{\n                {o} = bias[k];\n'
        conv+='                for (int q = 0; q < 576; ++q) {\n'
    value=f'({o} > 0.0f ? {o} : 0.0f)'
    carry=f'(({first}) ? 0.0f : sum[k])'
    if form=='plain':
        conv+=f'                    {o} += {prod};\n                    if (q == 575) {{\n'
        conv+=f'                        {r} = {value};\n                        sum[k] = {carry} + {r};\n                    }}\n'
    elif form=='duplicate':
        conv+=f'                    {o} += {prod};\n                    if (q == 575) {{\n'
        conv+=f'                        {r} = {value};\n                        sum[k] = {carry} + {value};\n                    }}\n'
    elif form=='nested':
        conv+=f'                    {o} += {prod};\n                    if (q == 575)\n'
        conv+=f'                        sum[k] = {carry} + ({r} = {value});\n'
    elif form=='packed':
        conv+=f'                    if (q < 575)\n                        {o} += {prod};\n'
        conv+=f'                    else\n                        ({o} += {prod},\n'
        conv+=f'                         {r} = {value},\n                         sum[k] = {carry} + {r});\n'
    elif form=='local':
        conv+=f'                    if (q < 575)\n                        {o} += {prod};\n'
        conv+=f'                    else {{\n                        const float last = {o} + {prod};\n'
        conv+='                        const float activated = last > 0.0f ? last : 0.0f;\n'
        conv+=f'                        {o} = last;\n                        {r} = activated;\n'
        conv+=f'                        sum[k] = {carry} + activated;\n                    }}\n'
    elif form=='single_stmt':
        conv+=f'                    if (q < 575)\n                        {o} += {prod};\n'
        conv+=f'                    else\n                        sum[k] = {carry} + ({r} = (({o} += {prod}) > 0.0f ? {o} : 0.0f));\n'
    else:
        raise ValueError(form)
    conv+= '                }\n' if order=='qk' else '                }\n            }\n'
    stats,norm=VARIANCE_COMMIT,NORMALIZE
    if spatial=='pw':
        stats,norm=shape(stats),shape(norm)
    return head+begin_scop(conv)+begin_scop(STORE_MEAN)+begin_scop(stats)+begin_scop(norm)+'}\n'

def single_case(job):
    form,order,spatial,config=job
    label='_'.join(job)
    directory=DIR/label
    directory.mkdir(exist_ok=True)
    (directory/'scalar.c').write_text(source(form,order,spatial))
    if config=='normal':
        extra=['--coeff-bound=2048','--maxfuse']
    elif config=='tight':
        extra=['--coeff-bound=1','--maxfuse']
    elif config in ('bound2','bound4','bound8'):
        extra=['--coeff-bound='+config[5:],'--maxfuse']
    elif config=='smart':
        extra=['--coeff-bound=2048','--smartfuse']
    elif config=='last':
        extra=['--coeff-bound=2048','--maxfuse','--lastwriter']
    elif config=='identity':
        extra=['--identity']
    elif config=='nofuse':
        extra=['--coeff-bound=2048','--nofuse']
    elif config=='iss':
        extra=['--coeff-bound=2048','--maxfuse','--iss']
    elif config=='last_iss':
        extra=['--coeff-bound=2048','--maxfuse','--lastwriter','--iss']
    elif config=='last_nodepbound':
        extra=['--coeff-bound=2048','--maxfuse','--lastwriter','--nodepbound']
    elif config=='last_nointra':
        extra=['--coeff-bound=2048','--maxfuse','--lastwriter','--nointratileopt']
    else:
        raise ValueError(config)
    cmd=['/home/stavros/pluto/polycc','scalar.c',*OPT,*extra,'--debug','-o','tiled.c']
    (directory/'command.txt').write_text(' '.join(cmd)+'\n')
    with (directory/'pluto.log').open('w') as stream:
        try:
            rc=subprocess.run(cmd,cwd=directory,stdout=stream,stderr=subprocess.STDOUT,timeout=22).returncode
        except subprocess.TimeoutExpired:
            rc=124
    (directory/'returncode').write_text(f'{rc}\n')
    print(f'{label}\tpluto\t{rc}',flush=True)
    if rc!=0:
        return
    try:
        run_check(label,directory,REFERENCE,directory/'tiled.c')
    except Exception:
        (directory/'harness_error.log').write_text(traceback.format_exc())

if __name__=='__main__':
    resource.setrlimit(resource.RLIMIT_CORE,(0,0))
    resource.setrlimit(resource.RLIMIT_AS,(2_147_483_648,2_147_483_648))
    jobs=list(product(('plain','duplicate','nested','packed','single_stmt'),('qk','kq'),('pw',),('normal',)))
    jobs+=list(product(('plain','nested','packed'),('qk',),('pw',),('tight','smart','last','identity','nofuse')))
    jobs+=list(product(('plain','nested','packed'),('qk',),('j',),('normal','tight','identity')))
    with ThreadPoolExecutor(max_workers=5) as pool:
        list(pool.map(single_case,jobs))

from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import resource
import subprocess
import sys
import traceback

DIR=Path(__file__).parent
PREV=Path('/tmp/pluto-conv-relu-bn.ZnSZMcP1')
sys.path.insert(0,'/tmp/pluto-flow-joined.ZWbK2JAG')
from verify import driver

OLD=Path('/tmp/pluto-bn-automatic.Lb9HwVni/all_regions/single_stmt_qk_pw_tight/scalar.c')
DEFS='float P[256][8][64];\nint PI[256][8][64];\n\n'
OPT='--pet --tile --determine-tile-size --cache-size=2097152 --data-element-size=4 --intratileopt --prevector --noparallel --nodiamond-tile --nounrolljam --debug'.split()

def scop(body):
    return '    {\n#pragma scop\n'+body+'#pragma endscop\n    }\n'

def pool(norm, expression=False):
    loops='''    for (int p = 0; p < 256; ++p)
        for (int x = 0; x < 8; ++x)
            for (int k = 0; k < 64; ++k) {
'''
    values=[]
    code=[]
    out='P[p][x][k]'
    idx='PI[p][x][k]'
    for dy,dx in ((0,0),(0,1),(1,0),(1,1)):
        site=f'32*p + 16*{dy} + 2*x + {dx}'
        write=f'Y[{site}][k]'
        values.append(write)
        if norm:
            xn=f'XN[{site}][k]'
            code.extend((f'{xn} = (R[2*p + {dy}][2*x + {dx}][k] - mean[k]) * inv[k];',
                         f'{write} = bn_gamma[k] * {xn} + bn_beta[k];'))
    if expression:
        peak=values[0]
        id_expr='0'
        for i,v in enumerate(values[1:],1):
            id_expr=f'({v} > {peak} ? {i} : {id_expr})'
            peak=f'({v} > {peak} ? {v} : {peak})'
        code.extend((f'{out} = {peak};',f'{idx} = {id_expr};'))
    else:
        code.extend((f'{out} = {values[0]};',f'{idx} = 0;'))
        for i,v in enumerate(values[1:],1):
            code.extend((f'{idx} = {v} > {out} ? {i} : {idx};',f'{out} = {v} > {out} ? {v} : {out};'))
    return loops+''.join('                '+line+'\n' for line in code)+'            }\n'

def reference():
    lead=(PREV/'reference.c').read_text().replace('void forward_block', DEFS+'void forward_block').rstrip()[:-1]
    pool_ref='''    for (int p = 0; p < 256; ++p)
        for (int x = 0; x < 8; ++x)
            for (int k = 0; k < 64; ++k) {
                int top_left = 32*p + 2*x;
                float best = Y[top_left][k];
                int position = 0;
                for (int j = 1; j < 4; ++j) {
                    float v = Y[top_left + 16*(j/2) + j%2][k];
                    if (v > best) {
                        best = v;
                        position = j;
                    }
                }
                P[p][x][k] = best;
                PI[p][x][k] = position;
            }
'''
    return lead+pool_ref+'}\n'

def source(mode):
    lead=OLD.read_text().replace('void forward_block',DEFS+'void forward_block').rstrip()[:-1]
    head,last=lead.rsplit('    {\n#pragma scop\n',1)
    normalize=last.split('#pragma endscop')[0]
    if mode=='separated':
        return lead+scop(pool(False))+'}\n'
    if mode=='common':
        return head+scop(normalize+pool(False))+'}\n'
    if mode=='window':
        return head+scop(pool(True))+'}\n'
    if mode=='window_expr':
        return head+scop(pool(True,True))+'}\n'
    raise ValueError(mode)

def tie_test(main):
    tie='''        /* Dataset 2 produces constant features over every 2x2 window. */
        if (dataset == 2) {
            memset(ref_W, 0, sizeof ref_W);
            memset(out_W, 0, sizeof out_W);
        }
'''
    argmax='''        if (dataset == 2)
            for (int p = 0; p < 256; ++p)
                for (int x = 0; x < 8; ++x)
                    for (int k = 0; k < 64; ++k)
                        if (out_PI[p][x][k] != 0) {
                            puts("FAIL first-maximum tie rule");
                            return 1;
                        }
'''
    return main.replace('        ref_forward_block();',tie+'        ref_forward_block();').replace(
        '        out_forward_block();', '        out_forward_block();\n'+argmax)

def check(directory, candidate, use_fma=False):
    original=DIR/'reference.c'
    model,refs,outs=driver(original,directory/'scalar.c')
    folder=directory/('contract_check' if use_fma else 'check')
    folder.mkdir(exist_ok=True)
    (folder/'driver.c').write_text(tie_test(model))
    opts=['-std=gnu11','-O3','-fno-fast-math','-fno-common','-ffp-contract='+('fast' if use_fma else 'off')]
    if use_fma:
        opts+=['-march=native']
    with (folder/'check.log').open('w') as stream:
        try:
            for src,names,prefix in ((original,refs,'ref_'),(candidate,outs,'out_')):
                subprocess.run(['cc',*opts,*(f'-D{k}={prefix}{k}' for k in sorted(names)),'-c',src,'-o',
                                folder/(prefix+'.o')],check=True,stdout=stream,stderr=subprocess.STDOUT,timeout=60)
            subprocess.run(['cc',*opts,folder/'driver.c',folder/'ref_.o',folder/'out_.o','-lm','-o',
                            folder/'run'],check=True,stdout=stream,stderr=subprocess.STDOUT,timeout=60)
            rc=subprocess.run([folder/'run'],stdout=stream,stderr=subprocess.STDOUT,timeout=60).returncode
        except subprocess.CalledProcessError:
            rc=2
    (folder/'status').write_text(f'{rc}\n')
    return rc

def run(job):
    mode,config=job
    group=DIR/f'{mode}_{config}'
    group.mkdir(exist_ok=True)
    (group/'scalar.c').write_text(source(mode))
    flags=['--coeff-bound=1','--maxfuse'] if config=='tight' else ['--coeff-bound=2048','--maxfuse','--lastwriter']
    cmd=['/home/stavros/pluto/polycc','scalar.c',*OPT,*flags,'-o','tiled.c']
    (group/'command.txt').write_text(' '.join(cmd)+'\n')
    with (group/'pluto.log').open('w') as log:
        try:
            rc=subprocess.run(cmd,cwd=group,stdout=log,stderr=subprocess.STDOUT,timeout=40).returncode
        except subprocess.TimeoutExpired:
            rc=124
    print(f'{group.name}\tpluto\t{rc}',flush=True)
    (group/'returncode').write_text(f'{rc}\n')
    if rc!=0:
        return
    try:
        ret=check(group,group/'tiled.c')
        print(f'{group.name}\tbitwise\t{ret}',flush=True)
    except Exception:
        (group/'harness_error.log').write_text(traceback.format_exc())

if __name__=='__main__':
    resource.setrlimit(resource.RLIMIT_CORE,(0,0))
    resource.setrlimit(resource.RLIMIT_AS,(2_147_483_648,2_147_483_648))
    (DIR/'reference.c').write_text(reference())
    jobs=[('separated','tight'),('common','tight'),('window','tight'),('window_expr','tight'),('window','last')]
    with ThreadPoolExecutor(max_workers=4) as thread:
        list(thread.map(run,jobs))

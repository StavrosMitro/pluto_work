#!/usr/bin/env python3
"""Independent original-source oracle and generated scalar/host checks."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import shutil
import subprocess
import suite as s


def snapshot():
    folder = s.HERE / 'reference'
    folder.mkdir(exist_ok=True)
    for name in ['batchnorm_layer.c', 'batchnorm_layer.h', 'maxpooling_layer.c', 'maxpooling_layer.h']:
        source = s.SOURCE / 'kernel' / name
        shutil.copyfile(source, folder / name)
    s.write(folder / 'SNAPSHOT.json', {name: s.sha(folder / name)
        for name in ['batchnorm_layer.c', 'batchnorm_layer.h', 'maxpooling_layer.c', 'maxpooling_layer.h']})


def driver(row, candidate):
    c, h = row['channels'], row['height']
    spatial = h * h
    nhwc = row['layout'] != 'NCHW'
    total = s.B * c * spatial
    out = total // 4 if row['family'] == 'maxpool' else total
    # Candidate arrays and kernel are visible with their actual shaped types.
    head = '''#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
''' + '#include "' + str(candidate) + '"\n'
    if row['family'] in ('batchnorm', 'maxpool'):
        name = 'batchnorm' if row['family'] == 'batchnorm' else 'maxpooling'
        head += '#ifndef RVV_EXECUTION\n#define ARA_LINUX 1\n#define printf_ printf\n#include "' + str(s.HERE / 'reference' / (name + '_layer.c')) + '"\n#endif\n'
    head += f'''#define N {s.B}
#define C {c}
#define H {h}
#define S {spatial}
#define ELEMENTS {total}
#define OUTPUTS {out}
static float ri[ELEMENTS],ry[ELEMENTS],rxn[ELEMENTS],rdy[ELEMENTS],rdx[ELEMENTS],rdxn[ELEMENTS];
static float rg[C],rb[C],rm[C],rv[C],rrm[C],rrv[C],rdg[C],rdb[C],rs1[C],rs2[C];
static float re[ELEMENTS],rmaximum[N],rtotal[N],rdot[N],rloss[N];
static size_t physical(int n,int c,int z,int spatial){{
return {('(size_t)n*spatial*C+(size_t)z*C+c' if nhwc else '((size_t)n*C+c)*spatial+z')};}}
static uint32_t bits(float x){{uint32_t b;memcpy(&b,&x,4);return b;}}
static void initialize(int data){{
for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int z=0;z<S;z++){{
size_t k=((size_t)n*C+c)*S+z, p=physical(n,c,z,S);
float value=data==0?(float)(c%7-3)*0.25f:data==1?(float)((n*17+c*11+z*7)%127-63)*0.03125f:1000.0f+(float)((n+c+z)%7-3)*0.0625f;
ri[k]=((float*)I)[p]=value;
rdx[k]={('((float*)DX)[p]=' if 'DX' in row['arrays'] else '')}(float)((int)(k%7)-3)*0.0625f;
{('rdy[k]=((float*)DY)[p]=(float)((int)(k%17)-8)*0.0625f;' if row['family']!='maxpool' else '')}
{('rxn[k]=((float*)Xnorm)[p]=(float)((int)(k%23)-11)*0.125f;' if 'Xnorm' in row['arrays'] else '')}
}}
'''
    if row['family'] == 'batchnorm':
        head += '''for(int c=0;c<C;c++){
rg[c]=bn_gamma[c]=(float)(c%7-3)*0.25f;rb[c]=bn_beta[c]=(float)(c%5-2)*0.125f;
rm[c]=bn_mean[c]=-0.25f;rv[c]=bn_var[c]=0.5f+(float)(c%13)*0.0625f;
rrm[c]=running_mean[c]=(float)(c%11-5)*0.25f;rrv[c]=running_var[c]=1.0f+(float)(c%7)*0.125f;
rdg[c]=DG[c]=77.0f;rdb[c]=DB[c]=-77.0f;S1[c]=S2[c]=17.0f;
}
for(size_t k=0;k<ELEMENTS;k++)((float*)Y)[k]=ry[k]=9.0f;
'''
    elif row['family'] == 'maxpool':
        head += '''for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int z=0;z<S;z++){
size_t k=((size_t)n*C+c)*S+z,p=physical(n,c,z,S);
ri[k]=((float*)I)[p]=data==0?2.0f:data==1?(float)((n*13+c*7+z*5)%19-9): -2000000.0f;
}
for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int z=0;z<S/4;z++){
size_t k=((size_t)n*C+c)*(S/4)+z,p=physical(n,c,z,S/4);
rdy[k]=((float*)DY)[p]=(float)((int)(k%11)-5)*0.125f;
}
'''
    else:
        head += '''for(int n=0;n<N;n++){
labels[n]=(n*13+data*7)%C;
float maxv=-INFINITY,denom=0;
for(int i=0;i<C;i++){float v=data==0?0.0f:data==1?(float)((n*17+i*7)%127-63)*0.125f:(float)((i*31+n*7)%2001-1000);I[n][i]=ri[n*C+i]=v;if(v>maxv)maxv=v;}
for(int i=0;i<C;i++)denom+=expf(I[n][i]-maxv);
for(int i=0;i<C;i++){ry[n*C+i]=Y[n][i]=expf(I[n][i]-maxv)/denom;
DY[n][i]=rdy[n*C+i]=(float)((i*3+n*7)%17-8)*0.0625f;}
'''
        if 'onehot' in row['arrays']:
            head += 'for(int i=0;i<C;i++)onehot[n][i]=(i==labels[n]?1.0f:0.0f);\n'
        head += '}\n'
    head += '}\n#ifndef RVV_EXECUTION\nstatic void oracle(void){\n'
    if row['family'] == 'batchnorm':
        training = row['mode'] == 'training'
        head += f'''batch_norm_op op={{0}};
op.input=ri;op.output=ry;op.d_input=rdx;op.d_output=rdy;op.x_norm=rxn;
op.gamma=rg;op.beta=rb;op.avg=rm;op.var=rv;op.running_mean=rrm;op.running_var=rrv;
op.d_gamma=rdg;op.d_beta=rdb;op.channels=C;op.spatial_size=S;op.units=C*S;op.batchsize=N;op.is_training={int(training)};
bn_workspace ws={{rdxn,ELEMENTS,rs1,rs2,C}};batch_norm_bind_workspace(&ws);
'''
        head += ('batch_norm_op_forward(&op);' if row['mode'] in ('training', 'inference') else
                 'batch_norm_op_backward_full(&op);' if row['mode'] == 'backward_full' else 'batch_norm_op_backward_input_only(&op);')
    elif row['family'] == 'maxpool':
        head += '''max_pooling_op op={0};op.input=ri;op.output=ry;op.d_input=rdx;op.d_output=rdy;
op.channels=C;op.kernel_size=2;op.stride=2;op.in_w=op.in_h=H;op.out_w=op.out_h=H/2;
op.in_units=C*S;op.out_units=C*S/4;op.batchsize=N;
'''
        head += 'max_pooling_op_' + row['mode'] + '(&op);'
    elif row['mode'] == 'forward':
        head += '''for(int n=0;n<N;n++){
rmaximum[n]=ri[n*C];for(int i=1;i<C;i++)if(ri[n*C+i]>rmaximum[n])rmaximum[n]=ri[n*C+i];
rtotal[n]=0;for(int i=0;i<C;i++){re[n*C+i]=expf(ri[n*C+i]-rmaximum[n]);rtotal[n]+=re[n*C+i];}
for(int i=0;i<C;i++)ry[n*C+i]=re[n*C+i]/rtotal[n];}
'''
    elif row['mode'] == 'backward':
        head += '''for(int n=0;n<N;n++){float d=0;for(int i=0;i<C;i++)d+=rdy[n*C+i]*ry[n*C+i];rdot[n]=d;
for(int i=0;i<C;i++)rdx[n*C+i]=ry[n*C+i]*(rdy[n*C+i]-d);}
'''
    else:
        head += '''for(int n=0;n<N;n++){rloss[n]=-logf(ry[n*C+labels[n]]);
for(int i=0;i<C;i++)rdx[n*C+i]=(ry[n*C+i]-(i==labels[n]?1.0f:0.0f))*(1.0f/N);}
'''
    head += '}\n#endif\n'
    mappings = {'Y': 'ry', 'Xnorm': 'rxn', 'DX': 'rdx', 'DXnorm': 'rdxn', 'DG': 'rdg', 'DB': 'rdb',
        'S1': 'rs1', 'S2': 'rs2', 'bn_mean': 'rm', 'bn_var': 'rv', 'running_mean': 'rrm', 'running_var': 'rrv',
        'E': 're', 'maximum': 'rmaximum', 'total': 'rtotal', 'dot': 'rdot', 'loss': 'rloss'}
    head += '''#ifdef RVV_EXECUTION
extern const unsigned char expected_data[];
static size_t expected_offset;
#endif
int main(int argc,char **argv){int failures=0;
#ifndef RVV_EXECUTION
FILE *dump=argc>1?fopen(argv[1],"wb"):NULL;
FILE *inputs=argc>2?fopen(argv[2],"wb"):NULL;
#endif
for(int data=0;data<3;data++){initialize(data);
'''
    if row['family'] == 'softmax':
        head += '#ifndef RVV_EXECUTION\n'
        for a in row['arrays']:
            head += f'if(inputs)fwrite({a},1,sizeof({a}),inputs);\n'
        head += '#endif\n'
    head += '''
#ifndef RVV_EXECUTION
oracle();
#endif
kernel();int bad=0;float max_abs=0;
'''
    for a in row['observed']:
        shape = row['arrays'][a][1]
        count = 1
        for d in shape: count *= d
        is_tensor = len(shape) == 4
        pool_s = spatial // 4 if a == 'Y' and row['family'] == 'maxpool' else spatial
        lookup = (f'physical((int)(k/({c}*{pool_s})),(int)((k/{pool_s})%{c}),(int)(k%{pool_s}),{pool_s})'
                  if is_tensor else 'k')
        head += f'''for(size_t k=0;k<{count};k++){{size_t p={lookup};float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want={mappings[a]}[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*){a})[p];float error=fabsf(got-want);if(error>max_abs)max_abs=error;
'''
        if row['family'] == 'softmax' and row['mode'] == 'forward':
            head += '#ifdef APPROX_EXP\nif(!isfinite(got)||error>2.0e-6f+2.0e-6f*fabsf(want))bad++;\n#else\nif(bits(got)!=bits(want))bad++;\n#endif\n'
        else: head += 'if(bits(got)!=bits(want))bad++;\n'
        head += '}\n'
    head += '''printf("CHECK data=%d bad=%d max_abs_ppb=%d\\n",data,bad,(int)(max_abs*1e9f));failures+=bad;
}
#ifndef RVV_EXECUTION
if(dump)fclose(dump);
if(inputs)fclose(inputs);
#endif
printf("OPERATORS %s\\n",failures?"FAIL":"PASS");return failures?1:0;}
'''
    return head


def one(job):
    row, stage = job
    folder = s.ROOT / row['directory']
    candidate = folder / {'scalar': 'scalar.c', 'fused': 'fused.c', 'maxfuse': 'pluto_maxfuse.c', 'tiled': 'tiled.c', 'host': 'host_model.c'}[stage]
    target = s.HERE / 'validation' / row['identity'] / stage
    target.mkdir(parents=True, exist_ok=True)
    text = driver(row, candidate)
    (target / 'check.c').write_text(text)
    cmd = ['gcc', '-O2', '-fno-fast-math', '-ffp-contract=off', '-fno-tree-vectorize',
           '-fsanitize=bounds', '-fno-sanitize-recover=bounds', '-std=gnu99']
    if stage == 'host': cmd += ['-DFUSION_HOST=1', '-DFUSION_HOST_VLMAX=16', '-DAPPROX_EXP=1', '-I' + str(s.OLD)]
    cmd += ['check.c', '-lm', '-o', 'check']
    b = subprocess.run(cmd, cwd=target, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    (target / 'build.log').write_text(b.stdout)
    out = b.stdout; code = b.returncode
    if not code:
        r = subprocess.run([str(target / 'check'), str(target / 'expected.bin'), str(target / 'inputs.bin')], cwd=target,
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=120)
        out = r.stdout; code = r.returncode
    result = dict(identity=row['identity'], stage=stage, source=str(candidate.relative_to(s.ROOT)),
        source_sha256=s.sha(candidate), status='PASS' if code == 0 else 'FAIL', output=out,
        command=cmd, expected_sha256=s.sha(target / 'expected.bin') if code == 0 else None)
    s.write(target / 'CHECK.json', result)
    print(row['identity'], stage, result['status'], out[-100:] if code else '', flush=True)
    return result


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--stages', nargs='+', default=['scalar', 'tiled'])
    p.add_argument('--jobs', type=int, default=2)
    p.add_argument('--only', help='Substring of case identity; merge the selected results')
    args = p.parse_args()
    snapshot()
    rows = json.loads((s.HERE / 'cases.json').read_text())
    if args.only: rows = [r for r in rows if args.only in r['identity']]
    tasks = [(r, stage) for r in rows for stage in args.stages if stage not in ('fused','maxfuse') or r['family'] == 'batchnorm']
    with ThreadPoolExecutor(max_workers=args.jobs) as pool: checks = list(pool.map(one, tasks))
    destination = s.RESULTS / ('_'.join(args.stages).upper() + '_CHECKS.json')
    if args.only and destination.exists():
        before = json.loads(destination.read_text())['checks']
        replaced = {(r['identity'], r['stage']) for r in checks}
        checks = [r for r in before if (r['identity'], r['stage']) not in replaced] + checks
    s.write(destination,
            dict(checks=checks, total=len(checks), passed=sum(x['status'] == 'PASS' for x in checks)))


if __name__ == '__main__': main()

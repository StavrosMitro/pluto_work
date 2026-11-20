#!/usr/bin/env python3
"""Compare against the user's literal functions, including nonzero initial DX."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import importlib.util
import json
from pathlib import Path
import shutil
import subprocess

spec=importlib.util.spec_from_file_location('original_softmax_flow',Path(__file__).with_name('flow.py'))
f=importlib.util.module_from_spec(spec);spec.loader.exec_module(f)


def driver(row,candidate):
    forward=row['mode']=='forward'
    text='''#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
'''+f'#include "{candidate}"\n'
    text+='#ifndef RVV_EXECUTION\n'+f'#include "{f.HERE / "reference.c"}"\n'+'#endif\n'
    text+='''static float ri[3200],ry[3200],rdy[3200],rdx[3200],rtotal[32];
static unsigned bits(float value){unsigned b;memcpy(&b,&value,4);return b;}
static void initialize(int data){
for(int n=0;n<32;n++)for(int i=0;i<100;i++){
int k=n*100+i;
'''
    if forward:
        text+='''float value=data==0?0.0f:data==1?(float)((n*17+i*7)%127-63)*0.0625f:(float)((n*19+i*11)%141-70);
ri[k]=I[n][i]=value;ry[k]=Y[n][i]=-9.0f;
'''
    else:
        text+='''rdy[k]=DY[n][i]=data==0?0.01f:data==1?(float)((n*17+i*7)%23-11)*0.03125f:(i==7?1.0f:0.0f);
rdx[k]=DX[n][i]=(float)((n*13+i*3)%31-15)*0.0625f;
'''
    text+='''}}
#ifndef RVV_EXECUTION
static void oracle(void){nonlinear_op op={0};op.input=ri;op.output=ry;op.d_input=rdx;op.d_output=rdy;op.units=100;op.batchsize=32;
'''
    if forward:
        text+='''softmax_op_forward(&op);
for(int p=0;p<32;p++){float esum=0;for(int i=0;i<100;i++)esum+=exp(ri[p*100+i]);rtotal[p]=esum;}
'''
    else:text+='softmax_op_backward(&op);\n'
    text+='''}
#endif
#ifdef RVV_EXECUTION
extern const unsigned char expected_data[];static size_t expected_offset;
#endif
int main(int argc,char **argv){int failed=0;
#ifndef RVV_EXECUTION
FILE *dump=argc>1?fopen(argv[1],"wb"):NULL;
#endif
for(int data=0;data<3;data++){initialize(data);
#ifndef RVV_EXECUTION
oracle();
#endif
kernel();int bad=0;float max_scaled=0.0f;
'''
    for candidate_name,reference_name,count in ([('Y','ry',3200),('total','rtotal',32)] if forward else [('DX','rdx',3200)]):
        text+=f'''for(int k=0;k<{count};k++){{float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want={reference_name}[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*){candidate_name})[k];float error=fabsf(got-want);float scaled=error/fmaxf(1.0f,fabsf(want));if(scaled>max_scaled)max_scaled=scaled;
'''
        if forward:
            text+='''#ifdef APPROX_EXP
if(!isfinite(got)||error>2.0e-6f+2.0e-6f*fabsf(want))bad++;
#else
if(bits(got)!=bits(want))bad++;
#endif
'''
        else:text+='if(bits(got)!=bits(want))bad++;\n'
        text+='}\n'
    text+='''printf("CHECK data=%d bad=%d max_scaled_ppb=%d\\n",data,bad,(int)(fminf(1.0f,max_scaled)*1.0e9f));failed+=bad;
}
#ifndef RVV_EXECUTION
if(dump)fclose(dump);
#endif
printf("OPERATORS %s\\n",failed?"FAIL":"PASS");return failed?1:0;}
'''
    return text


def native(stages,jobs):
    rows=json.loads((f.HERE/'cases.json').read_text())
    def one(job):
        row,stage=job
        candidate=f.ROOT/row['directory']/dict(scalar='scalar.c',reordered='reordered.c',tiled='tiled.c',host='host_model.c')[stage]
        folder=f.HERE/'validation'/row['identity']/stage;folder.mkdir(parents=True,exist_ok=True)
        (folder/'check.c').write_text(driver(row,candidate))
        command=['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-fsanitize=bounds','-fno-sanitize-recover=bounds','-std=gnu99']
        if stage=='host':command+=['-DFUSION_HOST=1','-DFUSION_HOST_VLMAX=16','-DAPPROX_EXP=1','-I'+str(f.shared.legacy.OLD)]
        command+=['check.c','-lm','-o','check']
        b=subprocess.run(command,cwd=folder,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
        (folder/'build.log').write_text(b.stdout);output=b.stdout;code=b.returncode
        if not code:
            r=subprocess.run([str(folder/'check'),str(folder/'expected.bin')],cwd=folder,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=120)
            output,code=r.stdout,r.returncode
        result=dict(identity=row['identity'],stage=stage,source=str(candidate.relative_to(f.ROOT)),source_sha256=f.sha(candidate),
                    reference_sha256=f.sha(f.HERE/'reference.c'),status='PASS' if not code else 'FAIL',output=output,command=command)
        f.write(folder/'CHECK.json',result);print(row['identity'],stage,result['status'],output[-500:] if code else '',flush=True)
        return result
    with ThreadPoolExecutor(max_workers=jobs) as pool:checks=list(pool.map(one,[(r,stage) for r in rows for stage in stages]))
    for stage in stages:
        cc=[c for c in checks if c['stage']==stage]
        f.write(f.RESULTS/(stage.upper()+'_CHECKS.json'),dict(checks=cc,total=2,passed=sum(c['status']=='PASS' for c in cc),datasets=3))


def rvv_prepare():
    base=f.HERE/'validation_rvv';base.mkdir(exist_ok=True);jobs=[]
    for row in json.loads((f.HERE/'cases.json').read_text()):
        digest=row['simple_sha256'];target=base/digest;target.mkdir(exist_ok=True)
        shutil.copyfile(f.ROOT/row['directory']/'simple.c',target/'source.c')
        (target/'source.h').write_text(f.shared.declarations(row,extern=True)+'\nvoid kernel(void);\n')
        text=driver(row,Path('source.h')).replace('#include <stdio.h>','#include <printf.h>\n#define printf printf_')
        (target/'driver.c').write_text(text)
        reference=f.HERE/'validation'/row['identity']/'tiled'/'expected.bin'
        evidence=json.loads(reference.with_name('CHECK.json').read_text())
        assert evidence['status']=='PASS' and evidence['source_sha256']==row['tiled_sha256']
        shutil.copyfile(reference,target/'expected.bin')
        (target/'expected.S').write_text('.section .rodata.expected,"a",@progbits\n.balign 8\n.global expected_data\nexpected_data:\n.incbin "expected.bin"\n')
        jobs.append(dict(identity=row['identity'],aliases=[row['identity']],source_sha256=digest,
                         driver_sha256=f.sha(target/'driver.c'),expected_sha256=f.sha(reference),approximate_exp=row['approximate_exp']))
    f.write(base/'jobs.json',jobs);print('Prepared two original-reference Spike jobs')


if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('stage',choices=['native','rvv-prepare']);p.add_argument('--stages',nargs='+',default=['scalar','reordered','tiled']);p.add_argument('--jobs',type=int,default=2)
    args=p.parse_args();native(args.stages,args.jobs) if args.stage=='native' else rvv_prepare()

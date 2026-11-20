#!/usr/bin/env python3
"""Independent stable scalar oracle; full batch probabilities, CE and gradients."""
import argparse
import json
from pathlib import Path
import subprocess
import importlib.util
spec=importlib.util.spec_from_file_location('stable_ce_flow',Path(__file__).with_name('flow.py'))
f=importlib.util.module_from_spec(spec);spec.loader.exec_module(f)

def driver(row,candidate):
 text='''#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
'''+f'#include "{candidate}"\n'
 text+='''#ifndef RVV_EXECUTION
'''+f'#include "{f.HERE / "reference.c"}"\n'+'''#endif
static float ri[3200],ry[3200],rdx[3200],rloss;
static int rlabels[32];
static unsigned bits(float x){unsigned b;memcpy(&b,&x,4);return b;}
static void initialize(int data){
 for(int n=0;n<32;n++){
  labels[n]=rlabels[n]=(n*17+3)%100;
  for(int i=0;i<100;i++){
   int k=n*100+i;
   float value=data==0?0.0f:data==1?1000.0f+(float)((n*17+i*7)%127-63)*0.0625f:(float)((n*19+i*11)%2001-1000);
   I[n][i]=ri[k]=value;Y[n][i]=-9.0f;DX[n][i]=17.0f;
  }
 }
 loss[0]=-99.0f;
}
#ifndef RVV_EXECUTION
static void oracle(void){rloss=cross_entropy_loss(rdx,ry,ri,rlabels,100,32);}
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
 for name,ref,count in [('Y','ry',3200),('DX','rdx',3200),('loss','(&rloss)',1)]:
  text+=f'''for(int k=0;k<{count};k++){{float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want={ref}[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*){name})[k];float error=fabsf(got-want);float scaled=error/fmaxf(1.0f,fabsf(want));if(scaled>max_scaled)max_scaled=scaled;
#ifdef APPROX_EXP
if(!isfinite(got)||error>2.0e-6f+2.0e-6f*fabsf(want))bad++;
#else
if(bits(got)!=bits(want))bad++;
#endif
}}
'''
 text+='''for(int n=0;n<32;n++){
 float psum=0.0f,gsum=0.0f;
 for(int i=0;i<100;i++){psum+=Y[n][i];gsum+=DX[n][i];}
 if(fabsf(psum-1.0f)>2e-5f||fabsf(gsum)>2e-6f)bad++;
}
printf("CHECK data=%d bad=%d max_scaled_ppb=%d\\n",data,bad,(int)(fminf(1.0f,max_scaled)*1.0e9f));failed+=bad;
}
#ifndef RVV_EXECUTION
if(dump)fclose(dump);
#endif
printf("OPERATORS %s\\n",failed?"FAIL":"PASS");return failed!=0;}
'''
 return text

def native():
 row=json.loads((f.HERE/'cases.json').read_text())[0];checks=[]
 for stage in ['scalar','reordered','tiled','host']:
  source=f.DEST/('host_model.c' if stage=='host' else stage+'.c')
  d=f.HERE/'validation'/row['identity']/stage;d.mkdir(parents=True,exist_ok=True)
  (d/'check.c').write_text(driver(row,source))
  cmd=['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-fsanitize=bounds','-fno-sanitize-recover=bounds','check.c','-lm','-o','check']
  if stage=='host':cmd+=['-DFUSION_HOST=1','-DFUSION_HOST_VLMAX=16','-DAPPROX_EXP=1','-I'+str(f.shared.legacy.OLD)]
  r=subprocess.run(cmd,cwd=d,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
  (d/'build.log').write_text(r.stdout);assert r.returncode==0,r.stdout
  r=subprocess.run([str(d/'check'),str(d/'expected.bin')],cwd=d,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
  result=dict(identity=row['identity'],stage=stage,source_sha256=f.sha(source),status='PASS' if r.returncode==0 else 'FAIL',output=r.stdout)
  f.save(d/'CHECK.json',result);checks.append(result);print(stage,result['status'],r.stdout,flush=True)
  assert r.returncode==0
 f.save(f.RESULTS/'NATIVE.json',dict(checks=checks,passed=len(checks),datasets=3))
if __name__=='__main__':native()

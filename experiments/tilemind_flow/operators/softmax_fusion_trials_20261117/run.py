#!/usr/bin/env python3
"""Controlled scalar spelling experiments, stock Pluto, literal train.c oracle."""
from pathlib import Path
import hashlib
import json
import subprocess
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
DEST=ROOT/'operators/tilemind_flow/minivggnet/softmax/fwd/NC/generated/fusion_trials'
REFERENCE=ROOT/'operators/tilemind_flow/minivggnet/softmax/fwd/NC/scalar/scalar.c'
FLAGS=['--pet','--maxfuse','--notile','--nointratileopt','--noparallel','--noprevector','--nounrolljam','--debug']
def save(p,x):p.write_text(json.dumps(x,indent=2)+'\n')

def source(kind):
 scratch=kind not in ('local_scalar','global_scalar','local_array','local_scalar_export')
 scalar=kind in ('local_scalar','global_scalar','local_scalar_export')
 prob=kind=='argument_probability_temp'
 fullmax=kind=='argument_maximum_in_scop'
 restrict=kind=='argument_restrict'
 r='restrict ' if restrict else ''
 extras=(', float *'+r+'sum, float *'+r+'lossbuf') if scratch else ', float *lossbuf'
 if prob:extras+=', float *probtmp'
 if fullmax:extras+=', float *maximum'
 decl='static float total;\n' if kind=='global_scalar' else ''
 text='#include <math.h>\n'+decl
 text+='static void sample(float *'+r+'delta, const float *'+r+'preds, int label, int units, float inv_batch'+extras+'){\n'
 text+='float max_val=preds[0];\n'
 if not fullmax:text+='for(int j=1;j<units;j++)if(preds[j]>max_val)max_val=preds[j];\n'
 if kind in ('local_scalar','local_scalar_export'):text+='float total=0.0f;\n'
 elif kind=='global_scalar':text+='total=0.0f;\n'
 elif kind=='local_array':text+='float sum[1];sum[0]=0.0f;\n'
 else:text+='sum[0]=0.0f;\n'
 if fullmax:text+='maximum[0]=preds[0];\n'
 total='total' if scalar else 'sum[0]'
 mx='maximum[0]' if fullmax else 'max_val'
 text+='#pragma scop\n'
 if fullmax:text+='for(int j=1;j<units;j++)maximum[0]=preds[j]>maximum[0]?preds[j]:maximum[0];\n'
 text+='for(int i=0;i<units;i++)'+total+'+=expf(preds[i]-'+mx+');\n'
 text+='lossbuf[0]=-logf(expf(preds[label]-'+mx+')/'+total+');\n'
 text+='for(int i=0;i<units;i++){\n'
 if prob:text+='probtmp[0]=expf(preds[i]-'+mx+')/'+total+';\ndelta[i]=(probtmp[0]-(i==label?1.0f:0.0f))*inv_batch;\n'
 else:text+='delta[i]=(expf(preds[i]-'+mx+')/'+total+'-(i==label?1.0f:0.0f))*inv_batch;\n'
 text+='}\n#pragma endscop\n'
 if kind=='local_scalar_export':text+='lossbuf[1]=total;\n'
 text+='}\nstatic float cross_entropy_loss(float *delta_preds,const float *preds,const int *labels,int units,int BATCH_SIZE){\n'
 text+='float ce_loss=0.0f;const float inv_batch=1.0f/(float)BATCH_SIZE;float sum[1],lossbuf[2],probtmp[1],maximum[1];\n'
 text+='for(int p=0;p<BATCH_SIZE;p++){sample(delta_preds+p*units,preds+p*units,labels[p],units,inv_batch'
 text+=',sum,lossbuf' if scratch else ',lossbuf'
 if prob:text+=',probtmp'
 if fullmax:text+=',maximum'
 text+=');ce_loss+=lossbuf[0];}\nreturn ce_loss/BATCH_SIZE;\n}\n'
 return text

HARNESS=r'''
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#define cross_entropy_loss reference_ce
#include "REFERENCE"
#undef cross_entropy_loss
#include "CANDIDATE"
static unsigned bits(float x){unsigned v;memcpy(&v,&x,4);return v;}
int main(void){
 float input[3200],expected[3200],actual[3200];int labels[32];
 int batches[]={1,2,3,32},classes[]={1,7,16,31,100};int cases=0,bad=0,inf_cases=0;
 for(int b=0;b<4;b++)for(int c=0;c<5;c++)for(int dataset=0;dataset<3;dataset++){
  int B=batches[b],C=classes[c];
  for(int p=0;p<B;p++){
   labels[p]=(p*17+3)%C;
   for(int i=0;i<C;i++){
    int k=p*C+i;
    input[k]=dataset==0?0.0f:dataset==1?(float)((p*17+i*7)%127-63)*0.0625f:(float)((p*19+i*11)%2001-1000);
    expected[k]=-17.0f;actual[k]=23.0f;
   }
  }
  float want=reference_ce(expected,input,labels,C,B);
  float got=cross_entropy_loss(actual,input,labels,C,B);
  if(isinf(want))inf_cases++;
  int fail=bits(got)!=bits(want);
  for(int k=0;k<B*C;k++)fail+=bits(actual[k])!=bits(expected[k]);
  if(fail){if(bad<4)printf("FAIL B=%d C=%d data=%d mismatch=%d loss=%08x expected=%08x\n",B,C,dataset,fail,bits(got),bits(want));bad++;}
  cases++;
 }
 printf("CHECK cases=%d failed=%d infinite_reference_loss_cases=%d\n",cases,bad,inf_cases);
 return bad!=0;
}
'''

def validate(d,candidate,label):
 harness=HARNESS.replace('REFERENCE',str(REFERENCE)).replace('CANDIDATE',str(candidate))
 (d/(label+'.c')).write_text(harness)
 cmd=['gcc','-std=c99','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-fsanitize=bounds','-fno-sanitize-recover=bounds',label+'.c','-lm','-o',label]
 r=subprocess.run(cmd,cwd=d,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True);(d/(label+'_build.log')).write_text(r.stdout)
 if r.returncode:return dict(status='COMPILE_FAIL',output=r.stdout[-2400:])
 r=subprocess.run([str(d/label)],cwd=d,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=30);(d/(label+'.log')).write_text(r.stdout)
 return dict(status='PASS' if r.returncode==0 else 'NUMERICAL_FAIL',output=r.stdout)

def main():
 DEST.mkdir(parents=True,exist_ok=False);records=[]
 for kind in ['local_scalar','local_scalar_export','local_array','global_scalar','argument_scratch','argument_probability_temp','argument_restrict','argument_maximum_in_scop']:
  d=DEST/kind;d.mkdir();(d/'input.c').write_text(source(kind))
  record=dict(variant=kind,diagnostic_only=True,input_sha256=hashlib.sha256((d/'input.c').read_bytes()).hexdigest())
  record['input_validation']=validate(d,d/'input.c','check_input')
  cmd=['/home/stavros/pluto/polycc','input.c',*FLAGS,'-o','out.c'];save(d/'command.json',cmd)
  with (d/'pluto.log').open('w') as log,(d/'pluto.stderr.log').open('w') as err:
   try:r=subprocess.run(cmd,cwd=d,stdout=log,stderr=err,timeout=60);record['pluto_exit_code']=r.returncode
   except subprocess.TimeoutExpired:record['pluto_exit_code']='TIMEOUT'
  if (d/'out.c').exists():
   record['output_sha256']=hashlib.sha256((d/'out.c').read_bytes()).hexdigest()
   record['output_validation']=validate(d,d/'out.c','check_output')
  else:record['output_validation']=dict(status='NO_OUTPUT')
  save(d/'status.json',record);records.append(record)
  print(kind,'input',record['input_validation']['status'],'pluto',record['pluto_exit_code'],'output',record['output_validation']['status'],record['output_validation'].get('output','')[-650:],flush=True)
  save(DEST/'SUMMARY.json',dict(reference=str(REFERENCE),reference_sha256=hashlib.sha256(REFERENCE.read_bytes()).hexdigest(),flags=FLAGS,trials=records))
if __name__=='__main__':main()

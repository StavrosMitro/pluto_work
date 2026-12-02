#!/usr/bin/env python3
"""Bind the unmodified handwritten source to a single-call measurement driver.
Only test/measurement wrappers are emitted here; no RVV code is generated.
"""
from pathlib import Path
import hashlib,json,shutil,subprocess
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]
SWEEP=HERE.parent/'fpga_register_sweep_20261117'
SOURCE=ROOT/'operators/tilemind_flow/minivggnet/history/softmax'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def save(p,x):p.write_text(json.dumps(x,indent=2)+'\n')
PREFIX=r'''#include <stdint.h>
#include <string.h>
#include <math.h>
#ifdef NATIVE_ORACLE
#include <stdio.h>
#include "scalar.c"
float input[3200],delta_preds[3200],loss_value;
int labels[32];
void kernel(void){loss_value=cross_entropy_loss(delta_preds,input,labels,100,32);}
#else
#include <printf.h>
#define printf printf_
#include "source.h"
extern const unsigned char expected_data[];
extern int *__dummy__errno__ptr__;
static int math_errno;
#endif
static void initialize(int data){
#ifndef NATIVE_ORACLE
__dummy__errno__ptr__=&math_errno;
#endif
for(int p=0;p<32;p++){
labels[p]=(p*17+3)%100;
for(int i=0;i<100;i++){
input[p*100+i]=data==0?0.0f:data==1?(float)((p*17+i*7)%127-63)*0.0625f:(float)((p*19+i*11)%2001-1000);
delta_preds[p*100+i]=123.0f;
}}
loss_value=-99.0f;
}
#ifndef NATIVE_ORACLE
static int mismatch(float got,float want){
if(isinf(want))return !isinf(got)||(signbit(got)!=0)!=(signbit(want)!=0);
return !isfinite(got)||fabsf(got-want)>2.0e-6f+2.0e-6f*fabsf(want);
}
static int check(int data){
const unsigned char *expected=expected_data+(size_t)data*3201*4;float want;int bad=0;
memcpy(&want,expected,4);expected+=4;bad+=mismatch(loss_value,want);
for(int i=0;i<3200;i++){memcpy(&want,expected,4);expected+=4;bad+=mismatch(delta_preds[i],want);}
return bad;
}
#endif
'''
DRIVER=PREFIX+r'''
#ifdef NATIVE_ORACLE
int main(int argc,char **argv){FILE *f=fopen(argv[1],"wb");if(!f)return 1;
for(int data=0;data<3;data++){initialize(data);kernel();fwrite(&loss_value,4,1,f);fwrite(delta_preds,4,3200,f);}
fclose(f);return 0;}
#else
int main(void){int failed=0;for(int data=0;data<3;data++){initialize(data);kernel();int bad=check(data);printf("CHECK data=%d bad=%d\n",data,bad);failed+=bad;}
printf("OPERATORS %s\n",failed?"FAIL":"PASS");return failed!=0;}
#endif
'''
MEASUREMENT=PREFIX+r'''
static inline unsigned long read_cycles(void){unsigned long x;asm volatile("fence;csrr %0,cycle":"=r"(x)::"memory");return x;}
int main(void){
#ifdef FPGA
extern char __bss_start[],measurement_bss_end[] __asm__("timer");
for(volatile char *p=__bss_start;p<measurement_bss_end;p++)*p=0;
#endif
initialize(0);
unsigned long start=read_cycles();kernel();unsigned long elapsed=read_cycles()-start;
int bad=check(0);
printf("RESULT kernel=0 data=0 total=%lu outputs=3201 bad=%d\n",elapsed,bad);
printf("CHECK %s\n",bad?"FAIL":"PASS");return bad!=0;}
'''

def main():
 temp=HERE/'measurement_inputs';temp.mkdir(exist_ok=False)
 for name in ['simple.c','scalar.c']:shutil.copyfile(SOURCE/name,temp/name)
 header='extern float input[3200],delta_preds[3200],loss_value;\nextern int labels[32];\nvoid kernel(void);\n'
 (temp/'source.h').write_text(header)
 (temp/'source.c').write_text('#include "simple.c"\nfloat input[3200],delta_preds[3200],loss_value;\nint labels[32];\n__attribute__((noinline)) void kernel(void){loss_value=cross_entropy_loss(delta_preds,input,labels,100,32);}\n')
 (temp/'driver.c').write_text(DRIVER);(temp/'measurement.c').write_text(MEASUREMENT)
 subprocess.run(['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-DNATIVE_ORACLE=1','driver.c','-lm','-o','oracle'],cwd=temp,check=True)
 subprocess.run([str(temp/'oracle'),str(temp/'expected.bin')],check=True)
 assert (temp/'expected.bin').stat().st_size==3*3201*4
 (temp/'expected.S').write_text('.section .rodata.expected,"a",@progbits\n.balign 128\n.global expected_data\nexpected_data:\n.incbin "expected.bin"\n')
 names=['simple.c','scalar.c','source.c','source.h','driver.c','measurement.c','expected.bin','expected.S']
 inputs={name:sha(temp/name) for name in names}
 key=hashlib.sha256(json.dumps(inputs,sort_keys=True).encode()).hexdigest()
 dest=SWEEP/'inputs'/key;dest.mkdir(exist_ok=False)
 for name in names:shutil.copyfile(temp/name,dest/name)
 aliases=[dict(case='softmax_manual_ce_loss',source=str((SOURCE/'simple.c').relative_to(ROOT)),source_sha256=sha(SOURCE/'simple.c'),vlen=v,lmul=1,factors={},kind='simple') for v in [512,1024,2048,4096]]
 row=dict(image_key=key,identity='softmax_manual_current',aliases=aliases,vlen=512,outputs=3201,input_hashes=inputs,
  working_set_bytes=25732,batch=32,units=100,tiling=False)
 save(SWEEP/'inputs/jobs_softmax_manual_current.json',[row])
 save(HERE/'MEASUREMENT_PLAN.json',dict(source_sha256=inputs['simple.c'],image_key=key,input_hashes=inputs,
  batch=32,units=100,kernel_data_bytes=25732,llc_bytes=2097152,cache_tiling=False,lmul=1,
  timer_scope='One full cross_entropy_loss call: all 32 samples, maximum, exp/sum, mean loss and logits gradient',
  initialization_inside_timer=False,validation_inside_timer=False,warmup=False,dataset=0,
  bitstreams=['L4_V512','L2_V1024','L4_V2048','L2_V4096','L4_V4096']))
 print('SOURCE',inputs['simple.c']);print('IMAGE_KEY',key);print('INPUT_DIRECTORY',dest);print('One universal image, 5 architectures, no cache tiling.')
if __name__=='__main__':main()

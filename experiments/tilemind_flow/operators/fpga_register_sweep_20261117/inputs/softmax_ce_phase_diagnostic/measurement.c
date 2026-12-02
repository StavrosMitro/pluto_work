#include <printf.h>
#define printf printf_
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "source.h"
#ifndef RVV_EXECUTION
#include "/home/stavros/pluto_work/experiments/operators/softmax_ce_20261117/reference.c"
#endif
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
static inline unsigned long read_cycles(void){unsigned long x;asm volatile("fence; csrr %0, cycle":"=r"(x)::"memory");return x;}

void diagnostic_flush(void){
#ifdef FPGA
asm volatile("fence rw,rw\n\tli t0,0x03001000\n\tli t6,0\n\tj .Ldpoll%=\n\t.Ldflush%=:\n\tlw t2,0x28(t0)\n\tli t1,1\n\tsll t1,t1,t2\n\taddi t1,t1,-1\n\tsw t1,8(t0)\n\tsw zero,12(t0)\n\tli t6,1\n\tli t1,1\n\tsw t1,16(t0)\n\t.Ldpoll%=:\n\tlw t1,8(t0)\n\tbnez t1,.Ldpoll%=\n\tbeqz t6,.Ldflush%=\n\tfence rw,rw" :::"t0","t1","t2","t6","memory");
#endif
}

int main(void){
#ifdef FPGA
extern char __bss_start[],measurement_bss_end[] __asm__("timer");
for(volatile char *p=__bss_start;p<measurement_bss_end;p++)*p=0;
#endif
printf("DIAG CE ENTER\n");diagnostic_flush();initialize(0);expected_offset=0;printf("DIAG CE INITIALIZED\n");diagnostic_flush();
unsigned long start=read_cycles();kernel();unsigned long elapsed=read_cycles()-start;
int bad=0;float max_scaled=0.0f;
for(int k=0;k<3200;k++){float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=ry[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)Y)[k];float error=fabsf(got-want);float scaled=error/fmaxf(1.0f,fabsf(want));if(scaled>max_scaled)max_scaled=scaled;
#ifdef APPROX_EXP
if(!isfinite(got)||error>2.0e-6f+2.0e-6f*fabsf(want))bad++;
#else
if(bits(got)!=bits(want))bad++;
#endif
}
for(int k=0;k<3200;k++){float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=rdx[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)DX)[k];float error=fabsf(got-want);float scaled=error/fmaxf(1.0f,fabsf(want));if(scaled>max_scaled)max_scaled=scaled;
#ifdef APPROX_EXP
if(!isfinite(got)||error>2.0e-6f+2.0e-6f*fabsf(want))bad++;
#else
if(bits(got)!=bits(want))bad++;
#endif
}
for(int k=0;k<1;k++){float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=(&rloss)[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)loss)[k];float error=fabsf(got-want);float scaled=error/fmaxf(1.0f,fabsf(want));if(scaled>max_scaled)max_scaled=scaled;
#ifdef APPROX_EXP
if(!isfinite(got)||error>2.0e-6f+2.0e-6f*fabsf(want))bad++;
#else
if(bits(got)!=bits(want))bad++;
#endif
}
for(int n=0;n<32;n++){
 float psum=0.0f,gsum=0.0f;
 for(int i=0;i<100;i++){psum+=Y[n][i];gsum+=DX[n][i];}
 if(fabsf(psum-1.0f)>2e-5f||fabsf(gsum)>2e-6f)bad++;
}
printf("RESULT kernel=0 data=0 total=%lu outputs=%lu bad=%lu\n",elapsed,(unsigned long)6401,(unsigned long)bad);
printf("CHECK %s\n",bad?"FAIL":"PASS");return bad!=0;
}

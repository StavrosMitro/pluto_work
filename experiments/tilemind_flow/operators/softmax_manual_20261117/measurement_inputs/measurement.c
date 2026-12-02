#include <stdint.h>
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

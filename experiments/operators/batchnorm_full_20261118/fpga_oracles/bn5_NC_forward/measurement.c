#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <printf.h>
#define printf printf_
#include "source.h"

static void initialize(int data){
 for(int n=0;n<32;n++)for(int c=0;c<C;c++)for(int s=0;s<S;s++){
  int i=(n*C+c)*S+s;
  float v=(float)((s+3*c+7*n)%17-8)*0.25f;
  if(data==1)v=0.0f;
  if(data==2)v=16.0f+v*0.001f;
  input[i]=v;aux[i]=(float)((s+5*c+3*n)%13-6)*0.125f;
 }
 for(int i=0;i<ND;i++)output[i]=-77.0f;
 for(int c=0;c<C;c++){
  p[c]=(float)(c%9-4)*0.25f;
#if FORWARD
  q[c]=(float)(c%7-3)*0.125f;output[2*N+2*C+c]=(float)(c%11-5)*0.125f;output[2*N+3*C+c]=1.0f+(float)(c%5)*0.125f;
#else
  q[c]=c==0?0.0f:1.0f+(float)(c%5)*0.125f;
#endif
 }
}

extern const unsigned char expected_data[];
static int check(int data){int bad=0;const unsigned char *expected=expected_data+(size_t)data*ND*4;
 for(int i=0;i<ND;i++){uint32_t got,want;memcpy(&got,output+i,4);memcpy(&want,expected+(size_t)i*4,4);bad+=got!=want;}
 return bad;}

static inline unsigned long read_cycles(void){unsigned long x;asm volatile("fence;csrr %0,cycle":"=r"(x)::"memory");return x;}
int main(void){
#ifdef FPGA
 extern char __bss_start[],measurement_bss_end[] __asm__("timer");
 for(volatile char *p=__bss_start;p<measurement_bss_end;p++)*p=0;
#endif
 initialize(0);unsigned long start=read_cycles();kernel();unsigned long elapsed=read_cycles()-start;
 int bad=check(0);printf("RESULT kernel=0 data=0 total=%lu outputs=%d bad=%d\n",elapsed,ND,bad);
 printf("CHECK %s\n",bad?"FAIL":"PASS");return bad!=0;}

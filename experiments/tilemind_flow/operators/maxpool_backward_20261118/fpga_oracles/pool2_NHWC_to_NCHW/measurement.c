#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <printf.h>
#define printf printf_
#include "source.h"

static void initialize(int data){
 for(int i=0;i<NG;i++){
  uint32_t value=data==0?0x3f800000u+(i%255)*1024:data==1?0x80000000u:0x7fc12345u;
  memcpy(input+i,&value,4);
  indices[i]=data==2?i%6-1:(i+data)%4;
 }
 for(int i=0;i<ND;i++)output[i]=123.0f;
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

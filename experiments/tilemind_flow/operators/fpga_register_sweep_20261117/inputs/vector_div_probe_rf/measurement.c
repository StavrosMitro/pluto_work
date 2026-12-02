#include <printf.h>
#define printf printf_
#include <stdint.h>
#include <string.h>
#include "source.h"
extern const unsigned char expected_data[];
static void initialize(int data){for(int i=0;i<16;i++){A[i]=1.0f;B[i]=2.0f;Y[i]=-99.0f;}}

void diagnostic_flush(void){
#ifdef FPGA
asm volatile("fence rw,rw\n\tli t0,0x03001000\n\tli t6,0\n\tj .Ldpoll%=\n\t.Ldflush%=:\n\tlw t2,0x28(t0)\n\tli t1,1\n\tsll t1,t1,t2\n\taddi t1,t1,-1\n\tsw t1,8(t0)\n\tsw zero,12(t0)\n\tli t6,1\n\tli t1,1\n\tsw t1,16(t0)\n\t.Ldpoll%=:\n\tlw t1,8(t0)\n\tbnez t1,.Ldpoll%=\n\tbeqz t6,.Ldflush%=\n\tfence rw,rw" :::"t0","t1","t2","t6","memory");
#endif
}
static inline unsigned long cycles(void){unsigned long x;asm volatile("fence;csrr %0,cycle":"=r"(x)::"memory");return x;}
int main(void){
#ifdef FPGA
extern char __bss_start[],measurement_bss_end[] __asm__("timer");for(volatile char *p=__bss_start;p<measurement_bss_end;p++)*p=0;
#endif
initialize(0);printf("DIAG DIV_START\n");diagnostic_flush();unsigned long start=cycles();kernel();unsigned long elapsed=cycles()-start;int bad=0;for(int i=0;i<16;i++)bad+=Y[i]!=0.5f;printf("RESULT kernel=0 data=0 total=%lu outputs=16 bad=%d\n",elapsed,bad);printf("CHECK %s\n",bad?"FAIL":"PASS");return bad!=0;}

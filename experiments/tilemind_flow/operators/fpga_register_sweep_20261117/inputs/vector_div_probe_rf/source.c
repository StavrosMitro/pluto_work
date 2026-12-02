#include <stddef.h>
float A[16],B[16],Y[16];
void kernel(void){
asm volatile("vsetivli zero,16,e32,m1,ta,ma":::"memory");
asm volatile("vle32.v v1,(%0)"::"r"(A):"v1","memory");
asm volatile("vle32.v v2,(%0)"::"r"(B):"v2","memory");
asm volatile("vfrdiv.vf v3,v2,%0"::"f"(1.0f):"v3","memory");
asm volatile("vse32.v v3,(%0)"::"r"(Y):"memory");}

/* Isolate split's slide/store path. No convolution and no mask operations.
 * MODE0: current short-VL extraction; MODE1: slide at full VL, then short store.
 * MODE2: short extraction split into power-of-two offsets (two scratch groups).
 */
#include <stddef.h>
#include <stdint.h>
#include "printf.h"
#define STR_(x) #x
#define STR(x) STR_(x)
#ifndef LMUL
#define LMUL 4
#endif
#ifndef OFFSET
#define OFFSET 34
#endif
#ifndef LENGTH
#define LENGTH 30
#endif
#ifndef MODE
#define MODE 0
#endif
static uint32_t source[4096] __attribute__((aligned(64)));
static uint32_t result[4096] __attribute__((aligned(64)));
int main(void) {
    size_t maximum;
    asm volatile("vsetvli %0, zero, e32, m" STR(LMUL) ", ta, ma" : "=r"(maximum) :: "memory");
    printf("BEGIN m%d max=%lu off=%d len=%d mode=%d\n",LMUL,(unsigned long)maximum,OFFSET,LENGTH,MODE);
    if(OFFSET+LENGTH>maximum || maximum>4096) {printf("INVALID\n");return 2;}
    for(size_t i=0;i<maximum;i++) {source[i]=1000+i;result[i]=0xdeadbeef;}
    asm volatile("vle32.v v0, (%0)" :: "r"(source) : "v0","v1","v2","v3","memory");
#if MODE==0
    asm volatile("vsetvli zero, %0, e32, m" STR(LMUL) ", ta, ma" :: "r"((size_t)LENGTH) : "memory");
    asm volatile("vslidedown.vx v24, v0, %0" :: "r"((size_t)OFFSET) : "v24","v25","v26","v27","memory");
#elif MODE==1
    asm volatile("vslidedown.vx v24, v0, %0" :: "r"((size_t)OFFSET) : "v24","v25","v26","v27","memory");
    asm volatile("vsetvli zero, %0, e32, m" STR(LMUL) ", ta, ma" :: "r"((size_t)LENGTH) : "memory");
#else
    /* First step must preserve enough elements for the later step. */
    size_t first=OFFSET&-OFFSET,rest=OFFSET-first;
    asm volatile("vsetvli zero, %0, e32, m" STR(LMUL) ", ta, ma" :: "r"((size_t)(LENGTH+rest)) : "memory");
    asm volatile("vslidedown.vx v28, v0, %0" :: "r"(first) : "v28","v29","v30","v31","memory");
    asm volatile("vsetvli zero, %0, e32, m" STR(LMUL) ", ta, ma" :: "r"((size_t)LENGTH) : "memory");
    asm volatile("vslidedown.vx v24, v28, %0" :: "r"(rest) : "v24","v25","v26","v27","memory");
#endif
    asm volatile("vse32.v v24, (%0)" :: "r"(result) : "memory");
    asm volatile("fence" ::: "memory");
    size_t bad=0;
    for(size_t i=0;i<LENGTH;i++) if(result[i]!=1000+i+OFFSET) {
        if(bad<2)printf("BAD i=%lu actual=%lu expected=%lu\n",(unsigned long)i,(unsigned long)result[i],(unsigned long)(1000+i+OFFSET));
        bad++;
    }
    printf("END bad=%lu\n",(unsigned long)bad);
    return bad!=0;
}

/* Single-call FPGA measurement: dataset0/step0, preexisting nonzero velocity.
 * All initialization and bitwise validation are outside the timed update call.
 * Native reference uses explicit fused FP32 arithmetic, shared by both policies.
 */
#include <stdint.h>
#include <stddef.h>
#ifdef UPDATE_REFERENCE
#include <stdio.h>
#include <math.h>
float weights[4096][512], velocity[4096][512], d_weights[4096][512];
float learning_rate;
#else
#include "printf.h"
extern float weights[4096][512], velocity[4096][512], d_weights[4096][512];
extern float learning_rate;
extern const float expected[2][4096][512];
void fc1_update_kernel(void);
#endif

static float gval(int k, int i, int dataset, int step) {
    return (float)((k*17+i*3+dataset*5+step*7)%61-30)*0.5f;
}

#ifndef UPDATE_REFERENCE
static uint32_t bits(float x) { union {float f; uint32_t u;} t; t.f=x; return t.u; }
#endif

static inline unsigned long long read_cycles(void) { unsigned long long n; __asm__ volatile("fence; csrr %0, cycle" : "=r"(n) :: "memory"); return n; }

int main(void)
{
#ifdef FPGA
    extern char __bss_start[], measurement_bss_end[] __asm__("timer");
    for (volatile char *p=__bss_start; p<measurement_bss_end; ++p) *p=0;
#endif
    unsigned long total_bad=0;
    for (int dataset=0; dataset<1; dataset++) {
        for (int k=0;k<4096;k++) for (int i=0;i<512;i++) {
            weights[k][i]=(float)((k*3+i*7+dataset)%41-20)*0.125f;
            velocity[k][i]=(float)((k*11+i*5+dataset*13)%49-24)*0.125f;
        }
        for (int step=0;step<1;step++) {
            learning_rate=step ? (dataset ? 0.0f : 0.001f) : (dataset ? 0.25f : 0.01f);
            for (int k=0;k<4096;k++) for (int i=0;i<512;i++)
                d_weights[k][i]=gval(k,i,dataset,step);
#ifdef UPDATE_REFERENCE
            for (int k=0;k<4096;k++) for (int i=0;i<512;i++) {
                float g=fmaf(5e-4f,weights[k][i],d_weights[k][i]);
                float mom=0.9f*velocity[k][i];
                float v=fmaf(-learning_rate,g,mom);
                if(v>1.0f) v=1.0f;
                if(v< -1.0f) v=-1.0f;
                velocity[k][i]=v;
                weights[k][i]+=v;
            }
            if(fwrite(weights,sizeof(float),4096*512,stdout)!=4096*512) return 2;
            if(fwrite(velocity,sizeof(float),4096*512,stdout)!=4096*512) return 2;
#else
            unsigned long long begin=read_cycles();
            fc1_update_kernel();
            unsigned long long elapsed=read_cycles()-begin;
            unsigned long bad=0;
            for (int k=0;k<4096;k++) for (int i=0;i<512;i++) {
                if(bits(weights[k][i])!=bits(expected[0][k][i]) ||
                   bits(velocity[k][i])!=bits(expected[1][k][i]) ||
                   bits(d_weights[k][i])!=bits(gval(k,i,dataset,step))) bad++;
            }
            total_bad+=bad;
            printf("RESULT kernel=0 data=%d total=%lu outputs=2097152 bad=%lu\n",dataset,(unsigned long)elapsed,bad);
#endif
        }
    }
#ifndef UPDATE_REFERENCE
    printf("CHECK %s\n",total_bad ? "FAIL" : "PASS");
#endif
    return total_bad ? 1 : 0;
}

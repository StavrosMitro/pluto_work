#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "printf.h"
#include "/home/stavros/pluto_work/conv/dweights/dweights.h"
float X_dense[N][C][P][Q];
float dO_dense[N][K][P][Q];
extern const float dw_expected[];
typedef struct { uint32_t count; uint32_t indices[1]; } di_select;
volatile di_select di_selection = {1, {0}};
static inline uint64_t cycles(void) { uint64_t x; asm volatile("fence; csrr %0, cycle" : "=r"(x) :: "memory"); return x; }
static int xvalue(int n,int c,int h,int w) {return (n*3+c*5+h*2+w*7)%9-4;}
static int gvalue(int n,int k,int h,int w) {return (n*7+k*3+h*2+w*5)%11-5;}

__attribute__((noinline)) void memset_vectorized_zero_f32(float *dst, size_t n_elements)
{
    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m8, ta, ma" : "=r"(vlmax));
    asm volatile("vmv.v.i v16, 0");
    while (n_elements > 0) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"(n_elements));
        asm volatile("vse32.v v16, (%0)" :: "r"(dst) : "memory");
        dst += vl;
        n_elements -= vl;
    }
}

__attribute__((noinline)) void memcpy_vectorized_f32(float *dst, const float *src, size_t n_elements)
{
    while (n_elements > 0) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"(n_elements));
        asm volatile("vle32.v v16, (%0)" :: "r"(src) : "memory");
        asm volatile("vse32.v v16, (%0)" :: "r"(dst) : "memory");
        src += vl;
        dst += vl;
        n_elements -= vl;
    }
}

__attribute__((noinline)) static void pad_input(void) {
memset_vectorized_zero_f32(&I[0][0][0], (size_t)N * C * ((P + 2) * WP + 2));
for (int n = 0; n < N; ++n)
    for (int c = 0; c < C; ++c)
        for (int y = 0; y < P; ++y)
            memcpy_vectorized_f32(&I[n][c][(y + 1) * WP + 1], &X_dense[n][c][y][0], Q);
memset_vectorized_zero_f32(&G[0][0][0], (size_t)N * K * STREAM);
for (int n = 0; n < N; ++n)
    for (int k = 0; k < K; ++k)
        for (int y = 0; y < P; ++y)
            memcpy_vectorized_f32(&G[n][k][y * WP], &dO_dense[n][k][y][0], Q);
}
__attribute__((noinline)) static void compact_output(void) {
}
#ifndef SPIKE
extern char __bss_start[];
extern char bss_orphans_end[] __asm__("timer");
#endif
int main(void) {
#ifndef SPIKE
memset_vectorized_zero_f32((float *)__bss_start, (size_t)(bss_orphans_end - __bss_start) / sizeof(float));
#endif
size_t vlmax; asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));
printf("DWEIGHT group=flat_conv1_2_n32 N=32 DATASETS=1 VLEN=%lu selected=%u\n", vlmax*32,di_selection.count);
for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)
  X_dense[n][c][h][w]=(float)xvalue(n,c,h,w);
for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)
  dO_dense[n][k][h][w]=(float)gvalue(n,k,h,w);
unsigned failures=0;
if(di_selection.count>1)return 254;
for(unsigned j=0;j<di_selection.count;j++) {
if(di_selection.indices[j]>=1)return 253;
for(size_t z=0;z<sizeof(I)/sizeof(float);z++)((float*)I)[z]=1234567.0f;
for(size_t z=0;z<sizeof(G)/sizeof(float);z++)((float*)G)[z]=1234567.0f;
for(size_t z=0;z<sizeof(O)/sizeof(float);z++)((float*)O)[z]=16777216.0f;
uint64_t t0=cycles();
pad_input();
uint64_t t1=cycles();
dweight();
uint64_t t2=cycles();
compact_output();
uint64_t t3=cycles();
size_t bad=0;
for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++) {
size_t z=(((size_t)k*C+c)*3+r)*3+s;
if(WEIGHT_GRAD(k,c,r,s)!=dw_expected[z]) {
if(bad==0)printf("BAD index=%lu\n",(unsigned long)z);
bad++;
}
}
printf("CASE %s %s cycles=%lu checked=%lu bad=%lu\n","k1c3r3s3_n1_m1_sl",bad?"FAIL":"PASS",(unsigned long)(t2-t1),(unsigned long)(K*C*9),(unsigned long)bad);
printf("TIMING %s pad=%lu kernel=%lu compaction=%lu total=%lu\n","k1c3r3s3_n1_m1_sl",(unsigned long)(t1-t0),(unsigned long)(t2-t1),(unsigned long)(t3-t2),(unsigned long)(t3-t0));
failures+=(bad!=0);
}
printf("COMPLETE %u kernels failures=%u datasets=1\n",di_selection.count,failures);
return failures>250?250:failures;
}

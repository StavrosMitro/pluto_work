#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "printf.h"
#include "/home/stavros/pluto_work/conv/dinput/scalar/flat/flat.h"
float I[32][32][((32 +2)*(32 +2)+2)];
float W[32][32][3][3];
float O[32][32][(32*(32 +2))];
float dO_dense[N][K][P][Q];
float dI_dense[N][C][P][Q];
extern const float di_expected[];
void dp_c_n1c16k1_m1_sl(void);
typedef struct { const char *name; void (*fn)(void); } di_case;
static const di_case cases[] = {
{"c_n1c16k1_m1_sl", dp_c_n1c16k1_m1_sl},
};
typedef struct { uint32_t count; uint32_t indices[1]; } di_select;
volatile di_select di_selection = {1, {0}};
static inline uint64_t cycles(void) { uint64_t x; asm volatile("fence; csrr %0, cycle" : "=r"(x) :: "memory"); return x; }
static int dy(int n,int k,int h,int w) {return n-31+(k*5+h*3+w)%7-3;}
static int fw(int k,int c,int r,int s) {return (k*3+c*5+r*7+s*11)%13-6;}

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
memset_vectorized_zero_f32(&I[0][0][0], (size_t)N * K * INPUT_STORAGE);
for (int n = 0; n < N; ++n)
    for (int k = 0; k < K; ++k)
        for (int y = 0; y < P; ++y)
            memcpy_vectorized_f32(&I[n][k][(y + 1) * WP + 1], &dO_dense[n][k][y][0], Q);
}
__attribute__((noinline)) static void compact_output(void) {
for (int n = 0; n < N; ++n)
    for (int c = 0; c < C; ++c)
        for (int y = 0; y < P; ++y)
            memcpy_vectorized_f32(&dI_dense[n][c][y][0], &O[n][c][y * WP], Q);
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
printf("DINPUT group=flat_conv1_2_n32 N=32 DATASETS=1 VLEN=%lu selected=%u\n", vlmax*32,di_selection.count);
memset(W,0,sizeof(W));
for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)
  dO_dense[n][k][h][w]=(float)dy(n,k,h,w);
for(int c=0;c<C;c++)for(int k=0;k<K;k++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)
  WEIGHT(c,k,r,s)=(float)fw(k,c,2-r,2-s);
unsigned failures=0;
if(di_selection.count>1)return 254;
for(unsigned j=0;j<di_selection.count;j++) {
unsigned test=di_selection.indices[j];
if(test>=1)return 253;
for(size_t z=0;z<sizeof(I)/sizeof(float);z++)((float*)I)[z]=1234567.0f;
for(size_t z=0;z<sizeof(O)/sizeof(float);z++)((float*)O)[z]=1234567.0f;
for(size_t z=0;z<sizeof(dI_dense)/sizeof(float);z++)((float*)dI_dense)[z]=1234567.0f;
uint64_t t0=cycles();
pad_input();
uint64_t t1=cycles();
cases[test].fn();
uint64_t t2=cycles();
compact_output();
uint64_t t3=cycles();
size_t bad=0;
for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++) {
size_t z=(((size_t)n*C+c)*P+h)*Q+w;
if(dI_dense[n][c][h][w]!=di_expected[z]) {
if(bad==0)printf("BAD index=%lu\n",(unsigned long)z);
bad++;
}
}
printf("CASE %s %s cycles=%lu checked=%lu bad=%lu\n",cases[test].name,bad?"FAIL":"PASS",(unsigned long)(t2-t1),(unsigned long)(N*C*P*Q),(unsigned long)bad);
printf("TIMING %s pad=%lu kernel=%lu compaction=%lu total=%lu\n",cases[test].name,(unsigned long)(t1-t0),(unsigned long)(t2-t1),(unsigned long)(t3-t2),(unsigned long)(t3-t0));
failures+=(bad!=0);
}
printf("COMPLETE %u kernels failures=%u datasets=1\n",di_selection.count,failures);
return failures>250?250:failures;
}

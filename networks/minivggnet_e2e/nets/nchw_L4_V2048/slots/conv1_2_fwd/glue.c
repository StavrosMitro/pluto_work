#ifdef NATIVE_REFERENCE
#define FC_REFERENCE 1
#endif
/* Adapted from flat_correction/four_v2048/driver_four.c. */
#include <stdint.h>
#include <stddef.h>
#if defined(FPGA) || defined(SPIKE)
#include "printf.h"
#else
#include <stdio.h>
#endif
#define N 32
#define C 32
#define K 32
#define H 32
#define CI 32
#define CO 32
#define WP 34
float I[1][32][1158] __attribute__((aligned(64)));
float W[32][32][3][3] __attribute__((aligned(64)));
static float (*D)[32][32][32];
static float (*input)[32][32][32];
float B[1][32][1088] __attribute__((aligned(64)));
float bias[32] __attribute__((aligned(64)));
unsigned active_kernel;
extern const unsigned kernel_count;
void run_case(void);
#ifndef FC_REFERENCE
extern const float expected[];
#endif
static inline uint64_t cycles(void){
#if defined(HOST_CHECK) || defined(FC_REFERENCE)
return 0;
#else
uint64_t t; asm volatile("fence; csrr %0, cycle":"=r"(t)::"memory");return t;
#endif
}
__attribute__((noinline)) static void zero(float *p,size_t left){
#if defined(HOST_CHECK) || defined(FC_REFERENCE)
for(size_t q=0;q<left;q++)p[q]=0;
#else
while(left){size_t vl;asm volatile("vsetvli %0,%1,e32,m8,ta,ma":"=r"(vl):"r"(left):"memory");asm volatile("vmv.v.i v24,0; vse32.v v24,(%0)"::"r"(p):"v24","v25","v26","v27","v28","v29","v30","v31","memory");p+=vl;left-=vl;}
#endif
}
__attribute__((noinline)) static void copy_row(float *d,const float *s,size_t left){
#if defined(HOST_CHECK) || defined(FC_REFERENCE)
for(size_t q=0;q<left;q++)d[q]=s[q];
#else
while(left){size_t vl;asm volatile("vsetvli %0,%1,e32,m8,ta,ma":"=r"(vl):"r"(left):"memory");asm volatile("vle32.v v24,(%0); vse32.v v24,(%1)"::"r"(s),"r"(d):"v24","v25","v26","v27","v28","v29","v30","v31","memory");d+=vl;s+=vl;left-=vl;}
#endif
}
static void poison(float *p,size_t count){for(size_t q=0;q<count;q++)p[q]=12345.0f;}
static float xv(int n,int c,int y,int x,int dataset){return (float)((n*3+c*5+y*7+x*2+dataset*3)%11-5);}
static float wv(int k,int c,int r,int s,int dataset){return (float)((k*3+c*5+r*7+s*11+dataset)%13-6);}
static void initialize(int dataset){
for(int n=0;n<N;n++)for(int c=0;c<CI;c++)for(int y=0;y<H;y++)for(int x=0;x<H;x++)input[n][c][y][x]=xv(n,c,y,x,dataset);
for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)W[k][c][r][s]=wv(k,c,r,s,dataset);
for(int k=0;k<K;k++)bias[k]=(float)(k%3-1);
}
__attribute__((noinline)) static void prepare(int sample){
zero((float*)I,sizeof(I)/sizeof(float));
for(int n=0;n<1;n++)for(int c=0;c<CI;c++)for(int y=0;y<H;y++)copy_row(&I[n][c][(y+1)*WP+1],&input[sample][c][y][0],H);
}
__attribute__((noinline)) static void dense_output(int sample){
#if defined(HOST_CHECK) || defined(FC_REFERENCE)
for(int n=0;n<1;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)for(int x=0;x<H;x++)D[sample][k][y][x]=B[n][k][y*WP+x];
#else
asm volatile("vsetvli zero,%0,e32,m8,ta,ma"::"r"((size_t)H):"memory");
for(int n=0;n<1;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)asm volatile("vle32.v v24,(%0); vse32.v v24,(%1)"::"r"(&B[n][k][y*WP]),"r"(&D[sample][k][y][0]):"v24","v25","v26","v27","v28","v29","v30","v31","memory");
#endif
}
#ifdef FC_REFERENCE
static void reference(int dataset){
for(int n=0;n<N;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)for(int x=0;x<H;x++){float sum=bias[k];
for(int c=0;c<CI;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++){int iy=y+r-1,ix=x+s-1;
if(iy>=0&&iy<H&&ix>=0&&ix<H)sum+=input[n][c][iy][ix]*W[k][c][r][s];}
D[n][k][y][x]=sum;}
}
#endif

void initialize_data(int data){initialize(data);}
#ifndef NATIVE_REFERENCE
#define F B

#include "kernel.c"

#undef F
#endif
void kernel(void){
#ifdef NATIVE_REFERENCE
reference(0);
#else
for(int sample=0;sample<32;sample++){prepare(sample);dse_g_m2_k8_c2_r3_s3_sl();dense_output(sample);}
#endif
}
float observe(size_t i){return ((float*)D)[i];}

/* ---- network entry points (appended by make_nets.py; everything above is the measurement harness) ---- */
#include <string.h>
void conv1_2_fwd_prep(const float *w, const float *b) { memcpy(W, w, sizeof W); memcpy(bias, b, sizeof bias); }
float *conv1_2_fwd_run(const float *in, float *out) { input = (void *)in; D = (void *)out; kernel(); return out; }

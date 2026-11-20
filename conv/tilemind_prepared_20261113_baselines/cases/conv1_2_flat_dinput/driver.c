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
float I[32][32][1158] __attribute__((aligned(64)));
float W[32][32][3][3] __attribute__((aligned(64)));
float D[32][32][32][32] __attribute__((aligned(64)));
static float input[32][32][32][32] __attribute__((aligned(64)));
float B[32][32][1088] __attribute__((aligned(64)));
static float RAW[32][32][3][3] __attribute__((aligned(64)));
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
for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)RAW[k][c][r][s]=wv(k,c,r,s,dataset);
}
__attribute__((noinline)) static void prepare(void){
zero((float*)I,sizeof(I)/sizeof(float));
for(int n=0;n<N;n++)for(int c=0;c<CI;c++)for(int y=0;y<H;y++)copy_row(&I[n][c][(y+1)*WP+1],&input[n][c][y][0],H);
for(int k=0;k<CO;k++)for(int c=0;c<CI;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)W[k][c][r][s]=RAW[c][k][2-r][2-s];
}
__attribute__((noinline)) static void dense_output(void){
#if defined(HOST_CHECK) || defined(FC_REFERENCE)
for(int n=0;n<N;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)for(int x=0;x<H;x++)D[n][k][y][x]=B[n][k][y*WP+x];
#else
asm volatile("vsetvli zero,%0,e32,m8,ta,ma"::"r"((size_t)H):"memory");
for(int n=0;n<N;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)asm volatile("vle32.v v24,(%0); vse32.v v24,(%1)"::"r"(&B[n][k][y*WP]),"r"(&D[n][k][y][0]):"v24","v25","v26","v27","v28","v29","v30","v31","memory");
#endif
}
#ifdef FC_REFERENCE
static void reference(int dataset){
for(int n=0;n<N;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)for(int x=0;x<H;x++){float sum=0.0f;
for(int c=0;c<CI;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++){int iy=y-r+1,ix=x-s+1;
if(iy>=0&&iy<H&&ix>=0&&ix<H)sum+=input[n][c][iy][ix]*RAW[c][k][r][s];}
D[n][k][y][x]=sum;}
}
#endif
int main(void){
#ifdef FPGA
extern char __bss_start[];extern char measurement_bss_end[] __asm__("timer");for(volatile char *p=__bss_start;p<measurement_bss_end;p++)*p=0;
#endif
unsigned failures=0;
#ifndef FC_REFERENCE
printf("MEASUREMENT case=conv1_2_flat_dinput N=32 DATASETS=1 count=%u\n",kernel_count);
#endif
for(active_kernel=0;active_kernel<kernel_count;active_kernel++){
#ifndef FC_REFERENCE
printf("BEGIN kernel=%u\n",active_kernel);
#endif
for(int dataset=0;dataset<1;dataset++){initialize(dataset);
#ifdef FC_REFERENCE
reference(dataset);
if(fwrite(D,1,sizeof(D),stdout)!=sizeof(D))return 2;
#else
poison((float*)I,sizeof(I)/sizeof(float));
poison((float*)D,sizeof(D)/sizeof(float));
poison((float*)B,sizeof(B)/sizeof(float));
poison((float*)W,sizeof(W)/sizeof(float));
uint64_t begin=cycles();prepare();run_case();dense_output();uint64_t elapsed=cycles()-begin;
size_t bad=0;for(size_t q=0;q<sizeof(D)/sizeof(float);q++)bad+=((float*)D)[q]!=expected[q];
failures+=bad!=0;
printf("RESULT kernel=%u data=%d total=%lu outputs=%lu bad=%lu\n",active_kernel,dataset,(unsigned long)elapsed,(unsigned long)(sizeof(D)/sizeof(float)),(unsigned long)bad);
#endif
}}
#ifndef FC_REFERENCE
printf("CHECK %s\n",failures?"FAIL":"PASS");
#endif
return failures!=0;}

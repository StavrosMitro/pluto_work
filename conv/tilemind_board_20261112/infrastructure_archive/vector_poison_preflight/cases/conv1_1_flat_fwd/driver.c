#include <stdint.h>
#include <stddef.h>
#include "printf.h"
#define N 32
#define C 3
#define K 32
#define H 32
#define CI 3
#define CO 32
#define WP 34
float I[32][3][1158] __attribute__((aligned(64)));
float W[32][3][3][3] __attribute__((aligned(64)));
float O[32][32][1088] __attribute__((aligned(64)));
float bias[32] __attribute__((aligned(64)));
float X[32][3][32][32] __attribute__((aligned(64)));
float D[32][32][32][32] __attribute__((aligned(64)));
extern const float expected[];
typedef struct { const char *name; void (*fn)(void); } entry_t;
extern const unsigned count; void invoke(unsigned);
#ifdef SPIKE
static volatile uint32_t progress_words[5];
#define PROGRESS progress_words
#else
#define PROGRESS ((volatile uint32_t*)0x50000060UL)
#endif
static void phase(unsigned i,unsigned p){PROGRESS[0]=i;PROGRESS[1]=p;asm volatile("fence":::"memory");}
static uint64_t cycles(void){uint64_t t;asm volatile("fence; csrr %0, cycle":"=r"(t)::"memory");return t;}
static float xv(int n,int c,int y,int x){return (float)((n*3+c*5+y*7+x*2)%11-5);}
static float wv(int k,int c,int r,int s){return (float)((k*3+c*2+r*5+s*4)%7-3);}
static void zero(float *p,size_t left){while(left){size_t vl;asm volatile("vsetvli %0,%1,e32,m8,ta,ma":"=r"(vl):"r"(left):"memory");asm volatile("vmv.v.i v24,0; vse32.v v24,(%0)"::"r"(p):"v24","v25","v26","v27","v28","v29","v30","v31","memory");p+=vl;left-=vl;}}
static void copy(float *d,const float *s,size_t left){while(left){size_t vl;asm volatile("vsetvli %0,%1,e32,m8,ta,ma":"=r"(vl):"r"(left):"memory");asm volatile("vle32.v v24,(%0); vse32.v v24,(%1)"::"r"(s),"r"(d):"v24","v25","v26","v27","v28","v29","v30","v31","memory");d+=vl;s+=vl;left-=vl;}}
static void poison(float *p,size_t left){uint32_t value=0x4640e400u;while(left){size_t vl;asm volatile("vsetvli %0,%1,e32,m8,ta,ma":"=r"(vl):"r"(left):"memory");asm volatile("vmv.v.x v24,%1; vse32.v v24,(%0)"::"r"(p),"r"(value):"v24","v25","v26","v27","v28","v29","v30","v31","memory");p+=vl;left-=vl;}}
static void initialize(void){
for(int n=0;n<N;n++)for(int c=0;c<CI;c++)for(int y=0;y<H;y++)for(int x=0;x<H;x++)X[n][c][y][x]=xv(n,c,y,x);
for(int k=0;k<CO;k++)for(int c=0;c<CI;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)W[k][c][r][s]=wv(k,c,r,s);
for(int k=0;k<CO;k++)bias[k]=(float)(k%3-1);
}
static void prepare(void){
zero((float*)I,sizeof(I)/4);
for(int n=0;n<N;n++)for(int c=0;c<CI;c++)for(int y=0;y<H;y++)copy(&I[n][c][(y+1)*WP+1],&X[n][c][y][0],H);
}
static void dense_output(void){
for(int n=0;n<N;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)copy(&D[n][k][y][0],&O[n][k][y*WP],H);
}
static unsigned check(void){unsigned bad=0;
for(int n=0;n<N;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)for(int x=0;x<H;x++){size_t q=((n*CO+k)*H+y)*WP+x;bad+=D[n][k][y][x]!=expected[q];}
return bad;}
int main(void){
#ifdef FPGA
phase(0,5); extern char __bss_start[]; extern char bss_end[] __asm__("timer"); for(volatile char *p=__bss_start;p<bss_end;p++)*p=0;
#endif
phase(0,0);initialize();unsigned failures=0;
printf("TILEMIND case=conv1_1_flat_fwd N=32 DATASETS=1 count=%u\n",count);
for(unsigned i=PROGRESS[4];i<count;i++){phase(i,31);poison((float*)O,sizeof(O)/4);phase(i,32);
poison((float*)D,sizeof(D)/4);phase(i,33);
printf("BEGIN %u\n",i);phase(i,34);phase(i,1);uint64_t t0=cycles();prepare();invoke(i);dense_output();uint64_t elapsed=cycles()-t0;phase(i,2);unsigned bad=check();failures+=bad!=0;
printf("CASE %u %s cycles=%lu checked=1048576 bad=%u\n",i,bad?"FAIL":"PASS",(unsigned long)elapsed,bad);
}printf("COMPLETE failures=%u\n",failures);phase(count,4);return failures!=0;}

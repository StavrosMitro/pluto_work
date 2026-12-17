/* Independent scatter reference for sampled im2col/GEMM validation.
 * One bounded exactly representable dataset: integer {-1,0,1}/8 values.
 * Integer oracle is independent of im2col ordering and GEMM implementation. */
#include <stdint.h>
#include <stddef.h>
#ifdef DW_HOST
#include <stdio.h>
#else
#include "printf.h"
#endif
#include "dweights.h"
static int64_t ref[K*C*9];
static uint32_t hash(uint32_t x) {x^=x>>16;x*=0x7feb352dU;x^=x>>15;x*=0x846ca68bU;return x^(x>>16);}
static int xv(int n,int c,int h,int w) {return (int)(hash((uint32_t)n*7817U+(uint32_t)c*997U+(uint32_t)h*37U+(uint32_t)w+913U)%3)-1;}
static int gv(int n,int k,int h,int w) {return (int)(hash((uint32_t)n*9151U+(uint32_t)k*613U+(uint32_t)h*41U+(uint32_t)w+2131U)%3)-1;}
typedef struct {unsigned long pack,gemm,combine,tiles;} dw_gemm_counters;
extern dw_gemm_counters dw_gemm_profile;
int main(void) {
  for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P+2;h++)for(int w=0;w<Q+2;w++)
    INPUT(n,c,h,w)=(h>0&&h<=P&&w>0&&w<=Q)?(float)xv(n,c,h-1,w-1)*0.125f:0;
  for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)
    UPSTREAM(n,k,h,w)=(float)gv(n,k,h,w)*0.125f;
#if LAYOUT == 2
  for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=0;h<P;h++)for(int w=Q;w<WP;w++)G[n][k][h*WP+w]=0;
#endif
  for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int x=0;x<P;x++)for(int y=0;y<Q;y++)
    for(int r=0;r<3;r++)for(int s=0;s<3;s++) {
      int h=x-r+1,w=y-s+1;
      if(h<0||h>=P||w<0||w>=Q)continue;
      int value=xv(n,c,x,y);
      for(int k=0;k<K;k++)ref[((k*C+c)*3+r)*3+s]+=(int64_t)value*gv(n,k,h,w);
    }
  for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)WEIGHT_GRAD(k,c,r,s)=123456;

  FILE *gold=fopen("gold.bin","wb"); if(!gold)return 90;
  for(size_t i=0;i<(size_t)K*C*9;i++) {
    float expected=(float)(int32_t)ref[i] * 0.015625f;
    if(fwrite(&expected,4,1,gold)!=1)return 91;
  }
  if(fclose(gold))return 92;
  dweight();size_t bad=0;
  for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++) {
    float expected=(float)(int32_t)ref[((k*C+c)*3+r)*3+s]*0.015625f;
    float actual=WEIGHT_GRAD(k,c,r,s);
    if(actual!=expected) {
      if(bad<3) {union {float f;unsigned u;} a={actual},e={expected};printf("BAD k=%d c=%d r=%d s=%d got_bits=%x expected_bits=%x\n",k,c,r,s,a.u,e.u);}
      bad++;
    }
  }
  printf("GEMM %s checked=%lu bad=%lu datasets=1 pack=%lu gemm=%lu combine=%lu tiles=%lu\n",
    bad?"FAIL":"PASS",(unsigned long)K*C*9,(unsigned long)bad,dw_gemm_profile.pack,dw_gemm_profile.gemm,dw_gemm_profile.combine,dw_gemm_profile.tiles);
  return bad?1:0;
}

/* Independent input-position scatter dW reference, unpadded coordinate math.
 * Generated gather kernels never serve as the oracle. One bounded dataset. */
#include <stdint.h>
#include "printf.h"

#include "dweights.h"
static int xvalue(int n,int c,int h,int w) {return (n*3+c*5+h*2+w*7)%9-4;}
static int gvalue(int n,int k,int h,int w) {return (n*7+k*3+h*2+w*5)%11-5;}
static size_t index_of(int k,int c,int r,int s) {return (((size_t)k*C+c)*3+r)*3+s;}

extern const float dw_gold[];
int main(void) {


  for(int n=0;n<N;n++)for(int c=0;c<C;c++)
    for(int h=0;h<P+2;h++)for(int w=0;w<Q+2;w++)
      INPUT(n,c,h,w)=(h>0&&h<=P&&w>0&&w<=Q)?xvalue(n,c,h-1,w-1):0;
  for(int n=0;n<N;n++)for(int k=0;k<K;k++)
    for(int h=0;h<P;h++)for(int w=0;w<Q;w++)UPSTREAM(n,k,h,w)=gvalue(n,k,h,w);
#if LAYOUT == 2
  for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=0;h<P;h++)
    for(int w=Q;w<WP;w++)G[n][k][h*WP+w]=0.0f;
  for(int n=0;n<N;n++)for(int c=0;c<C;c++) {
    I[n][c][(P+2)*WP]=0.0f; I[n][c][(P+2)*WP+1]=0.0f;
  }
#endif
  for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)
    WEIGHT_GRAD(k,c,r,s)=16777216.0f; /* Outside exact expected-value bound. */

  for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)WEIGHT_GRAD(k,c,r,s)=123456;
  unsigned long before,after;
  asm volatile("fence; csrr %0, instret" : "=r"(before) :: "memory");
  dweight();
  asm volatile("fence; csrr %0, instret" : "=r"(after) :: "memory");
  size_t bad=0,checked=0;
  for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++) {
    size_t i=((k*C+c)*3+r)*3+s;
    float value=WEIGHT_GRAD(k,c,r,s);
    if(value!=dw_gold[i]) {
      if(bad<3) {union{float f;unsigned u;}a={value},e={dw_gold[i]};printf("BAD k=%d c=%d r=%d s=%d got=%x expected=%x\n",k,c,r,s,a.u,e.u);}
      bad++;
    }
    checked++;
  }
  printf("BACKWARD %s checked=%lu bad=%lu instret=%lu datasets=1\n",bad?"FAIL":"PASS",(unsigned long)checked,(unsigned long)bad,after-before);
return bad?1:0;
}

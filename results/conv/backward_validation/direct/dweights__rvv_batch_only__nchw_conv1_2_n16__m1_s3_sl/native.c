/* Independent input-position scatter dW reference, unpadded coordinate math.
 * Generated gather kernels never serve as the oracle. One bounded dataset. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "dweights.h"
static int xvalue(int n,int c,int h,int w) {return (n*3+c*5+h*2+w*7)%9-4;}
static int gvalue(int n,int k,int h,int w) {return (n*7+k*3+h*2+w*5)%11-5;}
static size_t index_of(int k,int c,int r,int s) {return (((size_t)k*C+c)*3+r)*3+s;}
int main(void) {
  const size_t count=(size_t)K*C*9;
  int64_t *ref=calloc(count,sizeof(*ref));
  if(!ref)return 2;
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
  uint64_t contributions=0;
  for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int x=0;x<P;x++)for(int y=0;y<Q;y++)
    for(int r=0;r<3;r++)for(int s=0;s<3;s++) {
      int h=x-r+1,w=y-s+1;
      if(h<0||h>=P||w<0||w>=Q)continue;
      int value=xvalue(n,c,x,y);
      for(int k=0;k<K;k++) {
        ref[index_of(k,c,r,s)]+=(int64_t)value*gvalue(n,k,h,w);
        contributions++;
      }
    }

  FILE *gold=fopen("gold.bin","wb"); if(!gold)return 90;
  for(size_t i=0;i<(size_t)K*C*9;i++) {
    float expected=(float)(int32_t)ref[i];
    if(fwrite(&expected,4,1,gold)!=1)return 91;
  }
  if(fclose(gold))return 92;
  return 0;
  size_t bad=0;int64_t checksum=0;
  for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++) {
    size_t i=index_of(k,c,r,s);float actual=WEIGHT_GRAD(k,c,r,s);
    if(actual!=(float)ref[i]) {
      if(bad<3)printf("BAD k=%d c=%d r=%d s=%d got=%.9g expected=%lld\n",k,c,r,s,actual,(long long)ref[i]);
      bad++;
    }
    checksum+=ref[i]*(int64_t)(i%13+1);
  }
  printf("RESULT %s checked=%zu mismatches=%zu checksum=%lld valid_contributions=%llu dense_macs=%llu stream_macs=%llu datasets=1\n",
    bad?"FAIL":"PASS",count,bad,(long long)checksum,(unsigned long long)contributions,
    (unsigned long long)N*C*K*P*Q*9,
    (unsigned long long)N*C*K*P*(Q+(LAYOUT==2?2:0))*9);
  free(ref);return bad?1:0;
}

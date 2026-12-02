#include "scalar.h"
#ifndef N
#define N 32
#endif
#define Q (H*W)
#define D (C*9)
static float xp[N*C*(H+2)*(W+2)],dy[N*K*Q];
static uint32_t offsets[Q*D];
static struct { float before[32],data[K*D],after[32]; } output;
extern const float expected[2*K*D];
void ENTRY(const float *,const float *,const uint32_t *,float *);

static float x_value(int seed,int n,int c,int y,int x) {
  return (float)((n*17+c*7+y*5+x*3+seed*11)%5)-2;
}
static float y_value(int seed,int n,int k,int y,int x) {
  return (float)((n*13+k*3+y*7+x*11+seed*5)%7)-3;
}
int main(void) {
  const dw_geometry geometry={C,H+2,W+2,H,W,3,3,1,1,1,1};
  if(dw_vector_offsets(&geometry,offsets,Q*D)) return 1;
  for(int seed=0;seed<2;seed++) {
    for(int n=0;n<N;n++) for(int c=0;c<C;c++) for(int y=0;y<H+2;y++) for(int x=0;x<W+2;x++)
      xp[((n*C+c)*(H+2)+y)*(W+2)+x]=(y && y<=H && x && x<=W)?x_value(seed,n,c,y-1,x-1):0;
    for(int n=0;n<N;n++) for(int k=0;k<K;k++) for(int y=0;y<H;y++) for(int x=0;x<W;x++)
      dy[((n*K+k)*H+y)*W+x]=y_value(seed,n,k,y,x);
    for(int i=0;i<32;i++) output.before[i]=output.after[i]=999999;
    for(int i=0;i<K*D;i++) output.data[i]=999999;
    ENTRY(xp,dy,offsets,output.data);
    for(int i=0;i<K*D;i++) if(output.data[i]!=expected[seed*K*D+i]) return 2;
    for(int i=0;i<32;i++) if(output.before[i]!=999999 || output.after[i]!=999999) return 3;
    for(int n=0;n<N;n++) for(int c=0;c<C;c++) for(int y=0;y<H+2;y++) for(int x=0;x<W+2;x++) {
      float want=(y && y<=H && x && x<=W)?x_value(seed,n,c,y-1,x-1):0;
      if(xp[((n*C+c)*(H+2)+y)*(W+2)+x]!=want) return 4;
    }
    for(int n=0;n<N;n++) for(int k=0;k<K;k++) for(int y=0;y<H;y++) for(int x=0;x<W;x++)
      if(dy[((n*K+k)*H+y)*W+x]!=y_value(seed,n,k,y,x)) return 5;
  }
  return 0;
}

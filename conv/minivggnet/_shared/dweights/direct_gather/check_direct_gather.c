#include "direct_gather.h"
#ifndef N
#define N 2
#define C 3
#define K 2
#define H 4
#define W 5
#endif
#define D (C*9)
static float x[N*C*H*W], dy[N*K*H*W], xp[N*C*(H+2)*(W+2)], out[K*D];
static uint32_t lut[H*W*D];
int main(void) {
  dw_direct_offsets(lut,C,H,W);
  for(int seed=0;seed<2;seed++) {
    for(int i=0;i<N*C*H*W;i++) x[i]=(float)((i*7+seed*3)%9)-4;
    for(int i=0;i<N*K*H*W;i++) dy[i]=(float)((i*11+seed)%7)-3;
    for(int n=0;n<N;n++) for(int c=0;c<C;c++) for(int y=0;y<H+2;y++) for(int z=0;z<W+2;z++)
      xp[((n*C+c)*(H+2)+y)*(W+2)+z]=(y>0 && y<=H && z>0 && z<=W)?x[((n*C+c)*H+y-1)*W+z-1]:0;
    for(int i=0;i<K*D;i++) out[i]=999999;
    dw_direct_gather(xp,dy,lut,out,N,C,K,H,W);
    for(int k=0;k<K;k++) for(int c=0;c<C;c++) for(int r=0;r<3;r++) for(int s=0;s<3;s++) {
      double sum=0;
      for(int n=0;n<N;n++) for(int y=0;y<H;y++) for(int z=0;z<W;z++) {
        int yy=y+r-1, zz=z+s-1;
        if(yy>=0 && yy<H && zz>=0 && zz<W)
          sum+=(double)x[((n*C+c)*H+yy)*W+zz]*dy[((n*K+k)*H+y)*W+z];
      }
      if(out[k*D+c*9+r*3+s]!=(float)sum) return 1;
    }
  }
  return 0;
}

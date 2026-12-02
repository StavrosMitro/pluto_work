#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define N 32
#define Q (H*W)
#define D (C*9)
float xp[N*C*(H+2)*(W+2)],dy[N*K*Q],dw[K*D],gold[K*D];
#ifndef NO_PLUTO
extern float A[K][N*Q],B[N*Q][D],O[K][D];
void dw_packed_gemm(void);
#endif
void ENTRY(const float*,const float*,const uint32_t*,float*);
int main(int argc,char **argv) {
 for(int dataset=0;dataset<2;dataset++) {
  for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int y=0;y<H+2;y++)for(int x=0;x<W+2;x++) {
   int yy=y-1,xx=x-1;float value=0;
   if(y>0 && y<=H && x>0 && x<=W)
    value=dataset?((n*19+c*11+yy*7+xx*5)%11-5)*0.125f:(float)((n*17+c*7+yy*5+xx*3)%5)-2;
   xp[((n*C+c)*(H+2)+y)*(W+2)+x]=value;
  }
  for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int y=0;y<H;y++)for(int x=0;x<W;x++)
   dy[((n*K+k)*H+y)*W+x]=dataset?((n*23+k*17+y*3+x*7)%13-6)*0.0625f:(float)((n*13+k*3+y*7+x*11)%7)-3;
  if(dataset==0 && argc>1) {
   FILE *f=fopen(argv[1],"rb");if(!f || fread(gold,sizeof(float),K*D,f)!=K*D)return 2;fclose(f);
  } else {
   for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++) {
    double sum=0;
    for(int n=0;n<N;n++)for(int y=0;y<H;y++)for(int x=0;x<W;x++)
     sum+=(double)dy[((n*K+k)*H+y)*W+x]*xp[((n*C+c)*(H+2)+y+r)*(W+2)+x+s];
    gold[(k*C+c)*9+r*3+s]=(float)sum;
   }
  }
#ifndef NO_PLUTO
  for(int k=0;k<K;k++)for(int n=0;n<N;n++)for(int q=0;q<Q;q++)A[k][n*Q+q]=dy[(n*K+k)*Q+q];
  for(int n=0;n<N;n++)for(int q=0;q<Q;q++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)
   B[n*Q+q][(c*3+r)*3+s]=xp[((n*C+c)*(H+2)+q/W+r)*(W+2)+q%W+s];
  for(int k=0;k<K;k++)for(int d=0;d<D;d++)O[k][d]=0;
  dw_packed_gemm();
  for(int i=0;i<K*D;i++)if(((float*)O)[i]!=gold[i]){printf("PLUTO FAIL data=%d i=%d\n",dataset,i);return 3;}
#endif
  for(int i=0;i<K*D;i++)dw[i]=1234567;
  ENTRY(xp,dy,0,dw);
  for(int i=0;i<K*D;i++)if(dw[i]!=gold[i]){printf("LOWERING FAIL data=%d i=%d actual=%f expected=%f\n",dataset,i,dw[i],gold[i]);return 4;}
  printf("PASS data=%d outputs=%d\n",dataset,K*D);
 }
 return 0;
}

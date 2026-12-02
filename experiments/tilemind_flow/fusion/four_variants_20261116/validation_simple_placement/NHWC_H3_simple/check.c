#include "host_source.c"
#include <stdio.h>
#include <math.h>
#include <stdint.h>
static float xv(int n,int c,int y,int x,int d) {
 if(d==0)return 1.0f;if(d==2)return 0.0f;
 return (float)((n*7+c*3+y*5+x*11+d*13)%17-8)*0.25f;
}
static float wv(int k,int c,int r,int s,int d) {
 if(d==0) {int first=c<32;return k%3==0 ? (first?-2.0f:1.0f) : k%3==1 ? (first?-1.0f:2.0f) : (first?-1.0f:1.0f);}
 return (float)((k*11+c*5+r*7+s*3+d)%13-6)*0.25f;
}
static float bv(int k,int d) {return d==0 ? 0.0f : d==2 ? (float)(k%3-1) : (float)(k%5-2)*0.5f;}
static unsigned bits(float f) {union {float f;unsigned u;}v;v.f=f;return v.u;}
static float ref_mean[64],ref_var[64];
int main(void) {
 for(int d=0;d<3;d++) {
  for(size_t q=0;q<sizeof(I)/sizeof(float);q++)((float*)I)[q]=0;
  for(size_t q=0;q<sizeof(O)/sizeof(float);q++)((float*)O)[q]=1234567.0f;
  for(size_t q=0;q<sizeof(R)/sizeof(float);q++)((float*)R)[q]=1234567.0f;
for(int n=0;n<32;n++)for(int c=0;c<64;c++)for(int y=0;y<16;y++)for(int x=0;x<16;x++)I[n][y+1][x+1][c]=xv(n,c,y,x,d);
for(int k=0;k<64;k++){bias[k]=bv(k,d);for(int c=0;c<64;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)W[r][s][c][k]=wv(k,c,r,s,d);}
for(int k=0;k<64;k++) {
 bn_mean[k]=999;bn_var[k]=888;
 bn_gamma[k]=(float)(k%7-3)*0.125f;bn_beta[k]=(float)(k%11-5)*0.25f;
 bn_running_mean[k]=(float)(k%13-6)*0.25f;
 bn_running_var[k]=0.5f+(float)k/32.0f;
}
for(size_t q=0;q<sizeof(Y)/sizeof(float);q++){((float*)Y)[q]=7654321.0f;((float*)Xnorm)[q]=7654321.0f;}
for(size_t q=0;q<sizeof(P)/sizeof(float);q++) {
 ((float*)P)[q]=1234567.0f;((int*)PoolIdx)[q]=-99;
}
forward_relu_bn_pool();
size_t bad=0,checked=0,positive=0,negative=0,zero=0;
for(int n=0;n<32;n++)for(int k=0;k<64;k++)for(int y=0;y<16;y++)for(int x=0;x<16;x++){double sum=bv(k,d);
for(int c=0;c<64;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++){
int iy=y+r-1,ix=x+s-1;
if(iy>=0&&iy<16&&ix>=0&&ix<16)sum+=(double)xv(n,c,iy,ix,d)*wv(k,c,r,s,d);
}
float raw=(float)sum;float relu=raw>0.0f?raw:0.0f;
bad+=bits(O[n][y][x][k])!=bits(raw)||bits(R[n][y][x][k])!=bits(relu);
checked++;positive+=raw>0;negative+=raw<0;zero+=raw==0;
}
printf("FUSION_CHECK data=%d outputs=%lu bad=%lu positive=%lu negative=%lu zero=%lu\n",d,(unsigned long)checked,(unsigned long)bad,(unsigned long)positive,(unsigned long)negative,(unsigned long)zero);
if(bad||((d==0||d==2)&&(!positive||!negative||!zero)))return 1;
size_t bn_bad=0;
for(int k=0;k<64;k++) {
 float mean=0.0f;
 for(int n=0;n<32;n++)for(int y=0;y<16;y++)for(int x=0;x<16;x++) mean+=R[n][y][x][k];
 mean*=1.0f/8192;
 float var=0.0f;
 for(int n=0;n<32;n++)for(int y=0;y<16;y++)for(int x=0;x<16;x++){float diff=R[n][y][x][k]-mean;var+=diff*diff;}
 var*=1.0f/8192;
 ref_mean[k]=mean;ref_var[k]=var;
 float N=(float)8192;float bessel=N/(N-1.0f);
 float rm=(1.0f-0.1f)*((float)(k%13-6)*0.25f)+0.1f*mean;
 float rv=(1.0f-0.1f)*(0.5f+(float)k/32.0f)+0.1f*(var*bessel);
 bn_bad+=bits(bn_mean[k])!=bits(mean)||bits(bn_var[k])!=bits(var)||bits(bn_running_mean[k])!=bits(rm)||bits(bn_running_var[k])!=bits(rv);
}
for(int n=0;n<32;n++)for(int k=0;k<64;k++){
 float inv=1.0f/sqrtf(ref_var[k]+0.00001);
 for(int y=0;y<16;y++)for(int x=0;x<16;x++){
  float xn=(R[n][y][x][k]-ref_mean[k])*inv;
  float expected_y=bn_gamma[k]*xn+bn_beta[k];
  bn_bad+=bits(Xnorm[n][y][x][k])!=bits(xn)||bits(Y[n][y][x][k])!=bits(expected_y);
 }
}
printf("BN_CHECK data=%d outputs=%d bad=%lu\n",d,524288,(unsigned long)bn_bad);
if(bn_bad)return 2;
size_t pool_bad=0,pool_checked=0,tie_windows=0;
for(int n=0;n<32;n++)for(int k=0;k<64;k++)for(int py=0;py<8;py++)for(int px=0;px<8;px++) {
 float best=-INFINITY;int winner=-1,matches=0;
 for(int dx=0;dx<2;dx++)for(int dy=0;dy<2;dy++) {
  float value=Y[n][2*py+dy][2*px+dx][k];
  if(value>best){best=value;winner=dy*2+dx;}
 }
 for(int dx=0;dx<2;dx++)for(int dy=0;dy<2;dy++)matches+=(Y[n][2*py+dy][2*px+dx][k]==best);
 tie_windows+=matches>1;
 pool_bad+=bits(P[n][py][px][k])!=bits(best)||PoolIdx[n][py][px][k]!=winner;
 pool_checked++;
}
printf("POOL_CHECK data=%d outputs=%lu bad=%lu ties=%lu\n",d,(unsigned long)pool_checked,(unsigned long)pool_bad,(unsigned long)tie_windows);
if(pool_bad||!tie_windows)return 4;
}
puts("FUSION CHECK PASS");return 0;
}

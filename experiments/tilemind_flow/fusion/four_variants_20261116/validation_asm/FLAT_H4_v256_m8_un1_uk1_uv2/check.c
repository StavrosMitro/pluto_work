#include "host_source.c"
#include <stdio.h>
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
int main(void) {
 for(int d=0;d<3;d++) {
  for(size_t q=0;q<sizeof(I)/sizeof(float);q++)((float*)I)[q]=0;
  for(size_t q=0;q<sizeof(O)/sizeof(float);q++)((float*)O)[q]=1234567.0f;
  for(size_t q=0;q<sizeof(R)/sizeof(float);q++)((float*)R)[q]=1234567.0f;
for(int n=0;n<32;n++)for(int c=0;c<64;c++)for(int y=0;y<16;y++)for(int x=0;x<16;x++)I[n][c][(y+1)*18+(x+1)]=xv(n,c,y,x,d);
for(int k=0;k<64;k++){bias[k]=bv(k,d);for(int c=0;c<64;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)W[k][c][r][s]=wv(k,c,r,s,d);}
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
for(int n=0;n<32;n++)for(int k=0;k<64;k++)for(int y=0;y<16;y++)for(int x=0;x<18;x++){double sum=bv(k,d);
for(int c=0;c<64;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++){
int q=(y+r)*18+x+s;int iy=q/18-1,ix=q%18-1;
if(iy>=0&&iy<16&&ix>=0&&ix<16)sum+=(double)xv(n,c,iy,ix,d)*wv(k,c,r,s,d);
}
float raw=(float)sum;float relu=raw>0.0f?raw:0.0f;
bad+=bits(O[n][k][(y)*18+(x)])!=bits(raw)||bits(R[n][k][(y)*18+(x)])!=bits(relu);
checked++;positive+=raw>0;negative+=raw<0;zero+=raw==0;
}
printf("FUSION_CHECK data=%d outputs=%lu bad=%lu positive=%lu negative=%lu zero=%lu\n",d,(unsigned long)checked,(unsigned long)bad,(unsigned long)positive,(unsigned long)negative,(unsigned long)zero);
if(bad||((d==0||d==2)&&(!positive||!negative||!zero)))return 1;
size_t bn_bad=0,guard_sensitive=0;
for(int k=0;k<64;k++) {
 float mean=0.0f;
 for(int n=0;n<32;n++)for(int y=0;y<16;y++)for(int x=0;x<16;x++)mean+=R[n][k][y*18+x];
 mean*=1.0f/8192;
 float var=0.0f;
 for(int n=0;n<32;n++)for(int y=0;y<16;y++)for(int x=0;x<16;x++) {
  float diff=R[n][k][y*18+x]-mean;var+=diff*diff;
 }
 var*=1.0f/8192;
 float rm=(1.0f-0.1f)*((float)(k%13-6)*0.25f)+0.1f*mean;
 float rv=(1.0f-0.1f)*(0.5f+(float)k/32.0f)+0.1f*(var*((float)8192/((float)8192-1.0f)));
 bn_bad+=bits(bn_mean[k])!=bits(mean)||bits(bn_var[k])!=bits(var)||bits(bn_running_mean[k])!=bits(rm)||bits(bn_running_var[k])!=bits(rv);
 float inv=1.0f/sqrtf(var+0.00001);
 for(int n=0;n<32;n++)for(int y=0;y<16;y++)for(int x=0;x<16;x++) {
  float xn=(R[n][k][y*18+x]-mean)*inv;
  float expected_y=bn_gamma[k]*xn+bn_beta[k];
  bn_bad+=bits(Xnorm[n][k][y][x])!=bits(xn)||bits(Y[n][k][y][x])!=bits(expected_y);
 }
 float wrong=0.0f;
 for(int n=0;n<32;n++)for(int t=0;t<288;t++)wrong+=R[n][k][t];
 wrong*=1.0f/9216;
 guard_sensitive+=bits(wrong)!=bits(mean);
}
printf("BN_CHECK data=%d outputs=524288 bad=%lu guard_sensitive=%lu\n",d,(unsigned long)bn_bad,(unsigned long)guard_sensitive);
if(bn_bad || ((d==0||d==1)&&!guard_sensitive))return 3;
size_t pool_bad=0,pool_checked=0,tie_windows=0;
for(int n=0;n<32;n++)for(int k=0;k<64;k++)for(int py=0;py<8;py++)for(int px=0;px<8;px++) {
 float best=-INFINITY;int winner=-1,matches=0;
 for(int dx=0;dx<2;dx++)for(int dy=0;dy<2;dy++) {
  float value=Y[n][k][2*py+dy][2*px+dx];
  if(value>best){best=value;winner=dy*2+dx;}
 }
 for(int dx=0;dx<2;dx++)for(int dy=0;dy<2;dy++)matches+=(Y[n][k][2*py+dy][2*px+dx]==best);
 tie_windows+=matches>1;
 pool_bad+=bits(P[n][k][py][px])!=bits(best)||PoolIdx[n][k][py][px]!=winner;
 pool_checked++;
}
printf("POOL_CHECK data=%d outputs=%lu bad=%lu ties=%lu\n",d,(unsigned long)pool_checked,(unsigned long)pool_bad,(unsigned long)tie_windows);
if(pool_bad||!tie_windows)return 4;
}
puts("FUSION CHECK PASS");return 0;
}

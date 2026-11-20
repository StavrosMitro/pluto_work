#include "source.c"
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
for(int n=0;n<32;n++)for(int c=0;c<64;c++)for(int y=0;y<16;y++)for(int x=0;x<16;x++)I[n][c][y+1][x+1]=xv(n,c,y,x,d);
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
FILE *f=fopen(d?"expected.bin":"expected.bin",d?"ab":"wb");if(!f)return 2;
if(fwrite(O,1,sizeof(O),f)!=sizeof(O))return 3;
if(fwrite(R,1,sizeof(R),f)!=sizeof(R))return 3;
if(fwrite(Xnorm,1,sizeof(Xnorm),f)!=sizeof(Xnorm))return 3;
if(fwrite(Y,1,sizeof(Y),f)!=sizeof(Y))return 3;
if(fwrite(P,1,sizeof(P),f)!=sizeof(P))return 3;
if(fwrite(PoolIdx,1,sizeof(PoolIdx),f)!=sizeof(PoolIdx))return 3;
if(fwrite(bn_mean,1,sizeof(bn_mean),f)!=sizeof(bn_mean))return 3;
if(fwrite(bn_var,1,sizeof(bn_var),f)!=sizeof(bn_var))return 3;
if(fwrite(bn_running_mean,1,sizeof(bn_running_mean),f)!=sizeof(bn_running_mean))return 3;
if(fwrite(bn_running_var,1,sizeof(bn_running_var),f)!=sizeof(bn_running_var))return 3;
if(fwrite(bn_sum,1,sizeof(bn_sum),f)!=sizeof(bn_sum))return 3;
if(fwrite(bn_sqsum,1,sizeof(bn_sqsum),f)!=sizeof(bn_sqsum))return 3;
if(fwrite(bn_invstd,1,sizeof(bn_invstd),f)!=sizeof(bn_invstd))return 3;
if(fclose(f))return 4;
}
return 0;
}

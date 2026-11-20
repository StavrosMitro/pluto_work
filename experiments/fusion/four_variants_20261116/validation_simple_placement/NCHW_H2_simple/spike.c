#include "source.c"
#include <printf.h>
extern const unsigned char expected[];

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
size_t bad=0;const unsigned char *want=expected+(size_t)d*(sizeof(O)+sizeof(R)+sizeof(Xnorm)+sizeof(Y)+sizeof(P)+sizeof(PoolIdx)+sizeof(bn_mean)+sizeof(bn_var)+sizeof(bn_running_mean)+sizeof(bn_running_var)+sizeof(bn_sum)+sizeof(bn_sqsum)+sizeof(bn_invstd));
for(size_t q=0;q<sizeof(O);q++)bad+=((const unsigned char*)O)[q]!=want[q];want+=sizeof(O);
for(size_t q=0;q<sizeof(R);q++)bad+=((const unsigned char*)R)[q]!=want[q];want+=sizeof(R);
for(size_t q=0;q<sizeof(Xnorm);q++)bad+=((const unsigned char*)Xnorm)[q]!=want[q];want+=sizeof(Xnorm);
for(size_t q=0;q<sizeof(Y);q++)bad+=((const unsigned char*)Y)[q]!=want[q];want+=sizeof(Y);
for(size_t q=0;q<sizeof(P);q++)bad+=((const unsigned char*)P)[q]!=want[q];want+=sizeof(P);
for(size_t q=0;q<sizeof(PoolIdx);q++)bad+=((const unsigned char*)PoolIdx)[q]!=want[q];want+=sizeof(PoolIdx);
for(size_t q=0;q<sizeof(bn_mean);q++)bad+=((const unsigned char*)bn_mean)[q]!=want[q];want+=sizeof(bn_mean);
for(size_t q=0;q<sizeof(bn_var);q++)bad+=((const unsigned char*)bn_var)[q]!=want[q];want+=sizeof(bn_var);
for(size_t q=0;q<sizeof(bn_running_mean);q++)bad+=((const unsigned char*)bn_running_mean)[q]!=want[q];want+=sizeof(bn_running_mean);
for(size_t q=0;q<sizeof(bn_running_var);q++)bad+=((const unsigned char*)bn_running_var)[q]!=want[q];want+=sizeof(bn_running_var);
for(size_t q=0;q<sizeof(bn_sum);q++)bad+=((const unsigned char*)bn_sum)[q]!=want[q];want+=sizeof(bn_sum);
for(size_t q=0;q<sizeof(bn_sqsum);q++)bad+=((const unsigned char*)bn_sqsum)[q]!=want[q];want+=sizeof(bn_sqsum);
for(size_t q=0;q<sizeof(bn_invstd);q++)bad+=((const unsigned char*)bn_invstd)[q]!=want[q];want+=sizeof(bn_invstd);
printf_("RVV_CHECK data=%d bad=%lu\n",d,(unsigned long)bad);if(bad)return 1;
}
printf_("RVV PASS\n");return 0;
}

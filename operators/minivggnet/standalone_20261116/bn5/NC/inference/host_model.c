#include <math.h>
#include "fusion_rvv.h"
#include <string.h>

static inline float operator_exp_scalar(float input){
 float x=fmaxf(fminf(input,88.3762626647949f),-88.3762626647949f);
 float fx=x*1.44269504088896341f;fx=fx+0.5f;
 float tmp=(float)(int)fx;fx=tmp-(fx<tmp?1.0f:0.0f);
 tmp=fx*0.693359375f;x=x-tmp;tmp=fx*(-2.12194440e-4f);x=x-tmp;
 float z=x*x;float y=1.9875691500E-4f;
 y=y*x;y=y+1.3981999507E-3f;y=y*x;y=y+8.3334519073E-3f;
 y=y*x;y=y+4.1665795894E-2f;y=y*x;y=y+1.6666665459E-1f;
 y=y*x;y=y+5.0000001201E-1f;y=y*z;y=y+x;y=y+1.0f;
 uint32_t bits=(uint32_t)((int)fx+127)<<23;float scale;memcpy(&scale,&bits,4);
 return y*scale;
}
static inline fv f_exp(fv a,size_t n){fv r;for(size_t i=0;i<n;i++)r.x[i]=operator_exp_scalar(a.x[i]);return r;}
static inline mv m_not(mv a,size_t n){mv r;for(size_t i=0;i<n;i++)r.x[i]=!a.x[i];return r;}
static inline fv f_mload(const float *p,ptrdiff_t stride,mv m,size_t n){fv r;for(size_t i=0;i<n;i++)if(m.x[i])r.x[i]=*(const float*)((const char*)p+i*stride);return r;}
static inline fv f_maskadd(fv a,fv b,mv m,size_t n){fv r;for(size_t i=0;i<n;i++)if(m.x[i])r.x[i]=a.x[i]+b.x[i];return r;}
static inline void f_mstore(float *p,ptrdiff_t stride,fv a,mv m,size_t n){for(size_t i=0;i<n;i++)if(m.x[i])*(float*)((char*)p+i*stride)=a.x[i];}
static inline float f_maxred(fv a,float seed,size_t n){for(size_t i=0;i<n;i++)if(a.x[i]>seed)seed=a.x[i];return seed;}

#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][1][1][512];
float Y[32][1][1][512];
float Xnorm[32][1][1][512];
float DY[32][1][1][512];
float DX[32][1][1][512];
float DXnorm[32][1][1][512];
float bn_gamma[512];
float bn_beta[512];
float bn_mean[512];
float bn_var[512];
float running_mean[512];
float running_var[512];
float bn_sum[512];
float bn_sqsum[512];
float invstd[512];
float DG[512];
float DB[512];
float S1[512];
float S2[512];
void kernel(void)
{
int s1;
int s2;
int s3;
register int l0;
register int u0;
int t1;
int t2;
int t3;
int t4;
int t5;
int t6;
int t7;
int t8;
register int lbv;
register int ubv;
for (t5 = 0; t5 <= 511; t5++)
{
  invstd[t5] = 1.0f / sqrtf(running_var[t5] + 0.00001);
  ;
}

for(t5 = 0;t5 <= 511;t5++){
{t7 = 0;for(;t7+15<=(31);t7+=16){size_t rv_vl1=16;{
fv rv_v2=f_splat((float)(bn_gamma[t5]),rv_vl1);
fv rv_v3=f_load(&I[t7][0][0][t5],2048,rv_vl1);
fv rv_v4=f_splat((float)(running_mean[t5]),rv_vl1);
fv rv_v5=f_sub(rv_v3,rv_v4,rv_vl1);
fv rv_v6=f_mul(rv_v2,rv_v5,rv_vl1);
fv rv_v7=f_splat((float)(invstd[t5]),rv_vl1);
fv rv_v8=f_mul(rv_v6,rv_v7,rv_vl1);
fv rv_v9=f_splat((float)(bn_beta[t5]),rv_vl1);
fv rv_v10=f_add(rv_v8,rv_v9,rv_vl1);
f_store(&Y[t7][0][0][t5],2048,rv_v10,rv_vl1);
}}if(t7<=(31)){size_t rv_vl1=f_vl((size_t)(((31)-t7)/1+1));{
fv rv_v2=f_splat((float)(bn_gamma[t5]),rv_vl1);
fv rv_v3=f_load(&I[t7][0][0][t5],2048,rv_vl1);
fv rv_v4=f_splat((float)(running_mean[t5]),rv_vl1);
fv rv_v5=f_sub(rv_v3,rv_v4,rv_vl1);
fv rv_v6=f_mul(rv_v2,rv_v5,rv_vl1);
fv rv_v7=f_splat((float)(invstd[t5]),rv_vl1);
fv rv_v8=f_mul(rv_v6,rv_v7,rv_vl1);
fv rv_v9=f_splat((float)(bn_beta[t5]),rv_vl1);
fv rv_v10=f_add(rv_v8,rv_v9,rv_vl1);
f_store(&Y[t7][0][0][t5],2048,rv_v10,rv_vl1);
}t7+=(int)rv_vl1*1;}}
}
}

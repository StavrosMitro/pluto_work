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
float I[32][16][16][64];
float Y[32][16][16][64];
float Xnorm[32][16][16][64];
float DY[32][16][16][64];
float DX[32][16][16][64];
float DXnorm[32][16][16][64];
float bn_gamma[64];
float bn_beta[64];
float bn_mean[64];
float bn_var[64];
float running_mean[64];
float running_var[64];
float bn_sum[64];
float bn_sqsum[64];
float invstd[64];
float DG[64];
float DB[64];
float S1[64];
float S2[64];
void kernel(void)
{
int s1;
int s2;
int s3;
int s4;
int s5;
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
int t9;
int t10;
int t11;
int t12;
int t13;
int t14;
int t15;
int t16;
register int lbv;
register int ubv;
for(t2 = 0;t2 <= 1;t2++){
for (t9 = 32 * t2; t9 <= ((32 * t2) + 31); t9++)
{
  invstd[t9] = 1.0f / sqrtf(running_var[t9] + 0.00001);
  ;
}

for(t6 = 0;t6 <= 1;t6++){
for(t9 = 32 * t2;t9 <= ((32 * t2) + 31);t9++){
for(t11 = 0;t11 <= 15;t11++){
for(t13 = 8 * t6;t13 <= ((8 * t6) + 7);t13++){
{t15 = 0;for(;t15+15<=(31);t15+=16){size_t rv_vl1=16;{
fv rv_v2=f_splat((float)(bn_gamma[t9]),rv_vl1);
fv rv_v3=f_load(&I[t15][t11][t13][t9],65536,rv_vl1);
fv rv_v4=f_splat((float)(running_mean[t9]),rv_vl1);
fv rv_v5=f_sub(rv_v3,rv_v4,rv_vl1);
fv rv_v6=f_mul(rv_v2,rv_v5,rv_vl1);
fv rv_v7=f_splat((float)(invstd[t9]),rv_vl1);
fv rv_v8=f_mul(rv_v6,rv_v7,rv_vl1);
fv rv_v9=f_splat((float)(bn_beta[t9]),rv_vl1);
fv rv_v10=f_add(rv_v8,rv_v9,rv_vl1);
f_store(&Y[t15][t11][t13][t9],65536,rv_v10,rv_vl1);
}}if(t15<=(31)){size_t rv_vl1=f_vl((size_t)(((31)-t15)/1+1));{
fv rv_v2=f_splat((float)(bn_gamma[t9]),rv_vl1);
fv rv_v3=f_load(&I[t15][t11][t13][t9],65536,rv_vl1);
fv rv_v4=f_splat((float)(running_mean[t9]),rv_vl1);
fv rv_v5=f_sub(rv_v3,rv_v4,rv_vl1);
fv rv_v6=f_mul(rv_v2,rv_v5,rv_vl1);
fv rv_v7=f_splat((float)(invstd[t9]),rv_vl1);
fv rv_v8=f_mul(rv_v6,rv_v7,rv_vl1);
fv rv_v9=f_splat((float)(bn_beta[t9]),rv_vl1);
fv rv_v10=f_add(rv_v8,rv_v9,rv_vl1);
f_store(&Y[t15][t11][t13][t9],65536,rv_v10,rv_vl1);
}t15+=(int)rv_vl1*1;}}
}
}
}
}
}
}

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
int s4;
int s5;
int s6;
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
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl1=16;{
fv rv_v2=f_splat((float)(0.0f),rv_vl1);
f_store(&bn_sqsum[t5],4,rv_v2,rv_vl1);
}}if(t5<=(511)){size_t rv_vl1=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v2=f_splat((float)(0.0f),rv_vl1);
f_store(&bn_sqsum[t5],4,rv_v2,rv_vl1);
}t5+=(int)rv_vl1*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl3=16;{
fv rv_v4=f_splat((float)(0.0f),rv_vl3);
f_store(&bn_sum[t5],4,rv_v4,rv_vl3);
}}if(t5<=(511)){size_t rv_vl3=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v4=f_splat((float)(0.0f),rv_vl3);
f_store(&bn_sum[t5],4,rv_v4,rv_vl3);
}t5+=(int)rv_vl3*1;}}
for(t5 = 0;t5 <= 511;t5++){
{t7 = 0;for(;t7+15<=(31);t7+=16){size_t rv_vl5=16;{
fv rv_v6=f_load(&I[t7][0][0][t5],2048,rv_vl5);
bn_sum[t5]=f_red(rv_v6,bn_sum[t5],rv_vl5);
}}if(t7<=(31)){size_t rv_vl5=f_vl((size_t)(((31)-t7)/1+1));{
fv rv_v6=f_load(&I[t7][0][0][t5],2048,rv_vl5);
bn_sum[t5]=f_red(rv_v6,bn_sum[t5],rv_vl5);
}t7+=(int)rv_vl5*1;}}
}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl7=16;{
fv rv_v8=f_load(&bn_sum[t5],4,rv_vl7);
fv rv_v9=f_splat((float)(1.0f / 32),rv_vl7);
fv rv_v10=f_mul(rv_v8,rv_v9,rv_vl7);
f_store(&bn_mean[t5],4,rv_v10,rv_vl7);
}}if(t5<=(511)){size_t rv_vl7=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v8=f_load(&bn_sum[t5],4,rv_vl7);
fv rv_v9=f_splat((float)(1.0f / 32),rv_vl7);
fv rv_v10=f_mul(rv_v8,rv_v9,rv_vl7);
f_store(&bn_mean[t5],4,rv_v10,rv_vl7);
}t5+=(int)rv_vl7*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl11=16;{
fv rv_v12=f_splat((float)(1.0f - 0.1f),rv_vl11);
fv rv_v13=f_load(&running_mean[t5],4,rv_vl11);
fv rv_v14=f_mul(rv_v12,rv_v13,rv_vl11);
fv rv_v15=f_splat((float)(0.1f),rv_vl11);
fv rv_v16=f_load(&bn_mean[t5],4,rv_vl11);
fv rv_v17=f_mul(rv_v15,rv_v16,rv_vl11);
fv rv_v18=f_add(rv_v14,rv_v17,rv_vl11);
f_store(&running_mean[t5],4,rv_v18,rv_vl11);
}}if(t5<=(511)){size_t rv_vl11=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v12=f_splat((float)(1.0f - 0.1f),rv_vl11);
fv rv_v13=f_load(&running_mean[t5],4,rv_vl11);
fv rv_v14=f_mul(rv_v12,rv_v13,rv_vl11);
fv rv_v15=f_splat((float)(0.1f),rv_vl11);
fv rv_v16=f_load(&bn_mean[t5],4,rv_vl11);
fv rv_v17=f_mul(rv_v15,rv_v16,rv_vl11);
fv rv_v18=f_add(rv_v14,rv_v17,rv_vl11);
f_store(&running_mean[t5],4,rv_v18,rv_vl11);
}t5+=(int)rv_vl11*1;}}
for(t5 = 0;t5 <= 511;t5++){
{t7 = 31;for(;t7+15<=(62);t7+=16){size_t rv_vl19=16;{
fv rv_v20=f_load(&I[t7 - 31][0][0][t5],2048,rv_vl19);
fv rv_v21=f_splat((float)(bn_mean[t5]),rv_vl19);
fv rv_v22=f_sub(rv_v20,rv_v21,rv_vl19);
fv rv_v23=f_mul(rv_v22,rv_v22,rv_vl19);
bn_sqsum[t5]=f_red(rv_v23,bn_sqsum[t5],rv_vl19);
}}if(t7<=(62)){size_t rv_vl19=f_vl((size_t)(((62)-t7)/1+1));{
fv rv_v20=f_load(&I[t7 - 31][0][0][t5],2048,rv_vl19);
fv rv_v21=f_splat((float)(bn_mean[t5]),rv_vl19);
fv rv_v22=f_sub(rv_v20,rv_v21,rv_vl19);
fv rv_v23=f_mul(rv_v22,rv_v22,rv_vl19);
bn_sqsum[t5]=f_red(rv_v23,bn_sqsum[t5],rv_vl19);
}t7+=(int)rv_vl19*1;}}
}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl24=16;{
fv rv_v25=f_load(&bn_sqsum[t5],4,rv_vl24);
fv rv_v26=f_splat((float)(1.0f / 32),rv_vl24);
fv rv_v27=f_mul(rv_v25,rv_v26,rv_vl24);
f_store(&bn_var[t5],4,rv_v27,rv_vl24);
}}if(t5<=(511)){size_t rv_vl24=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v25=f_load(&bn_sqsum[t5],4,rv_vl24);
fv rv_v26=f_splat((float)(1.0f / 32),rv_vl24);
fv rv_v27=f_mul(rv_v25,rv_v26,rv_vl24);
f_store(&bn_var[t5],4,rv_v27,rv_vl24);
}t5+=(int)rv_vl24*1;}}
for (t5 = 0; t5 <= 511; t5++)
{
  invstd[t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl28=16;{
fv rv_v29=f_load(&I[0][0][0][t5],4,rv_vl28);
fv rv_v30=f_load(&bn_mean[t5],4,rv_vl28);
fv rv_v31=f_sub(rv_v29,rv_v30,rv_vl28);
fv rv_v32=f_load(&invstd[t5],4,rv_vl28);
fv rv_v33=f_mul(rv_v31,rv_v32,rv_vl28);
f_store(&Xnorm[0][0][0][t5],4,rv_v33,rv_vl28);
}}if(t5<=(511)){size_t rv_vl28=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v29=f_load(&I[0][0][0][t5],4,rv_vl28);
fv rv_v30=f_load(&bn_mean[t5],4,rv_vl28);
fv rv_v31=f_sub(rv_v29,rv_v30,rv_vl28);
fv rv_v32=f_load(&invstd[t5],4,rv_vl28);
fv rv_v33=f_mul(rv_v31,rv_v32,rv_vl28);
f_store(&Xnorm[0][0][0][t5],4,rv_v33,rv_vl28);
}t5+=(int)rv_vl28*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl34=16;{
fv rv_v35=f_load(&bn_gamma[t5],4,rv_vl34);
fv rv_v36=f_load(&Xnorm[0][0][0][t5],4,rv_vl34);
fv rv_v37=f_mul(rv_v35,rv_v36,rv_vl34);
fv rv_v38=f_load(&bn_beta[t5],4,rv_vl34);
fv rv_v39=f_add(rv_v37,rv_v38,rv_vl34);
f_store(&Y[0][0][0][t5],4,rv_v39,rv_vl34);
}}if(t5<=(511)){size_t rv_vl34=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v35=f_load(&bn_gamma[t5],4,rv_vl34);
fv rv_v36=f_load(&Xnorm[0][0][0][t5],4,rv_vl34);
fv rv_v37=f_mul(rv_v35,rv_v36,rv_vl34);
fv rv_v38=f_load(&bn_beta[t5],4,rv_vl34);
fv rv_v39=f_add(rv_v37,rv_v38,rv_vl34);
f_store(&Y[0][0][0][t5],4,rv_v39,rv_vl34);
}t5+=(int)rv_vl34*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl40=16;{
fv rv_v41=f_splat((float)(1.0f - 0.1f),rv_vl40);
fv rv_v42=f_load(&running_var[t5],4,rv_vl40);
fv rv_v43=f_mul(rv_v41,rv_v42,rv_vl40);
fv rv_v44=f_splat((float)(0.1f),rv_vl40);
fv rv_v45=f_load(&bn_var[t5],4,rv_vl40);
fv rv_v46=f_splat((float)(((float) 32) / (((float) 32) - 1.0f)),rv_vl40);
fv rv_v47=f_mul(rv_v45,rv_v46,rv_vl40);
fv rv_v48=f_mul(rv_v44,rv_v47,rv_vl40);
fv rv_v49=f_add(rv_v43,rv_v48,rv_vl40);
f_store(&running_var[t5],4,rv_v49,rv_vl40);
}}if(t5<=(511)){size_t rv_vl40=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v41=f_splat((float)(1.0f - 0.1f),rv_vl40);
fv rv_v42=f_load(&running_var[t5],4,rv_vl40);
fv rv_v43=f_mul(rv_v41,rv_v42,rv_vl40);
fv rv_v44=f_splat((float)(0.1f),rv_vl40);
fv rv_v45=f_load(&bn_var[t5],4,rv_vl40);
fv rv_v46=f_splat((float)(((float) 32) / (((float) 32) - 1.0f)),rv_vl40);
fv rv_v47=f_mul(rv_v45,rv_v46,rv_vl40);
fv rv_v48=f_mul(rv_v44,rv_v47,rv_vl40);
fv rv_v49=f_add(rv_v43,rv_v48,rv_vl40);
f_store(&running_var[t5],4,rv_v49,rv_vl40);
}t5+=(int)rv_vl40*1;}}
for(t5 = 0;t5 <= 511;t5++){
{t7 = 63;for(;t7+15<=(93);t7+=16){size_t rv_vl50=16;{
fv rv_v51=f_load(&I[t7 - 62][0][0][t5],2048,rv_vl50);
fv rv_v52=f_splat((float)(bn_mean[t5]),rv_vl50);
fv rv_v53=f_sub(rv_v51,rv_v52,rv_vl50);
fv rv_v54=f_splat((float)(invstd[t5]),rv_vl50);
fv rv_v55=f_mul(rv_v53,rv_v54,rv_vl50);
f_store(&Xnorm[t7 - 62][0][0][t5],2048,rv_v55,rv_vl50);
fv rv_v56=f_splat((float)(bn_gamma[t5]),rv_vl50);
fv rv_v57=f_mul(rv_v56,rv_v55,rv_vl50);
fv rv_v58=f_splat((float)(bn_beta[t5]),rv_vl50);
fv rv_v59=f_add(rv_v57,rv_v58,rv_vl50);
f_store(&Y[t7 - 62][0][0][t5],2048,rv_v59,rv_vl50);
}}if(t7<=(93)){size_t rv_vl50=f_vl((size_t)(((93)-t7)/1+1));{
fv rv_v51=f_load(&I[t7 - 62][0][0][t5],2048,rv_vl50);
fv rv_v52=f_splat((float)(bn_mean[t5]),rv_vl50);
fv rv_v53=f_sub(rv_v51,rv_v52,rv_vl50);
fv rv_v54=f_splat((float)(invstd[t5]),rv_vl50);
fv rv_v55=f_mul(rv_v53,rv_v54,rv_vl50);
f_store(&Xnorm[t7 - 62][0][0][t5],2048,rv_v55,rv_vl50);
fv rv_v56=f_splat((float)(bn_gamma[t5]),rv_vl50);
fv rv_v57=f_mul(rv_v56,rv_v55,rv_vl50);
fv rv_v58=f_splat((float)(bn_beta[t5]),rv_vl50);
fv rv_v59=f_add(rv_v57,rv_v58,rv_vl50);
f_store(&Y[t7 - 62][0][0][t5],2048,rv_v59,rv_vl50);
}t7+=(int)rv_vl50*1;}}
}
}

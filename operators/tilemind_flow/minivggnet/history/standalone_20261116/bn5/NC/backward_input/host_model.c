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
fv rv_v2=f_load(&DY[0][0][0][t5],4,rv_vl1);
fv rv_v3=f_load(&bn_gamma[t5],4,rv_vl1);
fv rv_v4=f_mul(rv_v2,rv_v3,rv_vl1);
f_store(&DXnorm[0][0][0][t5],4,rv_v4,rv_vl1);
}}if(t5<=(511)){size_t rv_vl1=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v2=f_load(&DY[0][0][0][t5],4,rv_vl1);
fv rv_v3=f_load(&bn_gamma[t5],4,rv_vl1);
fv rv_v4=f_mul(rv_v2,rv_v3,rv_vl1);
f_store(&DXnorm[0][0][0][t5],4,rv_v4,rv_vl1);
}t5+=(int)rv_vl1*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl5=16;{
fv rv_v6=f_splat((float)(0.0f),rv_vl5);
f_store(&S2[t5],4,rv_v6,rv_vl5);
}}if(t5<=(511)){size_t rv_vl5=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v6=f_splat((float)(0.0f),rv_vl5);
f_store(&S2[t5],4,rv_v6,rv_vl5);
}t5+=(int)rv_vl5*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl7=16;{
fv rv_v8=f_load(&DXnorm[0][0][0][t5],4,rv_vl7);
fv rv_v9=f_load(&Xnorm[0][0][0][t5],4,rv_vl7);
fv rv_v10=f_mul(rv_v8,rv_v9,rv_vl7);
fv rv_v11=f_load(&S2[t5],4,rv_vl7);
fv rv_v12=f_add(rv_v11,rv_v10,rv_vl7);
f_store(&S2[t5],4,rv_v12,rv_vl7);
}}if(t5<=(511)){size_t rv_vl7=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v8=f_load(&DXnorm[0][0][0][t5],4,rv_vl7);
fv rv_v9=f_load(&Xnorm[0][0][0][t5],4,rv_vl7);
fv rv_v10=f_mul(rv_v8,rv_v9,rv_vl7);
fv rv_v11=f_load(&S2[t5],4,rv_vl7);
fv rv_v12=f_add(rv_v11,rv_v10,rv_vl7);
f_store(&S2[t5],4,rv_v12,rv_vl7);
}t5+=(int)rv_vl7*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl13=16;{
fv rv_v14=f_splat((float)(0.0f),rv_vl13);
f_store(&S1[t5],4,rv_v14,rv_vl13);
}}if(t5<=(511)){size_t rv_vl13=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v14=f_splat((float)(0.0f),rv_vl13);
f_store(&S1[t5],4,rv_v14,rv_vl13);
}t5+=(int)rv_vl13*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl15=16;{
fv rv_v16=f_load(&DXnorm[0][0][0][t5],4,rv_vl15);
fv rv_v17=f_load(&S1[t5],4,rv_vl15);
fv rv_v18=f_add(rv_v17,rv_v16,rv_vl15);
f_store(&S1[t5],4,rv_v18,rv_vl15);
}}if(t5<=(511)){size_t rv_vl15=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v16=f_load(&DXnorm[0][0][0][t5],4,rv_vl15);
fv rv_v17=f_load(&S1[t5],4,rv_vl15);
fv rv_v18=f_add(rv_v17,rv_v16,rv_vl15);
f_store(&S1[t5],4,rv_v18,rv_vl15);
}t5+=(int)rv_vl15*1;}}
for(t5 = 0;t5 <= 511;t5++){
{t7 = 1;for(;t7+15<=(30);t7+=16){size_t rv_vl19=16;{
fv rv_v20=f_load(&DY[t7][0][0][t5],2048,rv_vl19);
fv rv_v21=f_splat((float)(bn_gamma[t5]),rv_vl19);
fv rv_v22=f_mul(rv_v20,rv_v21,rv_vl19);
f_store(&DXnorm[t7][0][0][t5],2048,rv_v22,rv_vl19);
fv rv_v23=f_load(&Xnorm[t7][0][0][t5],2048,rv_vl19);
fv rv_v24=f_mul(rv_v22,rv_v23,rv_vl19);
S2[t5]=f_red(rv_v24,S2[t5],rv_vl19);
S1[t5]=f_red(rv_v22,S1[t5],rv_vl19);
}}if(t7<=(30)){size_t rv_vl19=f_vl((size_t)(((30)-t7)/1+1));{
fv rv_v20=f_load(&DY[t7][0][0][t5],2048,rv_vl19);
fv rv_v21=f_splat((float)(bn_gamma[t5]),rv_vl19);
fv rv_v22=f_mul(rv_v20,rv_v21,rv_vl19);
f_store(&DXnorm[t7][0][0][t5],2048,rv_v22,rv_vl19);
fv rv_v23=f_load(&Xnorm[t7][0][0][t5],2048,rv_vl19);
fv rv_v24=f_mul(rv_v22,rv_v23,rv_vl19);
S2[t5]=f_red(rv_v24,S2[t5],rv_vl19);
S1[t5]=f_red(rv_v22,S1[t5],rv_vl19);
}t7+=(int)rv_vl19*1;}}
}
for (t5 = 0; t5 <= 511; t5++)
{
  invstd[t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl25=16;{
fv rv_v26=f_load(&DY[31][0][0][t5],4,rv_vl25);
fv rv_v27=f_load(&bn_gamma[t5],4,rv_vl25);
fv rv_v28=f_mul(rv_v26,rv_v27,rv_vl25);
f_store(&DXnorm[31][0][0][t5],4,rv_v28,rv_vl25);
}}if(t5<=(511)){size_t rv_vl25=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v26=f_load(&DY[31][0][0][t5],4,rv_vl25);
fv rv_v27=f_load(&bn_gamma[t5],4,rv_vl25);
fv rv_v28=f_mul(rv_v26,rv_v27,rv_vl25);
f_store(&DXnorm[31][0][0][t5],4,rv_v28,rv_vl25);
}t5+=(int)rv_vl25*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl29=16;{
fv rv_v30=f_load(&DXnorm[31][0][0][t5],4,rv_vl29);
fv rv_v31=f_load(&Xnorm[31][0][0][t5],4,rv_vl29);
fv rv_v32=f_mul(rv_v30,rv_v31,rv_vl29);
fv rv_v33=f_load(&S2[t5],4,rv_vl29);
fv rv_v34=f_add(rv_v33,rv_v32,rv_vl29);
f_store(&S2[t5],4,rv_v34,rv_vl29);
}}if(t5<=(511)){size_t rv_vl29=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v30=f_load(&DXnorm[31][0][0][t5],4,rv_vl29);
fv rv_v31=f_load(&Xnorm[31][0][0][t5],4,rv_vl29);
fv rv_v32=f_mul(rv_v30,rv_v31,rv_vl29);
fv rv_v33=f_load(&S2[t5],4,rv_vl29);
fv rv_v34=f_add(rv_v33,rv_v32,rv_vl29);
f_store(&S2[t5],4,rv_v34,rv_vl29);
}t5+=(int)rv_vl29*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl35=16;{
fv rv_v36=f_load(&DXnorm[31][0][0][t5],4,rv_vl35);
fv rv_v37=f_load(&S1[t5],4,rv_vl35);
fv rv_v38=f_add(rv_v37,rv_v36,rv_vl35);
f_store(&S1[t5],4,rv_v38,rv_vl35);
}}if(t5<=(511)){size_t rv_vl35=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v36=f_load(&DXnorm[31][0][0][t5],4,rv_vl35);
fv rv_v37=f_load(&S1[t5],4,rv_vl35);
fv rv_v38=f_add(rv_v37,rv_v36,rv_vl35);
f_store(&S1[t5],4,rv_v38,rv_vl35);
}t5+=(int)rv_vl35*1;}}
for(t5 = 0;t5 <= 511;t5++){
{t7 = 31;for(;t7+15<=(62);t7+=16){size_t rv_vl39=16;{
fv rv_v40=f_splat((float)(invstd[t5]),rv_vl39);
fv rv_v41=f_load(&DXnorm[t7 - 31][0][0][t5],2048,rv_vl39);
fv rv_v42=f_splat((float)(S1[t5]),rv_vl39);
fv rv_v43=f_load(&Xnorm[t7 - 31][0][0][t5],2048,rv_vl39);
fv rv_v44=f_splat((float)(S2[t5]),rv_vl39);
fv rv_v45=f_mul(rv_v43,rv_v44,rv_vl39);
fv rv_v46=f_add(rv_v42,rv_v45,rv_vl39);
fv rv_v47=f_splat((float)((float) 32),rv_vl39);
fv rv_v48=f_div(rv_v46,rv_v47,rv_vl39);
fv rv_v49=f_sub(rv_v41,rv_v48,rv_vl39);
fv rv_v50=f_mul(rv_v40,rv_v49,rv_vl39);
f_store(&DX[t7 - 31][0][0][t5],2048,rv_v50,rv_vl39);
}}if(t7<=(62)){size_t rv_vl39=f_vl((size_t)(((62)-t7)/1+1));{
fv rv_v40=f_splat((float)(invstd[t5]),rv_vl39);
fv rv_v41=f_load(&DXnorm[t7 - 31][0][0][t5],2048,rv_vl39);
fv rv_v42=f_splat((float)(S1[t5]),rv_vl39);
fv rv_v43=f_load(&Xnorm[t7 - 31][0][0][t5],2048,rv_vl39);
fv rv_v44=f_splat((float)(S2[t5]),rv_vl39);
fv rv_v45=f_mul(rv_v43,rv_v44,rv_vl39);
fv rv_v46=f_add(rv_v42,rv_v45,rv_vl39);
fv rv_v47=f_splat((float)((float) 32),rv_vl39);
fv rv_v48=f_div(rv_v46,rv_v47,rv_vl39);
fv rv_v49=f_sub(rv_v41,rv_v48,rv_vl39);
fv rv_v50=f_mul(rv_v40,rv_v49,rv_vl39);
f_store(&DX[t7 - 31][0][0][t5],2048,rv_v50,rv_vl39);
}t7+=(int)rv_vl39*1;}}
}
}

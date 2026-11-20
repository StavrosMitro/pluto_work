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
float I[32][32][32][32];
float Y[32][32][32][32];
float Xnorm[32][32][32][32];
float DY[32][32][32][32];
float DX[32][32][32][32];
float DXnorm[32][32][32][32];
float bn_gamma[32];
float bn_beta[32];
float bn_mean[32];
float bn_var[32];
float running_mean[32];
float running_var[32];
float bn_sum[32];
float bn_sqsum[32];
float invstd[32];
float DG[32];
float DB[32];
float S1[32];
float S2[32];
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
int t9;
int t10;
int t11;
int t12;
register int lbv;
register int ubv;
for(t2 = 0;t2 <= 3;t2++){
for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
{
  invstd[t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

for(t4 = 0;t4 <= 3;t4++){
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 8 * t4;t7 <= ((8 * t4) + 7);t7++){
for(t9 = 0;t9 <= 31;t9++){
{t11 = 0;for(;t11+15<=(31);t11+=16){size_t rv_vl1=16;{
fv rv_v2=f_load(&DY[t7][t9][t11][t5],128,rv_vl1);
fv rv_v3=f_splat((float)(bn_gamma[t5]),rv_vl1);
fv rv_v4=f_mul(rv_v2,rv_v3,rv_vl1);
f_store(&DXnorm[t7][t9][t11][t5],128,rv_v4,rv_vl1);
}}if(t11<=(31)){size_t rv_vl1=f_vl((size_t)(((31)-t11)/1+1));{
fv rv_v2=f_load(&DY[t7][t9][t11][t5],128,rv_vl1);
fv rv_v3=f_splat((float)(bn_gamma[t5]),rv_vl1);
fv rv_v4=f_mul(rv_v2,rv_v3,rv_vl1);
f_store(&DXnorm[t7][t9][t11][t5],128,rv_v4,rv_vl1);
}t11+=(int)rv_vl1*1;}}
}
}
}
}
{t5 = 8 * t2;size_t rv_vl5=8;{
fv rv_v6=f_splat((float)(0.0f),rv_vl5);
f_store(&DB[t5],4,rv_v6,rv_vl5);
}t5+=8;}
for(t4 = 0;t4 <= 3;t4++){
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 8 * t4;t7 <= ((8 * t4) + 7);t7++){
for(t9 = 0;t9 <= 31;t9++){
{t11 = 0;for(;t11+15<=(31);t11+=16){size_t rv_vl7=16;{
fv rv_v8=f_load(&DY[t7][t9][t11][t5],128,rv_vl7);
DB[t5]=f_red(rv_v8,DB[t5],rv_vl7);
}}if(t11<=(31)){size_t rv_vl7=f_vl((size_t)(((31)-t11)/1+1));{
fv rv_v8=f_load(&DY[t7][t9][t11][t5],128,rv_vl7);
DB[t5]=f_red(rv_v8,DB[t5],rv_vl7);
}t11+=(int)rv_vl7*1;}}
}
}
}
}
{t5 = 8 * t2;size_t rv_vl9=8;{
fv rv_v10=f_splat((float)(0.0f),rv_vl9);
f_store(&DG[t5],4,rv_v10,rv_vl9);
}t5+=8;}
for(t4 = 0;t4 <= 3;t4++){
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 8 * t4;t7 <= ((8 * t4) + 7);t7++){
for(t9 = 0;t9 <= 31;t9++){
{t11 = 0;for(;t11+15<=(31);t11+=16){size_t rv_vl11=16;{
fv rv_v12=f_load(&Xnorm[t7][t9][t11][t5],128,rv_vl11);
fv rv_v13=f_load(&DY[t7][t9][t11][t5],128,rv_vl11);
fv rv_v14=f_mul(rv_v12,rv_v13,rv_vl11);
DG[t5]=f_red(rv_v14,DG[t5],rv_vl11);
}}if(t11<=(31)){size_t rv_vl11=f_vl((size_t)(((31)-t11)/1+1));{
fv rv_v12=f_load(&Xnorm[t7][t9][t11][t5],128,rv_vl11);
fv rv_v13=f_load(&DY[t7][t9][t11][t5],128,rv_vl11);
fv rv_v14=f_mul(rv_v12,rv_v13,rv_vl11);
DG[t5]=f_red(rv_v14,DG[t5],rv_vl11);
}t11+=(int)rv_vl11*1;}}
}
}
}
}
{t5 = 8 * t2;size_t rv_vl15=8;{
fv rv_v16=f_splat((float)(0.0f),rv_vl15);
f_store(&S2[t5],4,rv_v16,rv_vl15);
}t5+=8;}
for(t4 = 0;t4 <= 3;t4++){
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 8 * t4;t7 <= ((8 * t4) + 7);t7++){
for(t9 = 0;t9 <= 31;t9++){
{t11 = 0;for(;t11+15<=(31);t11+=16){size_t rv_vl17=16;{
fv rv_v18=f_load(&DXnorm[t7][t9][t11][t5],128,rv_vl17);
fv rv_v19=f_load(&Xnorm[t7][t9][t11][t5],128,rv_vl17);
fv rv_v20=f_mul(rv_v18,rv_v19,rv_vl17);
S2[t5]=f_red(rv_v20,S2[t5],rv_vl17);
}}if(t11<=(31)){size_t rv_vl17=f_vl((size_t)(((31)-t11)/1+1));{
fv rv_v18=f_load(&DXnorm[t7][t9][t11][t5],128,rv_vl17);
fv rv_v19=f_load(&Xnorm[t7][t9][t11][t5],128,rv_vl17);
fv rv_v20=f_mul(rv_v18,rv_v19,rv_vl17);
S2[t5]=f_red(rv_v20,S2[t5],rv_vl17);
}t11+=(int)rv_vl17*1;}}
}
}
}
}
{t5 = 8 * t2;size_t rv_vl21=8;{
fv rv_v22=f_splat((float)(0.0f),rv_vl21);
f_store(&S1[t5],4,rv_v22,rv_vl21);
}t5+=8;}
for(t4 = 0;t4 <= 3;t4++){
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 8 * t4;t7 <= ((8 * t4) + 7);t7++){
for(t9 = 0;t9 <= 31;t9++){
{t11 = 0;for(;t11+15<=(31);t11+=16){size_t rv_vl23=16;{
fv rv_v24=f_load(&DXnorm[t7][t9][t11][t5],128,rv_vl23);
S1[t5]=f_red(rv_v24,S1[t5],rv_vl23);
}}if(t11<=(31)){size_t rv_vl23=f_vl((size_t)(((31)-t11)/1+1));{
fv rv_v24=f_load(&DXnorm[t7][t9][t11][t5],128,rv_vl23);
S1[t5]=f_red(rv_v24,S1[t5],rv_vl23);
}t11+=(int)rv_vl23*1;}}
}
}
}
}
for(t4 = 0;t4 <= 3;t4++){
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 8 * t4;t7 <= ((8 * t4) + 7);t7++){
for(t9 = 0;t9 <= 31;t9++){
{t11 = 0;for(;t11+15<=(31);t11+=16){size_t rv_vl25=16;{
fv rv_v26=f_splat((float)(invstd[t5]),rv_vl25);
fv rv_v27=f_load(&DXnorm[t7][t9][t11][t5],128,rv_vl25);
fv rv_v28=f_splat((float)(S1[t5]),rv_vl25);
fv rv_v29=f_load(&Xnorm[t7][t9][t11][t5],128,rv_vl25);
fv rv_v30=f_splat((float)(S2[t5]),rv_vl25);
fv rv_v31=f_mul(rv_v29,rv_v30,rv_vl25);
fv rv_v32=f_add(rv_v28,rv_v31,rv_vl25);
fv rv_v33=f_splat((float)((float) 32768),rv_vl25);
fv rv_v34=f_div(rv_v32,rv_v33,rv_vl25);
fv rv_v35=f_sub(rv_v27,rv_v34,rv_vl25);
fv rv_v36=f_mul(rv_v26,rv_v35,rv_vl25);
f_store(&DX[t7][t9][t11][t5],128,rv_v36,rv_vl25);
}}if(t11<=(31)){size_t rv_vl25=f_vl((size_t)(((31)-t11)/1+1));{
fv rv_v26=f_splat((float)(invstd[t5]),rv_vl25);
fv rv_v27=f_load(&DXnorm[t7][t9][t11][t5],128,rv_vl25);
fv rv_v28=f_splat((float)(S1[t5]),rv_vl25);
fv rv_v29=f_load(&Xnorm[t7][t9][t11][t5],128,rv_vl25);
fv rv_v30=f_splat((float)(S2[t5]),rv_vl25);
fv rv_v31=f_mul(rv_v29,rv_v30,rv_vl25);
fv rv_v32=f_add(rv_v28,rv_v31,rv_vl25);
fv rv_v33=f_splat((float)((float) 32768),rv_vl25);
fv rv_v34=f_div(rv_v32,rv_v33,rv_vl25);
fv rv_v35=f_sub(rv_v27,rv_v34,rv_vl25);
fv rv_v36=f_mul(rv_v26,rv_v35,rv_vl25);
f_store(&DX[t7][t9][t11][t5],128,rv_v36,rv_vl25);
}t11+=(int)rv_vl25*1;}}
}
}
}
}
}
}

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

static inline fv f_index(int first,size_t n){fv r;for(size_t j=0;j<n;j++)r.x[j]=(float)(first+(int)j);return r;}
static inline fv f_msub(fv x,fv y,mv mask,size_t n){fv r={0};for(size_t j=0;j<n;j++)if(mask.x[j])r.x[j]=x.x[j]-y.x[j];return r;}
static inline fv f_mmul(fv x,fv y,mv mask,size_t n){fv r={0};for(size_t j=0;j<n;j++)if(mask.x[j])r.x[j]=x.x[j]*y.x[j];return r;}

#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][100];
float Y[32][100];
float total[32];
void kernel(void)
{
int lbv;
int operator_batch;
int t1;
int t2;
int t3;
int t4;
int ubv;
for(operator_batch = 0;operator_batch < (32 - 1);operator_batch += 2){
total[operator_batch + 0] = 0.0f;
total[operator_batch + 1] = 0.0f;


{t4 = 0;for(;t4+31<=(99);t4+=32){size_t rv_vl1=32;{
fv rv_v2=f_load(&I[operator_batch + 0][t4],4,rv_vl1);
fv rv_v3=f_exp(rv_v2,rv_vl1);
total[operator_batch + 0]=f_red(rv_v3,total[operator_batch + 0],rv_vl1);
fv rv_v4=f_load(&I[operator_batch + 1][t4],4,rv_vl1);
fv rv_v5=f_exp(rv_v4,rv_vl1);
total[operator_batch + 1]=f_red(rv_v5,total[operator_batch + 1],rv_vl1);
}}{size_t rv_vl1=4;{
fv rv_v6=f_load(&I[operator_batch + 0][t4],4,rv_vl1);
fv rv_v7=f_exp(rv_v6,rv_vl1);
total[operator_batch + 0]=f_red(rv_v7,total[operator_batch + 0],rv_vl1);
fv rv_v8=f_load(&I[operator_batch + 1][t4],4,rv_vl1);
fv rv_v9=f_exp(rv_v8,rv_vl1);
total[operator_batch + 1]=f_red(rv_v9,total[operator_batch + 1],rv_vl1);
}}t4+=4;}




{t4 = 0;for(;t4+95<=(99);t4+=96){size_t rv_vl10=32;{
fv rv_v11=f_load(&I[operator_batch + 0][t4],4,rv_vl10);
fv rv_v12=f_exp(rv_v11,rv_vl10);
fv rv_v13=f_splat((float)(total[operator_batch + 0]),rv_vl10);
fv rv_v14=f_div(rv_v12,rv_v13,rv_vl10);
fv rv_v15=f_load(&I[operator_batch + 1][t4],4,rv_vl10);
fv rv_v16=f_exp(rv_v15,rv_vl10);
fv rv_v17=f_splat((float)(total[operator_batch + 1]),rv_vl10);
fv rv_v18=f_div(rv_v16,rv_v17,rv_vl10);
fv rv_v19=f_load(&I[operator_batch + 0][t4 + 32],4,rv_vl10);
fv rv_v20=f_exp(rv_v19,rv_vl10);
fv rv_v21=f_div(rv_v20,rv_v13,rv_vl10);
fv rv_v22=f_load(&I[operator_batch + 1][t4 + 32],4,rv_vl10);
fv rv_v23=f_exp(rv_v22,rv_vl10);
fv rv_v24=f_div(rv_v23,rv_v17,rv_vl10);
fv rv_v25=f_load(&I[operator_batch + 0][t4 + 64],4,rv_vl10);
fv rv_v26=f_exp(rv_v25,rv_vl10);
fv rv_v27=f_div(rv_v26,rv_v13,rv_vl10);
fv rv_v28=f_load(&I[operator_batch + 1][t4 + 64],4,rv_vl10);
fv rv_v29=f_exp(rv_v28,rv_vl10);
fv rv_v30=f_div(rv_v29,rv_v17,rv_vl10);
f_store(&Y[operator_batch + 0][t4],4,rv_v14,rv_vl10);
f_store(&Y[operator_batch + 1][t4],4,rv_v18,rv_vl10);
f_store(&Y[operator_batch + 0][t4 + 32],4,rv_v21,rv_vl10);
f_store(&Y[operator_batch + 1][t4 + 32],4,rv_v24,rv_vl10);
f_store(&Y[operator_batch + 0][t4 + 64],4,rv_v27,rv_vl10);
f_store(&Y[operator_batch + 1][t4 + 64],4,rv_v30,rv_vl10);
}}{size_t rv_vl10=4;{
fv rv_v31=f_load(&I[operator_batch + 0][t4],4,rv_vl10);
fv rv_v32=f_exp(rv_v31,rv_vl10);
fv rv_v33=f_splat((float)(total[operator_batch + 0]),rv_vl10);
fv rv_v34=f_div(rv_v32,rv_v33,rv_vl10);
fv rv_v35=f_load(&I[operator_batch + 1][t4],4,rv_vl10);
fv rv_v36=f_exp(rv_v35,rv_vl10);
fv rv_v37=f_splat((float)(total[operator_batch + 1]),rv_vl10);
fv rv_v38=f_div(rv_v36,rv_v37,rv_vl10);
f_store(&Y[operator_batch + 0][t4],4,rv_v34,rv_vl10);
f_store(&Y[operator_batch + 1][t4],4,rv_v38,rv_vl10);
}}t4+=4;}
}
}

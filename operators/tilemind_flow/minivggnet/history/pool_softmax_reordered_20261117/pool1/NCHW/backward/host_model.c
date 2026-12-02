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
float DX[32][32][32][32];
float Y[32][32][16][16];
float DY[32][32][16][16];
void kernel(void)
{
{
int t1;
int t2;
int t3;
int t4;
int t5;
int t6;
int t7;
int t8;
int t9;
register int lbv;
register int ubv;
for(t1 = 0;t1 <= 1;t1++){
for(t2 = 0;t2 <= 3;t2++){
for(t5 = 16 * t1;t5 <= ((16 * t1) + 15);t5++){
for(t6 = 8 * t2;t6 <= ((8 * t2) + 7);t6++){
for(t7 = 0;t7 <= 15;t7++){
lbv = 0;
ubv = 15;


{t8 = lbv;for(;t8+15<=(ubv);t8+=16){size_t rv_vl1=16;{
fv rv_v2=f_load(&I[t5][t6][2 * t7][2 * t8],8,rv_vl1);
fv rv_v3=f_splat((float)(-1111111.0f),rv_vl1);
mv rv_v4=f_gt(rv_v2,rv_v3,rv_vl1);
fv rv_v5=f_load(&I[t5][t6][(2 * t7) + 1][2 * t8],8,rv_vl1);
fv rv_v6=f_sel(rv_v3,rv_v2,rv_v4,rv_vl1);
mv rv_v7=f_gt(rv_v5,rv_v6,rv_vl1);
mv rv_v8=m_not(rv_v7,rv_vl1);
mv rv_v9=m_and(rv_v4,rv_v8,rv_vl1);
fv rv_v10=f_load(&I[t5][t6][2 * t7][(2 * t8) + 1],8,rv_vl1);
fv rv_v11=f_sel(rv_v6,rv_v5,rv_v7,rv_vl1);
mv rv_v12=f_gt(rv_v10,rv_v11,rv_vl1);
mv rv_v13=m_not(rv_v12,rv_vl1);
mv rv_v14=m_and(rv_v9,rv_v13,rv_vl1);
fv rv_v15=f_load(&I[t5][t6][(2 * t7) + 1][(2 * t8) + 1],8,rv_vl1);
fv rv_v16=f_sel(rv_v11,rv_v10,rv_v12,rv_vl1);
mv rv_v17=f_gt(rv_v15,rv_v16,rv_vl1);
mv rv_v18=m_not(rv_v17,rv_vl1);
mv rv_v19=m_and(rv_v14,rv_v18,rv_vl1);
mv rv_v20=m_or(rv_v4,rv_v7,rv_vl1);
mv rv_v21=m_or(rv_v20,rv_v12,rv_vl1);
mv rv_v22=m_or(rv_v21,rv_v17,rv_vl1);
mv rv_v23=m_not(rv_v22,rv_vl1);
mv rv_v24=m_or(rv_v19,rv_v23,rv_vl1);
fv rv_v25=f_load(&DY[t5][t6][t7][t8],4,rv_vl1);
fv rv_v26=f_mload(&DX[t5][t6][2 * t7][2 * t8],8,rv_v24,rv_vl1);
fv rv_v27=f_maskadd(rv_v26,rv_v25,rv_v24,rv_vl1);
f_mstore(&DX[t5][t6][2 * t7][2 * t8],8,rv_v27,rv_v24,rv_vl1);
mv rv_v28=m_not(rv_v12,rv_vl1);
mv rv_v29=m_and(rv_v7,rv_v28,rv_vl1);
mv rv_v30=m_not(rv_v17,rv_vl1);
mv rv_v31=m_and(rv_v29,rv_v30,rv_vl1);
fv rv_v32=f_mload(&DX[t5][t6][(2 * t7) + 1][2 * t8],8,rv_v31,rv_vl1);
fv rv_v33=f_maskadd(rv_v32,rv_v25,rv_v31,rv_vl1);
f_mstore(&DX[t5][t6][(2 * t7) + 1][2 * t8],8,rv_v33,rv_v31,rv_vl1);
mv rv_v34=m_not(rv_v17,rv_vl1);
mv rv_v35=m_and(rv_v12,rv_v34,rv_vl1);
fv rv_v36=f_mload(&DX[t5][t6][2 * t7][(2 * t8) + 1],8,rv_v35,rv_vl1);
fv rv_v37=f_maskadd(rv_v36,rv_v25,rv_v35,rv_vl1);
f_mstore(&DX[t5][t6][2 * t7][(2 * t8) + 1],8,rv_v37,rv_v35,rv_vl1);
fv rv_v38=f_mload(&DX[t5][t6][(2 * t7) + 1][(2 * t8) + 1],8,rv_v17,rv_vl1);
fv rv_v39=f_maskadd(rv_v38,rv_v25,rv_v17,rv_vl1);
f_mstore(&DX[t5][t6][(2 * t7) + 1][(2 * t8) + 1],8,rv_v39,rv_v17,rv_vl1);
}}if(t8<=(ubv)){size_t rv_vl1=f_vl((size_t)(((ubv)-t8)/1+1));{
fv rv_v2=f_load(&I[t5][t6][2 * t7][2 * t8],8,rv_vl1);
fv rv_v3=f_splat((float)(-1111111.0f),rv_vl1);
mv rv_v4=f_gt(rv_v2,rv_v3,rv_vl1);
fv rv_v5=f_load(&I[t5][t6][(2 * t7) + 1][2 * t8],8,rv_vl1);
fv rv_v6=f_sel(rv_v3,rv_v2,rv_v4,rv_vl1);
mv rv_v7=f_gt(rv_v5,rv_v6,rv_vl1);
mv rv_v8=m_not(rv_v7,rv_vl1);
mv rv_v9=m_and(rv_v4,rv_v8,rv_vl1);
fv rv_v10=f_load(&I[t5][t6][2 * t7][(2 * t8) + 1],8,rv_vl1);
fv rv_v11=f_sel(rv_v6,rv_v5,rv_v7,rv_vl1);
mv rv_v12=f_gt(rv_v10,rv_v11,rv_vl1);
mv rv_v13=m_not(rv_v12,rv_vl1);
mv rv_v14=m_and(rv_v9,rv_v13,rv_vl1);
fv rv_v15=f_load(&I[t5][t6][(2 * t7) + 1][(2 * t8) + 1],8,rv_vl1);
fv rv_v16=f_sel(rv_v11,rv_v10,rv_v12,rv_vl1);
mv rv_v17=f_gt(rv_v15,rv_v16,rv_vl1);
mv rv_v18=m_not(rv_v17,rv_vl1);
mv rv_v19=m_and(rv_v14,rv_v18,rv_vl1);
mv rv_v20=m_or(rv_v4,rv_v7,rv_vl1);
mv rv_v21=m_or(rv_v20,rv_v12,rv_vl1);
mv rv_v22=m_or(rv_v21,rv_v17,rv_vl1);
mv rv_v23=m_not(rv_v22,rv_vl1);
mv rv_v24=m_or(rv_v19,rv_v23,rv_vl1);
fv rv_v25=f_load(&DY[t5][t6][t7][t8],4,rv_vl1);
fv rv_v26=f_mload(&DX[t5][t6][2 * t7][2 * t8],8,rv_v24,rv_vl1);
fv rv_v27=f_maskadd(rv_v26,rv_v25,rv_v24,rv_vl1);
f_mstore(&DX[t5][t6][2 * t7][2 * t8],8,rv_v27,rv_v24,rv_vl1);
mv rv_v28=m_not(rv_v12,rv_vl1);
mv rv_v29=m_and(rv_v7,rv_v28,rv_vl1);
mv rv_v30=m_not(rv_v17,rv_vl1);
mv rv_v31=m_and(rv_v29,rv_v30,rv_vl1);
fv rv_v32=f_mload(&DX[t5][t6][(2 * t7) + 1][2 * t8],8,rv_v31,rv_vl1);
fv rv_v33=f_maskadd(rv_v32,rv_v25,rv_v31,rv_vl1);
f_mstore(&DX[t5][t6][(2 * t7) + 1][2 * t8],8,rv_v33,rv_v31,rv_vl1);
mv rv_v34=m_not(rv_v17,rv_vl1);
mv rv_v35=m_and(rv_v12,rv_v34,rv_vl1);
fv rv_v36=f_mload(&DX[t5][t6][2 * t7][(2 * t8) + 1],8,rv_v35,rv_vl1);
fv rv_v37=f_maskadd(rv_v36,rv_v25,rv_v35,rv_vl1);
f_mstore(&DX[t5][t6][2 * t7][(2 * t8) + 1],8,rv_v37,rv_v35,rv_vl1);
fv rv_v38=f_mload(&DX[t5][t6][(2 * t7) + 1][(2 * t8) + 1],8,rv_v17,rv_vl1);
fv rv_v39=f_maskadd(rv_v38,rv_v25,rv_v17,rv_vl1);
f_mstore(&DX[t5][t6][(2 * t7) + 1][(2 * t8) + 1],8,rv_v39,rv_v17,rv_vl1);
}t8+=(int)rv_vl1*1;}}
}
}
}
}
}
}
}

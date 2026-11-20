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
float I[32][64][16][16];
float Y[32][64][16][16];
float Xnorm[32][64][16][16];
float DY[32][64][16][16];
float DX[32][64][16][16];
float DXnorm[32][64][16][16];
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
int s6;
int s7;
int s8;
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
for(t2 = 0;t2 <= 15;t2++){
{t5 = 4 * t2;size_t rv_vl1=4;{
fv rv_v2=f_splat((float)(0.0f),rv_vl1);
f_store(&bn_sqsum[t5],4,rv_v2,rv_vl1);
}t5+=4;}
{t5 = 4 * t2;size_t rv_vl3=4;{
fv rv_v4=f_splat((float)(0.0f),rv_vl3);
f_store(&bn_sum[t5],4,rv_v4,rv_vl3);
}t5+=4;}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
{t11 = 0;size_t rv_vl5=16;{
fv rv_v6=f_load(&I[t7][t5][t9][t11],4,rv_vl5);
bn_sum[t5]=f_red(rv_v6,bn_sum[t5],rv_vl5);
}t11+=16;}
}
}
}
{t5 = 4 * t2;size_t rv_vl7=4;{
fv rv_v8=f_load(&bn_sum[t5],4,rv_vl7);
fv rv_v9=f_splat((float)(1.0f / 8192),rv_vl7);
fv rv_v10=f_mul(rv_v8,rv_v9,rv_vl7);
f_store(&bn_mean[t5],4,rv_v10,rv_vl7);
}t5+=4;}
{t5 = 4 * t2;size_t rv_vl11=4;{
fv rv_v12=f_splat((float)(1.0f - 0.1f),rv_vl11);
fv rv_v13=f_load(&running_mean[t5],4,rv_vl11);
fv rv_v14=f_mul(rv_v12,rv_v13,rv_vl11);
fv rv_v15=f_splat((float)(0.1f),rv_vl11);
fv rv_v16=f_load(&bn_mean[t5],4,rv_vl11);
fv rv_v17=f_mul(rv_v15,rv_v16,rv_vl11);
fv rv_v18=f_add(rv_v14,rv_v17,rv_vl11);
f_store(&running_mean[t5],4,rv_v18,rv_vl11);
}t5+=4;}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
{t11 = 15;size_t rv_vl19=16;{
fv rv_v20=f_load(&I[t7 - 31][t5][t9 - 15][t11 - 15],4,rv_vl19);
fv rv_v21=f_splat((float)(bn_mean[t5]),rv_vl19);
fv rv_v22=f_sub(rv_v20,rv_v21,rv_vl19);
fv rv_v23=f_mul(rv_v22,rv_v22,rv_vl19);
bn_sqsum[t5]=f_red(rv_v23,bn_sqsum[t5],rv_vl19);
}t11+=16;}
}
}
}
{t5 = 4 * t2;size_t rv_vl24=4;{
fv rv_v25=f_load(&bn_sqsum[t5],4,rv_vl24);
fv rv_v26=f_splat((float)(1.0f / 8192),rv_vl24);
fv rv_v27=f_mul(rv_v25,rv_v26,rv_vl24);
f_store(&bn_var[t5],4,rv_v27,rv_vl24);
}t5+=4;}
for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
{
  invstd[t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

{t5 = 4 * t2;size_t rv_vl28=4;{
fv rv_v29=f_load(&I[0][t5][0][0],1024,rv_vl28);
fv rv_v30=f_load(&bn_mean[t5],4,rv_vl28);
fv rv_v31=f_sub(rv_v29,rv_v30,rv_vl28);
fv rv_v32=f_load(&invstd[t5],4,rv_vl28);
fv rv_v33=f_mul(rv_v31,rv_v32,rv_vl28);
f_store(&Xnorm[0][t5][0][0],1024,rv_v33,rv_vl28);
}t5+=4;}
{t5 = 4 * t2;size_t rv_vl34=4;{
fv rv_v35=f_load(&bn_gamma[t5],4,rv_vl34);
fv rv_v36=f_load(&Xnorm[0][t5][0][0],1024,rv_vl34);
fv rv_v37=f_mul(rv_v35,rv_v36,rv_vl34);
fv rv_v38=f_load(&bn_beta[t5],4,rv_vl34);
fv rv_v39=f_add(rv_v37,rv_v38,rv_vl34);
f_store(&Y[0][t5][0][0],1024,rv_v39,rv_vl34);
}t5+=4;}
{t5 = 4 * t2;size_t rv_vl40=4;{
fv rv_v41=f_splat((float)(1.0f - 0.1f),rv_vl40);
fv rv_v42=f_load(&running_var[t5],4,rv_vl40);
fv rv_v43=f_mul(rv_v41,rv_v42,rv_vl40);
fv rv_v44=f_splat((float)(0.1f),rv_vl40);
fv rv_v45=f_load(&bn_var[t5],4,rv_vl40);
fv rv_v46=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl40);
fv rv_v47=f_mul(rv_v45,rv_v46,rv_vl40);
fv rv_v48=f_mul(rv_v44,rv_v47,rv_vl40);
fv rv_v49=f_add(rv_v43,rv_v48,rv_vl40);
f_store(&running_var[t5],4,rv_v49,rv_vl40);
}t5+=4;}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
{t7 = 31;for(;t7+15<=(61);t7+=16){size_t rv_vl50=16;{
fv rv_v51=f_load(&I[t7 - 30][t5][0][0],65536,rv_vl50);
fv rv_v52=f_splat((float)(bn_mean[t5]),rv_vl50);
fv rv_v53=f_sub(rv_v51,rv_v52,rv_vl50);
fv rv_v54=f_splat((float)(invstd[t5]),rv_vl50);
fv rv_v55=f_mul(rv_v53,rv_v54,rv_vl50);
f_store(&Xnorm[t7 - 30][t5][0][0],65536,rv_v55,rv_vl50);
fv rv_v56=f_splat((float)(bn_gamma[t5]),rv_vl50);
fv rv_v57=f_mul(rv_v56,rv_v55,rv_vl50);
fv rv_v58=f_splat((float)(bn_beta[t5]),rv_vl50);
fv rv_v59=f_add(rv_v57,rv_v58,rv_vl50);
f_store(&Y[t7 - 30][t5][0][0],65536,rv_v59,rv_vl50);
}}if(t7<=(61)){size_t rv_vl50=f_vl((size_t)(((61)-t7)/1+1));{
fv rv_v51=f_load(&I[t7 - 30][t5][0][0],65536,rv_vl50);
fv rv_v52=f_splat((float)(bn_mean[t5]),rv_vl50);
fv rv_v53=f_sub(rv_v51,rv_v52,rv_vl50);
fv rv_v54=f_splat((float)(invstd[t5]),rv_vl50);
fv rv_v55=f_mul(rv_v53,rv_v54,rv_vl50);
f_store(&Xnorm[t7 - 30][t5][0][0],65536,rv_v55,rv_vl50);
fv rv_v56=f_splat((float)(bn_gamma[t5]),rv_vl50);
fv rv_v57=f_mul(rv_v56,rv_v55,rv_vl50);
fv rv_v58=f_splat((float)(bn_beta[t5]),rv_vl50);
fv rv_v59=f_add(rv_v57,rv_v58,rv_vl50);
f_store(&Y[t7 - 30][t5][0][0],65536,rv_v59,rv_vl50);
}t7+=(int)rv_vl50*1;}}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 45;t7++){
{t9 = 30;for(;t9+15<=(61);t9+=16){size_t rv_vl60=16;{
fv rv_v61=f_load(&I[t9 - 30][t5][0][t7 - 30],65536,rv_vl60);
fv rv_v62=f_splat((float)(bn_mean[t5]),rv_vl60);
fv rv_v63=f_sub(rv_v61,rv_v62,rv_vl60);
fv rv_v64=f_splat((float)(invstd[t5]),rv_vl60);
fv rv_v65=f_mul(rv_v63,rv_v64,rv_vl60);
f_store(&Xnorm[t9 - 30][t5][0][t7 - 30],65536,rv_v65,rv_vl60);
fv rv_v66=f_splat((float)(bn_gamma[t5]),rv_vl60);
fv rv_v67=f_mul(rv_v66,rv_v65,rv_vl60);
fv rv_v68=f_splat((float)(bn_beta[t5]),rv_vl60);
fv rv_v69=f_add(rv_v67,rv_v68,rv_vl60);
f_store(&Y[t9 - 30][t5][0][t7 - 30],65536,rv_v69,rv_vl60);
}}if(t9<=(61)){size_t rv_vl60=f_vl((size_t)(((61)-t9)/1+1));{
fv rv_v61=f_load(&I[t9 - 30][t5][0][t7 - 30],65536,rv_vl60);
fv rv_v62=f_splat((float)(bn_mean[t5]),rv_vl60);
fv rv_v63=f_sub(rv_v61,rv_v62,rv_vl60);
fv rv_v64=f_splat((float)(invstd[t5]),rv_vl60);
fv rv_v65=f_mul(rv_v63,rv_v64,rv_vl60);
f_store(&Xnorm[t9 - 30][t5][0][t7 - 30],65536,rv_v65,rv_vl60);
fv rv_v66=f_splat((float)(bn_gamma[t5]),rv_vl60);
fv rv_v67=f_mul(rv_v66,rv_v65,rv_vl60);
fv rv_v68=f_splat((float)(bn_beta[t5]),rv_vl60);
fv rv_v69=f_add(rv_v67,rv_v68,rv_vl60);
f_store(&Y[t9 - 30][t5][0][t7 - 30],65536,rv_v69,rv_vl60);
}t9+=(int)rv_vl60*1;}}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 63;t7 <= 77;t7++){
for(t9 = 30;t9 <= 45;t9++){
{t11 = 30;for(;t11+15<=(61);t11+=16){size_t rv_vl70=16;{
fv rv_v71=f_load(&I[t11 - 30][t5][t7 - 62][t9 - 30],65536,rv_vl70);
fv rv_v72=f_splat((float)(bn_mean[t5]),rv_vl70);
fv rv_v73=f_sub(rv_v71,rv_v72,rv_vl70);
fv rv_v74=f_splat((float)(invstd[t5]),rv_vl70);
fv rv_v75=f_mul(rv_v73,rv_v74,rv_vl70);
f_store(&Xnorm[t11 - 30][t5][t7 - 62][t9 - 30],65536,rv_v75,rv_vl70);
fv rv_v76=f_splat((float)(bn_gamma[t5]),rv_vl70);
fv rv_v77=f_mul(rv_v76,rv_v75,rv_vl70);
fv rv_v78=f_splat((float)(bn_beta[t5]),rv_vl70);
fv rv_v79=f_add(rv_v77,rv_v78,rv_vl70);
f_store(&Y[t11 - 30][t5][t7 - 62][t9 - 30],65536,rv_v79,rv_vl70);
}}if(t11<=(61)){size_t rv_vl70=f_vl((size_t)(((61)-t11)/1+1));{
fv rv_v71=f_load(&I[t11 - 30][t5][t7 - 62][t9 - 30],65536,rv_vl70);
fv rv_v72=f_splat((float)(bn_mean[t5]),rv_vl70);
fv rv_v73=f_sub(rv_v71,rv_v72,rv_vl70);
fv rv_v74=f_splat((float)(invstd[t5]),rv_vl70);
fv rv_v75=f_mul(rv_v73,rv_v74,rv_vl70);
f_store(&Xnorm[t11 - 30][t5][t7 - 62][t9 - 30],65536,rv_v75,rv_vl70);
fv rv_v76=f_splat((float)(bn_gamma[t5]),rv_vl70);
fv rv_v77=f_mul(rv_v76,rv_v75,rv_vl70);
fv rv_v78=f_splat((float)(bn_beta[t5]),rv_vl70);
fv rv_v79=f_add(rv_v77,rv_v78,rv_vl70);
f_store(&Y[t11 - 30][t5][t7 - 62][t9 - 30],65536,rv_v79,rv_vl70);
}t11+=(int)rv_vl70*1;}}
}
}
}
}
}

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
f_store(&DB[t5],4,rv_v6,rv_vl5);
}}if(t5<=(511)){size_t rv_vl5=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v6=f_splat((float)(0.0f),rv_vl5);
f_store(&DB[t5],4,rv_v6,rv_vl5);
}t5+=(int)rv_vl5*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl7=16;{
fv rv_v8=f_load(&DY[0][0][0][t5],4,rv_vl7);
fv rv_v9=f_load(&DB[t5],4,rv_vl7);
fv rv_v10=f_add(rv_v9,rv_v8,rv_vl7);
f_store(&DB[t5],4,rv_v10,rv_vl7);
}}if(t5<=(511)){size_t rv_vl7=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v8=f_load(&DY[0][0][0][t5],4,rv_vl7);
fv rv_v9=f_load(&DB[t5],4,rv_vl7);
fv rv_v10=f_add(rv_v9,rv_v8,rv_vl7);
f_store(&DB[t5],4,rv_v10,rv_vl7);
}t5+=(int)rv_vl7*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl11=16;{
fv rv_v12=f_splat((float)(0.0f),rv_vl11);
f_store(&DG[t5],4,rv_v12,rv_vl11);
}}if(t5<=(511)){size_t rv_vl11=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v12=f_splat((float)(0.0f),rv_vl11);
f_store(&DG[t5],4,rv_v12,rv_vl11);
}t5+=(int)rv_vl11*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl13=16;{
fv rv_v14=f_load(&Xnorm[0][0][0][t5],4,rv_vl13);
fv rv_v15=f_load(&DY[0][0][0][t5],4,rv_vl13);
fv rv_v16=f_mul(rv_v14,rv_v15,rv_vl13);
fv rv_v17=f_load(&DG[t5],4,rv_vl13);
fv rv_v18=f_add(rv_v17,rv_v16,rv_vl13);
f_store(&DG[t5],4,rv_v18,rv_vl13);
}}if(t5<=(511)){size_t rv_vl13=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v14=f_load(&Xnorm[0][0][0][t5],4,rv_vl13);
fv rv_v15=f_load(&DY[0][0][0][t5],4,rv_vl13);
fv rv_v16=f_mul(rv_v14,rv_v15,rv_vl13);
fv rv_v17=f_load(&DG[t5],4,rv_vl13);
fv rv_v18=f_add(rv_v17,rv_v16,rv_vl13);
f_store(&DG[t5],4,rv_v18,rv_vl13);
}t5+=(int)rv_vl13*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl19=16;{
fv rv_v20=f_splat((float)(0.0f),rv_vl19);
f_store(&S2[t5],4,rv_v20,rv_vl19);
}}if(t5<=(511)){size_t rv_vl19=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v20=f_splat((float)(0.0f),rv_vl19);
f_store(&S2[t5],4,rv_v20,rv_vl19);
}t5+=(int)rv_vl19*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl21=16;{
fv rv_v22=f_load(&DXnorm[0][0][0][t5],4,rv_vl21);
fv rv_v23=f_load(&Xnorm[0][0][0][t5],4,rv_vl21);
fv rv_v24=f_mul(rv_v22,rv_v23,rv_vl21);
fv rv_v25=f_load(&S2[t5],4,rv_vl21);
fv rv_v26=f_add(rv_v25,rv_v24,rv_vl21);
f_store(&S2[t5],4,rv_v26,rv_vl21);
}}if(t5<=(511)){size_t rv_vl21=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v22=f_load(&DXnorm[0][0][0][t5],4,rv_vl21);
fv rv_v23=f_load(&Xnorm[0][0][0][t5],4,rv_vl21);
fv rv_v24=f_mul(rv_v22,rv_v23,rv_vl21);
fv rv_v25=f_load(&S2[t5],4,rv_vl21);
fv rv_v26=f_add(rv_v25,rv_v24,rv_vl21);
f_store(&S2[t5],4,rv_v26,rv_vl21);
}t5+=(int)rv_vl21*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl27=16;{
fv rv_v28=f_splat((float)(0.0f),rv_vl27);
f_store(&S1[t5],4,rv_v28,rv_vl27);
}}if(t5<=(511)){size_t rv_vl27=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v28=f_splat((float)(0.0f),rv_vl27);
f_store(&S1[t5],4,rv_v28,rv_vl27);
}t5+=(int)rv_vl27*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl29=16;{
fv rv_v30=f_load(&DXnorm[0][0][0][t5],4,rv_vl29);
fv rv_v31=f_load(&S1[t5],4,rv_vl29);
fv rv_v32=f_add(rv_v31,rv_v30,rv_vl29);
f_store(&S1[t5],4,rv_v32,rv_vl29);
}}if(t5<=(511)){size_t rv_vl29=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v30=f_load(&DXnorm[0][0][0][t5],4,rv_vl29);
fv rv_v31=f_load(&S1[t5],4,rv_vl29);
fv rv_v32=f_add(rv_v31,rv_v30,rv_vl29);
f_store(&S1[t5],4,rv_v32,rv_vl29);
}t5+=(int)rv_vl29*1;}}
for(t5 = 0;t5 <= 511;t5++){
{t7 = 1;for(;t7+15<=(30);t7+=16){size_t rv_vl33=16;{
fv rv_v34=f_load(&DY[t7][0][0][t5],2048,rv_vl33);
fv rv_v35=f_splat((float)(bn_gamma[t5]),rv_vl33);
fv rv_v36=f_mul(rv_v34,rv_v35,rv_vl33);
f_store(&DXnorm[t7][0][0][t5],2048,rv_v36,rv_vl33);
DB[t5]=f_red(rv_v34,DB[t5],rv_vl33);
fv rv_v37=f_load(&Xnorm[t7][0][0][t5],2048,rv_vl33);
fv rv_v38=f_mul(rv_v37,rv_v34,rv_vl33);
DG[t5]=f_red(rv_v38,DG[t5],rv_vl33);
fv rv_v39=f_mul(rv_v36,rv_v37,rv_vl33);
S2[t5]=f_red(rv_v39,S2[t5],rv_vl33);
S1[t5]=f_red(rv_v36,S1[t5],rv_vl33);
}}if(t7<=(30)){size_t rv_vl33=f_vl((size_t)(((30)-t7)/1+1));{
fv rv_v34=f_load(&DY[t7][0][0][t5],2048,rv_vl33);
fv rv_v35=f_splat((float)(bn_gamma[t5]),rv_vl33);
fv rv_v36=f_mul(rv_v34,rv_v35,rv_vl33);
f_store(&DXnorm[t7][0][0][t5],2048,rv_v36,rv_vl33);
DB[t5]=f_red(rv_v34,DB[t5],rv_vl33);
fv rv_v37=f_load(&Xnorm[t7][0][0][t5],2048,rv_vl33);
fv rv_v38=f_mul(rv_v37,rv_v34,rv_vl33);
DG[t5]=f_red(rv_v38,DG[t5],rv_vl33);
fv rv_v39=f_mul(rv_v36,rv_v37,rv_vl33);
S2[t5]=f_red(rv_v39,S2[t5],rv_vl33);
S1[t5]=f_red(rv_v36,S1[t5],rv_vl33);
}t7+=(int)rv_vl33*1;}}
}
for (t5 = 0; t5 <= 511; t5++)
{
  invstd[t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl40=16;{
fv rv_v41=f_load(&DY[31][0][0][t5],4,rv_vl40);
fv rv_v42=f_load(&bn_gamma[t5],4,rv_vl40);
fv rv_v43=f_mul(rv_v41,rv_v42,rv_vl40);
f_store(&DXnorm[31][0][0][t5],4,rv_v43,rv_vl40);
}}if(t5<=(511)){size_t rv_vl40=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v41=f_load(&DY[31][0][0][t5],4,rv_vl40);
fv rv_v42=f_load(&bn_gamma[t5],4,rv_vl40);
fv rv_v43=f_mul(rv_v41,rv_v42,rv_vl40);
f_store(&DXnorm[31][0][0][t5],4,rv_v43,rv_vl40);
}t5+=(int)rv_vl40*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl44=16;{
fv rv_v45=f_load(&DY[31][0][0][t5],4,rv_vl44);
fv rv_v46=f_load(&DB[t5],4,rv_vl44);
fv rv_v47=f_add(rv_v46,rv_v45,rv_vl44);
f_store(&DB[t5],4,rv_v47,rv_vl44);
}}if(t5<=(511)){size_t rv_vl44=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v45=f_load(&DY[31][0][0][t5],4,rv_vl44);
fv rv_v46=f_load(&DB[t5],4,rv_vl44);
fv rv_v47=f_add(rv_v46,rv_v45,rv_vl44);
f_store(&DB[t5],4,rv_v47,rv_vl44);
}t5+=(int)rv_vl44*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl48=16;{
fv rv_v49=f_load(&Xnorm[31][0][0][t5],4,rv_vl48);
fv rv_v50=f_load(&DY[31][0][0][t5],4,rv_vl48);
fv rv_v51=f_mul(rv_v49,rv_v50,rv_vl48);
fv rv_v52=f_load(&DG[t5],4,rv_vl48);
fv rv_v53=f_add(rv_v52,rv_v51,rv_vl48);
f_store(&DG[t5],4,rv_v53,rv_vl48);
}}if(t5<=(511)){size_t rv_vl48=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v49=f_load(&Xnorm[31][0][0][t5],4,rv_vl48);
fv rv_v50=f_load(&DY[31][0][0][t5],4,rv_vl48);
fv rv_v51=f_mul(rv_v49,rv_v50,rv_vl48);
fv rv_v52=f_load(&DG[t5],4,rv_vl48);
fv rv_v53=f_add(rv_v52,rv_v51,rv_vl48);
f_store(&DG[t5],4,rv_v53,rv_vl48);
}t5+=(int)rv_vl48*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl54=16;{
fv rv_v55=f_load(&DXnorm[31][0][0][t5],4,rv_vl54);
fv rv_v56=f_load(&Xnorm[31][0][0][t5],4,rv_vl54);
fv rv_v57=f_mul(rv_v55,rv_v56,rv_vl54);
fv rv_v58=f_load(&S2[t5],4,rv_vl54);
fv rv_v59=f_add(rv_v58,rv_v57,rv_vl54);
f_store(&S2[t5],4,rv_v59,rv_vl54);
}}if(t5<=(511)){size_t rv_vl54=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v55=f_load(&DXnorm[31][0][0][t5],4,rv_vl54);
fv rv_v56=f_load(&Xnorm[31][0][0][t5],4,rv_vl54);
fv rv_v57=f_mul(rv_v55,rv_v56,rv_vl54);
fv rv_v58=f_load(&S2[t5],4,rv_vl54);
fv rv_v59=f_add(rv_v58,rv_v57,rv_vl54);
f_store(&S2[t5],4,rv_v59,rv_vl54);
}t5+=(int)rv_vl54*1;}}
{t5 = 0;for(;t5+15<=(511);t5+=16){size_t rv_vl60=16;{
fv rv_v61=f_load(&DXnorm[31][0][0][t5],4,rv_vl60);
fv rv_v62=f_load(&S1[t5],4,rv_vl60);
fv rv_v63=f_add(rv_v62,rv_v61,rv_vl60);
f_store(&S1[t5],4,rv_v63,rv_vl60);
}}if(t5<=(511)){size_t rv_vl60=f_vl((size_t)(((511)-t5)/1+1));{
fv rv_v61=f_load(&DXnorm[31][0][0][t5],4,rv_vl60);
fv rv_v62=f_load(&S1[t5],4,rv_vl60);
fv rv_v63=f_add(rv_v62,rv_v61,rv_vl60);
f_store(&S1[t5],4,rv_v63,rv_vl60);
}t5+=(int)rv_vl60*1;}}
for(t5 = 0;t5 <= 511;t5++){
{t7 = 31;for(;t7+15<=(62);t7+=16){size_t rv_vl64=16;{
fv rv_v65=f_splat((float)(invstd[t5]),rv_vl64);
fv rv_v66=f_load(&DXnorm[t7 - 31][0][0][t5],2048,rv_vl64);
fv rv_v67=f_splat((float)(S1[t5]),rv_vl64);
fv rv_v68=f_load(&Xnorm[t7 - 31][0][0][t5],2048,rv_vl64);
fv rv_v69=f_splat((float)(S2[t5]),rv_vl64);
fv rv_v70=f_mul(rv_v68,rv_v69,rv_vl64);
fv rv_v71=f_add(rv_v67,rv_v70,rv_vl64);
fv rv_v72=f_splat((float)((float) 32),rv_vl64);
fv rv_v73=f_div(rv_v71,rv_v72,rv_vl64);
fv rv_v74=f_sub(rv_v66,rv_v73,rv_vl64);
fv rv_v75=f_mul(rv_v65,rv_v74,rv_vl64);
f_store(&DX[t7 - 31][0][0][t5],2048,rv_v75,rv_vl64);
}}if(t7<=(62)){size_t rv_vl64=f_vl((size_t)(((62)-t7)/1+1));{
fv rv_v65=f_splat((float)(invstd[t5]),rv_vl64);
fv rv_v66=f_load(&DXnorm[t7 - 31][0][0][t5],2048,rv_vl64);
fv rv_v67=f_splat((float)(S1[t5]),rv_vl64);
fv rv_v68=f_load(&Xnorm[t7 - 31][0][0][t5],2048,rv_vl64);
fv rv_v69=f_splat((float)(S2[t5]),rv_vl64);
fv rv_v70=f_mul(rv_v68,rv_v69,rv_vl64);
fv rv_v71=f_add(rv_v67,rv_v70,rv_vl64);
fv rv_v72=f_splat((float)((float) 32),rv_vl64);
fv rv_v73=f_div(rv_v71,rv_v72,rv_vl64);
fv rv_v74=f_sub(rv_v66,rv_v73,rv_vl64);
fv rv_v75=f_mul(rv_v65,rv_v74,rv_vl64);
f_store(&DX[t7 - 31][0][0][t5],2048,rv_v75,rv_vl64);
}t7+=(int)rv_vl64*1;}}
}
}

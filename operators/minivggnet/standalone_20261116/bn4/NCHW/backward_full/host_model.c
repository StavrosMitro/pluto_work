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
for(t2 = 0;t2 <= 7;t2++){
{t5 = 8 * t2;size_t rv_vl1=8;{
fv rv_v2=f_load(&DY[0][t5][0][0],1024,rv_vl1);
fv rv_v3=f_load(&bn_gamma[t5],4,rv_vl1);
fv rv_v4=f_mul(rv_v2,rv_v3,rv_vl1);
f_store(&DXnorm[0][t5][0][0],1024,rv_v4,rv_vl1);
}t5+=8;}
{t5 = 8 * t2;size_t rv_vl5=8;{
fv rv_v6=f_splat((float)(0.0f),rv_vl5);
f_store(&DB[t5],4,rv_v6,rv_vl5);
}t5+=8;}
{t5 = 8 * t2;size_t rv_vl7=8;{
fv rv_v8=f_load(&DY[0][t5][0][0],1024,rv_vl7);
fv rv_v9=f_load(&DB[t5],4,rv_vl7);
fv rv_v10=f_add(rv_v9,rv_v8,rv_vl7);
f_store(&DB[t5],4,rv_v10,rv_vl7);
}t5+=8;}
{t5 = 8 * t2;size_t rv_vl11=8;{
fv rv_v12=f_splat((float)(0.0f),rv_vl11);
f_store(&DG[t5],4,rv_v12,rv_vl11);
}t5+=8;}
{t5 = 8 * t2;size_t rv_vl13=8;{
fv rv_v14=f_load(&Xnorm[0][t5][0][0],1024,rv_vl13);
fv rv_v15=f_load(&DY[0][t5][0][0],1024,rv_vl13);
fv rv_v16=f_mul(rv_v14,rv_v15,rv_vl13);
fv rv_v17=f_load(&DG[t5],4,rv_vl13);
fv rv_v18=f_add(rv_v17,rv_v16,rv_vl13);
f_store(&DG[t5],4,rv_v18,rv_vl13);
}t5+=8;}
{t5 = 8 * t2;size_t rv_vl19=8;{
fv rv_v20=f_splat((float)(0.0f),rv_vl19);
f_store(&S2[t5],4,rv_v20,rv_vl19);
}t5+=8;}
{t5 = 8 * t2;size_t rv_vl21=8;{
fv rv_v22=f_load(&DXnorm[0][t5][0][0],1024,rv_vl21);
fv rv_v23=f_load(&Xnorm[0][t5][0][0],1024,rv_vl21);
fv rv_v24=f_mul(rv_v22,rv_v23,rv_vl21);
fv rv_v25=f_load(&S2[t5],4,rv_vl21);
fv rv_v26=f_add(rv_v25,rv_v24,rv_vl21);
f_store(&S2[t5],4,rv_v26,rv_vl21);
}t5+=8;}
{t5 = 8 * t2;size_t rv_vl27=8;{
fv rv_v28=f_splat((float)(0.0f),rv_vl27);
f_store(&S1[t5],4,rv_v28,rv_vl27);
}t5+=8;}
{t5 = 8 * t2;size_t rv_vl29=8;{
fv rv_v30=f_load(&DXnorm[0][t5][0][0],1024,rv_vl29);
fv rv_v31=f_load(&S1[t5],4,rv_vl29);
fv rv_v32=f_add(rv_v31,rv_v30,rv_vl29);
f_store(&S1[t5],4,rv_v32,rv_vl29);
}t5+=8;}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
{t7 = 1;size_t rv_vl33=15;{
fv rv_v34=f_load(&DY[0][t5][0][t7],4,rv_vl33);
fv rv_v35=f_splat((float)(bn_gamma[t5]),rv_vl33);
fv rv_v36=f_mul(rv_v34,rv_v35,rv_vl33);
f_store(&DXnorm[0][t5][0][t7],4,rv_v36,rv_vl33);
DB[t5]=f_red(rv_v34,DB[t5],rv_vl33);
fv rv_v37=f_load(&Xnorm[0][t5][0][t7],4,rv_vl33);
fv rv_v38=f_mul(rv_v37,rv_v34,rv_vl33);
DG[t5]=f_red(rv_v38,DG[t5],rv_vl33);
fv rv_v39=f_mul(rv_v36,rv_v37,rv_vl33);
S2[t5]=f_red(rv_v39,S2[t5],rv_vl33);
S1[t5]=f_red(rv_v36,S1[t5],rv_vl33);
}t7+=15;}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 1;t7 <= 15;t7++){
{t9 = 0;size_t rv_vl40=16;{
fv rv_v41=f_load(&DY[0][t5][t7][t9],4,rv_vl40);
fv rv_v42=f_splat((float)(bn_gamma[t5]),rv_vl40);
fv rv_v43=f_mul(rv_v41,rv_v42,rv_vl40);
f_store(&DXnorm[0][t5][t7][t9],4,rv_v43,rv_vl40);
DB[t5]=f_red(rv_v41,DB[t5],rv_vl40);
fv rv_v44=f_load(&Xnorm[0][t5][t7][t9],4,rv_vl40);
fv rv_v45=f_mul(rv_v44,rv_v41,rv_vl40);
DG[t5]=f_red(rv_v45,DG[t5],rv_vl40);
fv rv_v46=f_mul(rv_v43,rv_v44,rv_vl40);
S2[t5]=f_red(rv_v46,S2[t5],rv_vl40);
S1[t5]=f_red(rv_v43,S1[t5],rv_vl40);
}t9+=16;}
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 1;t7 <= 30;t7++){
for(t9 = 0;t9 <= 15;t9++){
{t11 = 0;size_t rv_vl47=16;{
fv rv_v48=f_load(&DY[t7][t5][t9][t11],4,rv_vl47);
fv rv_v49=f_splat((float)(bn_gamma[t5]),rv_vl47);
fv rv_v50=f_mul(rv_v48,rv_v49,rv_vl47);
f_store(&DXnorm[t7][t5][t9][t11],4,rv_v50,rv_vl47);
DB[t5]=f_red(rv_v48,DB[t5],rv_vl47);
fv rv_v51=f_load(&Xnorm[t7][t5][t9][t11],4,rv_vl47);
fv rv_v52=f_mul(rv_v51,rv_v48,rv_vl47);
DG[t5]=f_red(rv_v52,DG[t5],rv_vl47);
fv rv_v53=f_mul(rv_v50,rv_v51,rv_vl47);
S2[t5]=f_red(rv_v53,S2[t5],rv_vl47);
S1[t5]=f_red(rv_v50,S1[t5],rv_vl47);
}t11+=16;}
}
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 0;t7 <= 14;t7++){
{t9 = 0;size_t rv_vl54=16;{
fv rv_v55=f_load(&DY[31][t5][t7][t9],4,rv_vl54);
fv rv_v56=f_splat((float)(bn_gamma[t5]),rv_vl54);
fv rv_v57=f_mul(rv_v55,rv_v56,rv_vl54);
f_store(&DXnorm[31][t5][t7][t9],4,rv_v57,rv_vl54);
DB[t5]=f_red(rv_v55,DB[t5],rv_vl54);
fv rv_v58=f_load(&Xnorm[31][t5][t7][t9],4,rv_vl54);
fv rv_v59=f_mul(rv_v58,rv_v55,rv_vl54);
DG[t5]=f_red(rv_v59,DG[t5],rv_vl54);
fv rv_v60=f_mul(rv_v57,rv_v58,rv_vl54);
S2[t5]=f_red(rv_v60,S2[t5],rv_vl54);
S1[t5]=f_red(rv_v57,S1[t5],rv_vl54);
}t9+=16;}
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
{t7 = 0;size_t rv_vl61=15;{
fv rv_v62=f_load(&DY[31][t5][15][t7],4,rv_vl61);
fv rv_v63=f_splat((float)(bn_gamma[t5]),rv_vl61);
fv rv_v64=f_mul(rv_v62,rv_v63,rv_vl61);
f_store(&DXnorm[31][t5][15][t7],4,rv_v64,rv_vl61);
DB[t5]=f_red(rv_v62,DB[t5],rv_vl61);
fv rv_v65=f_load(&Xnorm[31][t5][15][t7],4,rv_vl61);
fv rv_v66=f_mul(rv_v65,rv_v62,rv_vl61);
DG[t5]=f_red(rv_v66,DG[t5],rv_vl61);
fv rv_v67=f_mul(rv_v64,rv_v65,rv_vl61);
S2[t5]=f_red(rv_v67,S2[t5],rv_vl61);
S1[t5]=f_red(rv_v64,S1[t5],rv_vl61);
}t7+=15;}
}
for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
{
  invstd[t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

{t5 = 8 * t2;size_t rv_vl68=8;{
fv rv_v69=f_load(&DY[31][t5][15][15],1024,rv_vl68);
fv rv_v70=f_load(&bn_gamma[t5],4,rv_vl68);
fv rv_v71=f_mul(rv_v69,rv_v70,rv_vl68);
f_store(&DXnorm[31][t5][15][15],1024,rv_v71,rv_vl68);
}t5+=8;}
{t5 = 8 * t2;size_t rv_vl72=8;{
fv rv_v73=f_load(&DY[31][t5][15][15],1024,rv_vl72);
fv rv_v74=f_load(&DB[t5],4,rv_vl72);
fv rv_v75=f_add(rv_v74,rv_v73,rv_vl72);
f_store(&DB[t5],4,rv_v75,rv_vl72);
}t5+=8;}
{t5 = 8 * t2;size_t rv_vl76=8;{
fv rv_v77=f_load(&Xnorm[31][t5][15][15],1024,rv_vl76);
fv rv_v78=f_load(&DY[31][t5][15][15],1024,rv_vl76);
fv rv_v79=f_mul(rv_v77,rv_v78,rv_vl76);
fv rv_v80=f_load(&DG[t5],4,rv_vl76);
fv rv_v81=f_add(rv_v80,rv_v79,rv_vl76);
f_store(&DG[t5],4,rv_v81,rv_vl76);
}t5+=8;}
{t5 = 8 * t2;size_t rv_vl82=8;{
fv rv_v83=f_load(&DXnorm[31][t5][15][15],1024,rv_vl82);
fv rv_v84=f_load(&Xnorm[31][t5][15][15],1024,rv_vl82);
fv rv_v85=f_mul(rv_v83,rv_v84,rv_vl82);
fv rv_v86=f_load(&S2[t5],4,rv_vl82);
fv rv_v87=f_add(rv_v86,rv_v85,rv_vl82);
f_store(&S2[t5],4,rv_v87,rv_vl82);
}t5+=8;}
{t5 = 8 * t2;size_t rv_vl88=8;{
fv rv_v89=f_load(&DXnorm[31][t5][15][15],1024,rv_vl88);
fv rv_v90=f_load(&S1[t5],4,rv_vl88);
fv rv_v91=f_add(rv_v90,rv_v89,rv_vl88);
f_store(&S1[t5],4,rv_v91,rv_vl88);
}t5+=8;}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
{t11 = 15;size_t rv_vl92=16;{
fv rv_v93=f_splat((float)(invstd[t5]),rv_vl92);
fv rv_v94=f_load(&DXnorm[t7 - 31][t5][t9 - 15][t11 - 15],4,rv_vl92);
fv rv_v95=f_splat((float)(S1[t5]),rv_vl92);
fv rv_v96=f_load(&Xnorm[t7 - 31][t5][t9 - 15][t11 - 15],4,rv_vl92);
fv rv_v97=f_splat((float)(S2[t5]),rv_vl92);
fv rv_v98=f_mul(rv_v96,rv_v97,rv_vl92);
fv rv_v99=f_add(rv_v95,rv_v98,rv_vl92);
fv rv_v100=f_splat((float)((float) 8192),rv_vl92);
fv rv_v101=f_div(rv_v99,rv_v100,rv_vl92);
fv rv_v102=f_sub(rv_v94,rv_v101,rv_vl92);
fv rv_v103=f_mul(rv_v93,rv_v102,rv_vl92);
f_store(&DX[t7 - 31][t5][t9 - 15][t11 - 15],4,rv_v103,rv_vl92);
}t11+=16;}
}
}
}
}
}

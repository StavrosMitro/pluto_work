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
for(operator_batch = 0;operator_batch < (32 - 3);operator_batch += 4){
total[operator_batch + 0] = 0.0f;
total[operator_batch + 1] = 0.0f;
total[operator_batch + 2] = 0.0f;
total[operator_batch + 3] = 0.0f;




{t4 = 0;for(;t4+15<=(99);t4+=16){size_t rv_vl1=16;{
fv rv_v2=f_load(&I[operator_batch + 0][t4],4,rv_vl1);
fv rv_v3=f_exp(rv_v2,rv_vl1);
total[operator_batch + 0]=f_red(rv_v3,total[operator_batch + 0],rv_vl1);
fv rv_v4=f_load(&I[operator_batch + 1][t4],4,rv_vl1);
fv rv_v5=f_exp(rv_v4,rv_vl1);
total[operator_batch + 1]=f_red(rv_v5,total[operator_batch + 1],rv_vl1);
fv rv_v6=f_load(&I[operator_batch + 2][t4],4,rv_vl1);
fv rv_v7=f_exp(rv_v6,rv_vl1);
total[operator_batch + 2]=f_red(rv_v7,total[operator_batch + 2],rv_vl1);
fv rv_v8=f_load(&I[operator_batch + 3][t4],4,rv_vl1);
fv rv_v9=f_exp(rv_v8,rv_vl1);
total[operator_batch + 3]=f_red(rv_v9,total[operator_batch + 3],rv_vl1);
}}{size_t rv_vl1=4;{
fv rv_v10=f_load(&I[operator_batch + 0][t4],4,rv_vl1);
fv rv_v11=f_exp(rv_v10,rv_vl1);
total[operator_batch + 0]=f_red(rv_v11,total[operator_batch + 0],rv_vl1);
fv rv_v12=f_load(&I[operator_batch + 1][t4],4,rv_vl1);
fv rv_v13=f_exp(rv_v12,rv_vl1);
total[operator_batch + 1]=f_red(rv_v13,total[operator_batch + 1],rv_vl1);
fv rv_v14=f_load(&I[operator_batch + 2][t4],4,rv_vl1);
fv rv_v15=f_exp(rv_v14,rv_vl1);
total[operator_batch + 2]=f_red(rv_v15,total[operator_batch + 2],rv_vl1);
fv rv_v16=f_load(&I[operator_batch + 3][t4],4,rv_vl1);
fv rv_v17=f_exp(rv_v16,rv_vl1);
total[operator_batch + 3]=f_red(rv_v17,total[operator_batch + 3],rv_vl1);
}}t4+=4;}








{t4 = 0;for(;t4+79<=(99);t4+=80){size_t rv_vl18=16;{
fv rv_v19=f_load(&I[operator_batch + 0][t4],4,rv_vl18);
fv rv_v20=f_exp(rv_v19,rv_vl18);
fv rv_v21=f_splat((float)(total[operator_batch + 0]),rv_vl18);
fv rv_v22=f_div(rv_v20,rv_v21,rv_vl18);
fv rv_v23=f_load(&I[operator_batch + 1][t4],4,rv_vl18);
fv rv_v24=f_exp(rv_v23,rv_vl18);
fv rv_v25=f_splat((float)(total[operator_batch + 1]),rv_vl18);
fv rv_v26=f_div(rv_v24,rv_v25,rv_vl18);
fv rv_v27=f_load(&I[operator_batch + 2][t4],4,rv_vl18);
fv rv_v28=f_exp(rv_v27,rv_vl18);
fv rv_v29=f_splat((float)(total[operator_batch + 2]),rv_vl18);
fv rv_v30=f_div(rv_v28,rv_v29,rv_vl18);
fv rv_v31=f_load(&I[operator_batch + 3][t4],4,rv_vl18);
fv rv_v32=f_exp(rv_v31,rv_vl18);
fv rv_v33=f_splat((float)(total[operator_batch + 3]),rv_vl18);
fv rv_v34=f_div(rv_v32,rv_v33,rv_vl18);
fv rv_v35=f_load(&I[operator_batch + 0][t4 + 16],4,rv_vl18);
fv rv_v36=f_exp(rv_v35,rv_vl18);
fv rv_v37=f_div(rv_v36,rv_v21,rv_vl18);
fv rv_v38=f_load(&I[operator_batch + 1][t4 + 16],4,rv_vl18);
fv rv_v39=f_exp(rv_v38,rv_vl18);
fv rv_v40=f_div(rv_v39,rv_v25,rv_vl18);
fv rv_v41=f_load(&I[operator_batch + 2][t4 + 16],4,rv_vl18);
fv rv_v42=f_exp(rv_v41,rv_vl18);
fv rv_v43=f_div(rv_v42,rv_v29,rv_vl18);
fv rv_v44=f_load(&I[operator_batch + 3][t4 + 16],4,rv_vl18);
fv rv_v45=f_exp(rv_v44,rv_vl18);
fv rv_v46=f_div(rv_v45,rv_v33,rv_vl18);
fv rv_v47=f_load(&I[operator_batch + 0][t4 + 32],4,rv_vl18);
fv rv_v48=f_exp(rv_v47,rv_vl18);
fv rv_v49=f_div(rv_v48,rv_v21,rv_vl18);
fv rv_v50=f_load(&I[operator_batch + 1][t4 + 32],4,rv_vl18);
fv rv_v51=f_exp(rv_v50,rv_vl18);
fv rv_v52=f_div(rv_v51,rv_v25,rv_vl18);
fv rv_v53=f_load(&I[operator_batch + 2][t4 + 32],4,rv_vl18);
fv rv_v54=f_exp(rv_v53,rv_vl18);
fv rv_v55=f_div(rv_v54,rv_v29,rv_vl18);
fv rv_v56=f_load(&I[operator_batch + 3][t4 + 32],4,rv_vl18);
fv rv_v57=f_exp(rv_v56,rv_vl18);
fv rv_v58=f_div(rv_v57,rv_v33,rv_vl18);
fv rv_v59=f_load(&I[operator_batch + 0][t4 + 48],4,rv_vl18);
fv rv_v60=f_exp(rv_v59,rv_vl18);
fv rv_v61=f_div(rv_v60,rv_v21,rv_vl18);
fv rv_v62=f_load(&I[operator_batch + 1][t4 + 48],4,rv_vl18);
fv rv_v63=f_exp(rv_v62,rv_vl18);
fv rv_v64=f_div(rv_v63,rv_v25,rv_vl18);
fv rv_v65=f_load(&I[operator_batch + 2][t4 + 48],4,rv_vl18);
fv rv_v66=f_exp(rv_v65,rv_vl18);
fv rv_v67=f_div(rv_v66,rv_v29,rv_vl18);
fv rv_v68=f_load(&I[operator_batch + 3][t4 + 48],4,rv_vl18);
fv rv_v69=f_exp(rv_v68,rv_vl18);
fv rv_v70=f_div(rv_v69,rv_v33,rv_vl18);
fv rv_v71=f_load(&I[operator_batch + 0][t4 + 64],4,rv_vl18);
fv rv_v72=f_exp(rv_v71,rv_vl18);
fv rv_v73=f_div(rv_v72,rv_v21,rv_vl18);
fv rv_v74=f_load(&I[operator_batch + 1][t4 + 64],4,rv_vl18);
fv rv_v75=f_exp(rv_v74,rv_vl18);
fv rv_v76=f_div(rv_v75,rv_v25,rv_vl18);
fv rv_v77=f_load(&I[operator_batch + 2][t4 + 64],4,rv_vl18);
fv rv_v78=f_exp(rv_v77,rv_vl18);
fv rv_v79=f_div(rv_v78,rv_v29,rv_vl18);
fv rv_v80=f_load(&I[operator_batch + 3][t4 + 64],4,rv_vl18);
fv rv_v81=f_exp(rv_v80,rv_vl18);
fv rv_v82=f_div(rv_v81,rv_v33,rv_vl18);
f_store(&Y[operator_batch + 0][t4],4,rv_v22,rv_vl18);
f_store(&Y[operator_batch + 1][t4],4,rv_v26,rv_vl18);
f_store(&Y[operator_batch + 2][t4],4,rv_v30,rv_vl18);
f_store(&Y[operator_batch + 3][t4],4,rv_v34,rv_vl18);
f_store(&Y[operator_batch + 0][t4 + 16],4,rv_v37,rv_vl18);
f_store(&Y[operator_batch + 1][t4 + 16],4,rv_v40,rv_vl18);
f_store(&Y[operator_batch + 2][t4 + 16],4,rv_v43,rv_vl18);
f_store(&Y[operator_batch + 3][t4 + 16],4,rv_v46,rv_vl18);
f_store(&Y[operator_batch + 0][t4 + 32],4,rv_v49,rv_vl18);
f_store(&Y[operator_batch + 1][t4 + 32],4,rv_v52,rv_vl18);
f_store(&Y[operator_batch + 2][t4 + 32],4,rv_v55,rv_vl18);
f_store(&Y[operator_batch + 3][t4 + 32],4,rv_v58,rv_vl18);
f_store(&Y[operator_batch + 0][t4 + 48],4,rv_v61,rv_vl18);
f_store(&Y[operator_batch + 1][t4 + 48],4,rv_v64,rv_vl18);
f_store(&Y[operator_batch + 2][t4 + 48],4,rv_v67,rv_vl18);
f_store(&Y[operator_batch + 3][t4 + 48],4,rv_v70,rv_vl18);
f_store(&Y[operator_batch + 0][t4 + 64],4,rv_v73,rv_vl18);
f_store(&Y[operator_batch + 1][t4 + 64],4,rv_v76,rv_vl18);
f_store(&Y[operator_batch + 2][t4 + 64],4,rv_v79,rv_vl18);
f_store(&Y[operator_batch + 3][t4 + 64],4,rv_v82,rv_vl18);
}}{size_t rv_vl18=16;{
fv rv_v83=f_load(&I[operator_batch + 0][t4],4,rv_vl18);
fv rv_v84=f_exp(rv_v83,rv_vl18);
fv rv_v85=f_splat((float)(total[operator_batch + 0]),rv_vl18);
fv rv_v86=f_div(rv_v84,rv_v85,rv_vl18);
fv rv_v87=f_load(&I[operator_batch + 1][t4],4,rv_vl18);
fv rv_v88=f_exp(rv_v87,rv_vl18);
fv rv_v89=f_splat((float)(total[operator_batch + 1]),rv_vl18);
fv rv_v90=f_div(rv_v88,rv_v89,rv_vl18);
fv rv_v91=f_load(&I[operator_batch + 2][t4],4,rv_vl18);
fv rv_v92=f_exp(rv_v91,rv_vl18);
fv rv_v93=f_splat((float)(total[operator_batch + 2]),rv_vl18);
fv rv_v94=f_div(rv_v92,rv_v93,rv_vl18);
fv rv_v95=f_load(&I[operator_batch + 3][t4],4,rv_vl18);
fv rv_v96=f_exp(rv_v95,rv_vl18);
fv rv_v97=f_splat((float)(total[operator_batch + 3]),rv_vl18);
fv rv_v98=f_div(rv_v96,rv_v97,rv_vl18);
f_store(&Y[operator_batch + 0][t4],4,rv_v86,rv_vl18);
f_store(&Y[operator_batch + 1][t4],4,rv_v90,rv_vl18);
f_store(&Y[operator_batch + 2][t4],4,rv_v94,rv_vl18);
f_store(&Y[operator_batch + 3][t4],4,rv_v98,rv_vl18);
}}t4+=16;{size_t rv_vl18=4;{
fv rv_v99=f_load(&I[operator_batch + 0][t4],4,rv_vl18);
fv rv_v100=f_exp(rv_v99,rv_vl18);
fv rv_v101=f_splat((float)(total[operator_batch + 0]),rv_vl18);
fv rv_v102=f_div(rv_v100,rv_v101,rv_vl18);
fv rv_v103=f_load(&I[operator_batch + 1][t4],4,rv_vl18);
fv rv_v104=f_exp(rv_v103,rv_vl18);
fv rv_v105=f_splat((float)(total[operator_batch + 1]),rv_vl18);
fv rv_v106=f_div(rv_v104,rv_v105,rv_vl18);
fv rv_v107=f_load(&I[operator_batch + 2][t4],4,rv_vl18);
fv rv_v108=f_exp(rv_v107,rv_vl18);
fv rv_v109=f_splat((float)(total[operator_batch + 2]),rv_vl18);
fv rv_v110=f_div(rv_v108,rv_v109,rv_vl18);
fv rv_v111=f_load(&I[operator_batch + 3][t4],4,rv_vl18);
fv rv_v112=f_exp(rv_v111,rv_vl18);
fv rv_v113=f_splat((float)(total[operator_batch + 3]),rv_vl18);
fv rv_v114=f_div(rv_v112,rv_v113,rv_vl18);
f_store(&Y[operator_batch + 0][t4],4,rv_v102,rv_vl18);
f_store(&Y[operator_batch + 1][t4],4,rv_v106,rv_vl18);
f_store(&Y[operator_batch + 2][t4],4,rv_v110,rv_vl18);
f_store(&Y[operator_batch + 3][t4],4,rv_v114,rv_vl18);
}}t4+=4;}
}
}

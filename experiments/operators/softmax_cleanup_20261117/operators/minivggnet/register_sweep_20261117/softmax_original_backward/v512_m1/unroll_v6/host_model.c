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
float DY[32][100];
float DX[32][100];
void kernel(void)
{
int lbv;
int t1;
int t2;
int t3;
int t4;
int ubv;
{
for(t3 = 0;t3 <= 99;t3++){


{t4 = 0;for(;t4+95<=(99);t4+=96){size_t rv_vl1=16;{
fv rv_v2=f_index(t4,rv_vl1);
fv rv_v3=f_splat((float)(t3),rv_vl1);
mv rv_v4=f_eq(rv_v2,rv_v3,rv_vl1);
mv rv_v5=m_not(rv_v4,rv_vl1);
fv rv_v6=f_load(&DX[0][t4],4,rv_vl1);
fv rv_v7=f_load(&DY[0][t4],4,rv_vl1);
fv rv_v8=f_splat((float)(1),rv_vl1);
fv rv_v9=f_splat((float)(DY[0][t3]),rv_vl1);
fv rv_v10=f_msub(rv_v8,rv_v9,rv_v4,rv_vl1);
fv rv_v11=f_mmul(rv_v7,rv_v10,rv_v4,rv_vl1);
fv rv_v12=f_maskadd(rv_v6,rv_v11,rv_v4,rv_vl1);
fv rv_v13=f_mmul(rv_v7,rv_v9,rv_v5,rv_vl1);
fv rv_v14=f_msub(rv_v6,rv_v13,rv_v5,rv_vl1);
fv rv_v15=f_sel(rv_v14,rv_v12,rv_v4,rv_vl1);
fv rv_v16=f_index(t4,rv_vl1);
fv rv_v17=f_splat((float)(16),rv_vl1);
fv rv_v18=f_add(rv_v16,rv_v17,rv_vl1);
fv rv_v19=f_splat((float)(t3),rv_vl1);
mv rv_v20=f_eq(rv_v18,rv_v19,rv_vl1);
mv rv_v21=m_not(rv_v20,rv_vl1);
fv rv_v22=f_load(&DX[0][t4 + 16],4,rv_vl1);
fv rv_v23=f_load(&DY[0][t4 + 16],4,rv_vl1);
fv rv_v24=f_splat((float)(1),rv_vl1);
fv rv_v25=f_splat((float)(DY[0][t3]),rv_vl1);
fv rv_v26=f_msub(rv_v24,rv_v25,rv_v20,rv_vl1);
fv rv_v27=f_mmul(rv_v23,rv_v26,rv_v20,rv_vl1);
fv rv_v28=f_maskadd(rv_v22,rv_v27,rv_v20,rv_vl1);
fv rv_v29=f_mmul(rv_v23,rv_v25,rv_v21,rv_vl1);
fv rv_v30=f_msub(rv_v22,rv_v29,rv_v21,rv_vl1);
fv rv_v31=f_sel(rv_v30,rv_v28,rv_v20,rv_vl1);
fv rv_v32=f_index(t4,rv_vl1);
fv rv_v33=f_splat((float)(32),rv_vl1);
fv rv_v34=f_add(rv_v32,rv_v33,rv_vl1);
fv rv_v35=f_splat((float)(t3),rv_vl1);
mv rv_v36=f_eq(rv_v34,rv_v35,rv_vl1);
mv rv_v37=m_not(rv_v36,rv_vl1);
fv rv_v38=f_load(&DX[0][t4 + 32],4,rv_vl1);
fv rv_v39=f_load(&DY[0][t4 + 32],4,rv_vl1);
fv rv_v40=f_splat((float)(1),rv_vl1);
fv rv_v41=f_splat((float)(DY[0][t3]),rv_vl1);
fv rv_v42=f_msub(rv_v40,rv_v41,rv_v36,rv_vl1);
fv rv_v43=f_mmul(rv_v39,rv_v42,rv_v36,rv_vl1);
fv rv_v44=f_maskadd(rv_v38,rv_v43,rv_v36,rv_vl1);
fv rv_v45=f_mmul(rv_v39,rv_v41,rv_v37,rv_vl1);
fv rv_v46=f_msub(rv_v38,rv_v45,rv_v37,rv_vl1);
fv rv_v47=f_sel(rv_v46,rv_v44,rv_v36,rv_vl1);
fv rv_v48=f_index(t4,rv_vl1);
fv rv_v49=f_splat((float)(48),rv_vl1);
fv rv_v50=f_add(rv_v48,rv_v49,rv_vl1);
fv rv_v51=f_splat((float)(t3),rv_vl1);
mv rv_v52=f_eq(rv_v50,rv_v51,rv_vl1);
mv rv_v53=m_not(rv_v52,rv_vl1);
fv rv_v54=f_load(&DX[0][t4 + 48],4,rv_vl1);
fv rv_v55=f_load(&DY[0][t4 + 48],4,rv_vl1);
fv rv_v56=f_splat((float)(1),rv_vl1);
fv rv_v57=f_splat((float)(DY[0][t3]),rv_vl1);
fv rv_v58=f_msub(rv_v56,rv_v57,rv_v52,rv_vl1);
fv rv_v59=f_mmul(rv_v55,rv_v58,rv_v52,rv_vl1);
fv rv_v60=f_maskadd(rv_v54,rv_v59,rv_v52,rv_vl1);
fv rv_v61=f_mmul(rv_v55,rv_v57,rv_v53,rv_vl1);
fv rv_v62=f_msub(rv_v54,rv_v61,rv_v53,rv_vl1);
fv rv_v63=f_sel(rv_v62,rv_v60,rv_v52,rv_vl1);
fv rv_v64=f_index(t4,rv_vl1);
fv rv_v65=f_splat((float)(64),rv_vl1);
fv rv_v66=f_add(rv_v64,rv_v65,rv_vl1);
fv rv_v67=f_splat((float)(t3),rv_vl1);
mv rv_v68=f_eq(rv_v66,rv_v67,rv_vl1);
mv rv_v69=m_not(rv_v68,rv_vl1);
fv rv_v70=f_load(&DX[0][t4 + 64],4,rv_vl1);
fv rv_v71=f_load(&DY[0][t4 + 64],4,rv_vl1);
fv rv_v72=f_splat((float)(1),rv_vl1);
fv rv_v73=f_splat((float)(DY[0][t3]),rv_vl1);
fv rv_v74=f_msub(rv_v72,rv_v73,rv_v68,rv_vl1);
fv rv_v75=f_mmul(rv_v71,rv_v74,rv_v68,rv_vl1);
fv rv_v76=f_maskadd(rv_v70,rv_v75,rv_v68,rv_vl1);
fv rv_v77=f_mmul(rv_v71,rv_v73,rv_v69,rv_vl1);
fv rv_v78=f_msub(rv_v70,rv_v77,rv_v69,rv_vl1);
fv rv_v79=f_sel(rv_v78,rv_v76,rv_v68,rv_vl1);
fv rv_v80=f_index(t4,rv_vl1);
fv rv_v81=f_splat((float)(80),rv_vl1);
fv rv_v82=f_add(rv_v80,rv_v81,rv_vl1);
fv rv_v83=f_splat((float)(t3),rv_vl1);
mv rv_v84=f_eq(rv_v82,rv_v83,rv_vl1);
mv rv_v85=m_not(rv_v84,rv_vl1);
fv rv_v86=f_load(&DX[0][t4 + 80],4,rv_vl1);
fv rv_v87=f_load(&DY[0][t4 + 80],4,rv_vl1);
fv rv_v88=f_splat((float)(1),rv_vl1);
fv rv_v89=f_splat((float)(DY[0][t3]),rv_vl1);
fv rv_v90=f_msub(rv_v88,rv_v89,rv_v84,rv_vl1);
fv rv_v91=f_mmul(rv_v87,rv_v90,rv_v84,rv_vl1);
fv rv_v92=f_maskadd(rv_v86,rv_v91,rv_v84,rv_vl1);
fv rv_v93=f_mmul(rv_v87,rv_v89,rv_v85,rv_vl1);
fv rv_v94=f_msub(rv_v86,rv_v93,rv_v85,rv_vl1);
fv rv_v95=f_sel(rv_v94,rv_v92,rv_v84,rv_vl1);
f_store(&DX[0][t4],4,rv_v15,rv_vl1);
f_store(&DX[0][t4 + 16],4,rv_v31,rv_vl1);
f_store(&DX[0][t4 + 32],4,rv_v47,rv_vl1);
f_store(&DX[0][t4 + 48],4,rv_v63,rv_vl1);
f_store(&DX[0][t4 + 64],4,rv_v79,rv_vl1);
f_store(&DX[0][t4 + 80],4,rv_v95,rv_vl1);
}}{size_t rv_vl1=4;{
fv rv_v96=f_index(t4,rv_vl1);
fv rv_v97=f_splat((float)(t3),rv_vl1);
mv rv_v98=f_eq(rv_v96,rv_v97,rv_vl1);
mv rv_v99=m_not(rv_v98,rv_vl1);
fv rv_v100=f_load(&DX[0][t4],4,rv_vl1);
fv rv_v101=f_load(&DY[0][t4],4,rv_vl1);
fv rv_v102=f_splat((float)(1),rv_vl1);
fv rv_v103=f_splat((float)(DY[0][t3]),rv_vl1);
fv rv_v104=f_msub(rv_v102,rv_v103,rv_v98,rv_vl1);
fv rv_v105=f_mmul(rv_v101,rv_v104,rv_v98,rv_vl1);
fv rv_v106=f_maskadd(rv_v100,rv_v105,rv_v98,rv_vl1);
fv rv_v107=f_mmul(rv_v101,rv_v103,rv_v99,rv_vl1);
fv rv_v108=f_msub(rv_v100,rv_v107,rv_v99,rv_vl1);
fv rv_v109=f_sel(rv_v108,rv_v106,rv_v98,rv_vl1);
f_store(&DX[0][t4],4,rv_v109,rv_vl1);
}}t4+=4;}
}
}
{


{t2 = 0;for(;t2+95<=(99);t2+=96){size_t rv_vl110=16;{
fv rv_v111=f_load(&DX[0][t2],4,rv_vl110);
fv rv_v112=f_splat((float)(100),rv_vl110);
fv rv_v113=f_div(rv_v111,rv_v112,rv_vl110);
fv rv_v114=f_load(&DX[0][t2 + 16],4,rv_vl110);
fv rv_v115=f_splat((float)(100),rv_vl110);
fv rv_v116=f_div(rv_v114,rv_v115,rv_vl110);
fv rv_v117=f_load(&DX[0][t2 + 32],4,rv_vl110);
fv rv_v118=f_splat((float)(100),rv_vl110);
fv rv_v119=f_div(rv_v117,rv_v118,rv_vl110);
fv rv_v120=f_load(&DX[0][t2 + 48],4,rv_vl110);
fv rv_v121=f_splat((float)(100),rv_vl110);
fv rv_v122=f_div(rv_v120,rv_v121,rv_vl110);
fv rv_v123=f_load(&DX[0][t2 + 64],4,rv_vl110);
fv rv_v124=f_splat((float)(100),rv_vl110);
fv rv_v125=f_div(rv_v123,rv_v124,rv_vl110);
fv rv_v126=f_load(&DX[0][t2 + 80],4,rv_vl110);
fv rv_v127=f_splat((float)(100),rv_vl110);
fv rv_v128=f_div(rv_v126,rv_v127,rv_vl110);
f_store(&DX[0][t2],4,rv_v113,rv_vl110);
f_store(&DX[0][t2 + 16],4,rv_v116,rv_vl110);
f_store(&DX[0][t2 + 32],4,rv_v119,rv_vl110);
f_store(&DX[0][t2 + 48],4,rv_v122,rv_vl110);
f_store(&DX[0][t2 + 64],4,rv_v125,rv_vl110);
f_store(&DX[0][t2 + 80],4,rv_v128,rv_vl110);
}}{size_t rv_vl110=4;{
fv rv_v129=f_load(&DX[0][t2],4,rv_vl110);
fv rv_v130=f_splat((float)(100),rv_vl110);
fv rv_v131=f_div(rv_v129,rv_v130,rv_vl110);
f_store(&DX[0][t2],4,rv_v131,rv_vl110);
}}t2+=4;}
}
}

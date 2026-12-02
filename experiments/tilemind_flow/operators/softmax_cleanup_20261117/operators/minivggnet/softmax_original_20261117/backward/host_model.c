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
float DY[32][100];
float DX[32][100];

static inline fv f_index(int first,size_t n){fv r;for(size_t j=0;j<n;j++)r.x[j]=(float)(first+(int)j);return r;}
static inline fv f_msub(fv x,fv y,mv mask,size_t n){fv r={0};for(size_t j=0;j<n;j++)if(mask.x[j])r.x[j]=x.x[j]-y.x[j];return r;}
static inline fv f_mmul(fv x,fv y,mv mask,size_t n){fv r={0};for(size_t j=0;j<n;j++)if(mask.x[j])r.x[j]=x.x[j]*y.x[j];return r;}

void kernel(void)
{
{
int t1;
int t2;
int t3;
int t4;
register int lbv;
register int ubv;
for(t3 = 0;t3 <= 99;t3++){
lbv = 0;
ubv = 99;


{t4 = lbv;for(;t4+15<=(ubv);t4+=16){size_t rv_vl1=16;{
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
f_store(&DX[0][t4],4,rv_v15,rv_vl1);
}}if(t4<=(ubv)){size_t rv_vl1=f_vl((size_t)(((ubv)-t4)/1+1));{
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
f_store(&DX[0][t4],4,rv_v15,rv_vl1);
}t4+=(int)rv_vl1*1;}}
}
}
{
int t1;
int t2;
register int lbv;
register int ubv;
lbv = 0;
ubv = 99;


{t2 = lbv;for(;t2+15<=(ubv);t2+=16){size_t rv_vl16=16;{
fv rv_v17=f_load(&DX[0][t2],4,rv_vl16);
fv rv_v18=f_splat((float)(100),rv_vl16);
fv rv_v19=f_div(rv_v17,rv_v18,rv_vl16);
f_store(&DX[0][t2],4,rv_v19,rv_vl16);
}}if(t2<=(ubv)){size_t rv_vl16=f_vl((size_t)(((ubv)-t2)/1+1));{
fv rv_v17=f_load(&DX[0][t2],4,rv_vl16);
fv rv_v18=f_splat((float)(100),rv_vl16);
fv rv_v19=f_div(rv_v17,rv_v18,rv_vl16);
f_store(&DX[0][t2],4,rv_v19,rv_vl16);
}t2+=(int)rv_vl16*1;}}
}
}

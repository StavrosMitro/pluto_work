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
float I[32][100];
float Y[32][100];
float E[32][100];
float DY[32][100];
float DX[32][100];
float maximum[32];
float total[32];
float dot[32];
float loss[32];
int labels[32];
void kernel(void)
{
int t1;
int t2;
int t3;
int t4;
int t5;
int t6;
register int lbv;
register int ubv;
{t4 = 0;for(;t4+15<=(31);t4+=16){size_t rv_vl1=16;{
fv rv_v2=f_load(&I[t4][0],400,rv_vl1);
f_store(&maximum[t4],4,rv_v2,rv_vl1);
}}if(t4<=(31)){size_t rv_vl1=f_vl((size_t)(((31)-t4)/1+1));{
fv rv_v2=f_load(&I[t4][0],400,rv_vl1);
f_store(&maximum[t4],4,rv_v2,rv_vl1);
}t4+=(int)rv_vl1*1;}}
for(t4 = 0;t4 <= 31;t4++){
{t6 = 1;for(;t6+15<=(99);t6+=16){size_t rv_vl3=16;{
fv rv_v4=f_load(&I[t4][t6],4,rv_vl3);
maximum[t4]=f_maxred(rv_v4,maximum[t4],rv_vl3);
}}if(t6<=(99)){size_t rv_vl3=f_vl((size_t)(((99)-t6)/1+1));{
fv rv_v4=f_load(&I[t4][t6],4,rv_vl3);
maximum[t4]=f_maxred(rv_v4,maximum[t4],rv_vl3);
}t6+=(int)rv_vl3*1;}}
}
for(t4 = 0;t4 <= 31;t4++){
{t6 = 0;for(;t6+15<=(99);t6+=16){size_t rv_vl5=16;{
fv rv_v6=f_load(&I[t4][t6],4,rv_vl5);
fv rv_v7=f_splat((float)(maximum[t4]),rv_vl5);
fv rv_v8=f_sub(rv_v6,rv_v7,rv_vl5);
fv rv_v9=f_exp(rv_v8,rv_vl5);
f_store(&E[t4][t6],4,rv_v9,rv_vl5);
}}if(t6<=(99)){size_t rv_vl5=f_vl((size_t)(((99)-t6)/1+1));{
fv rv_v6=f_load(&I[t4][t6],4,rv_vl5);
fv rv_v7=f_splat((float)(maximum[t4]),rv_vl5);
fv rv_v8=f_sub(rv_v6,rv_v7,rv_vl5);
fv rv_v9=f_exp(rv_v8,rv_vl5);
f_store(&E[t4][t6],4,rv_v9,rv_vl5);
}t6+=(int)rv_vl5*1;}}
}
{t4 = 0;for(;t4+15<=(31);t4+=16){size_t rv_vl10=16;{
fv rv_v11=f_splat((float)(0.0f),rv_vl10);
f_store(&total[t4],4,rv_v11,rv_vl10);
}}if(t4<=(31)){size_t rv_vl10=f_vl((size_t)(((31)-t4)/1+1));{
fv rv_v11=f_splat((float)(0.0f),rv_vl10);
f_store(&total[t4],4,rv_v11,rv_vl10);
}t4+=(int)rv_vl10*1;}}
for(t4 = 0;t4 <= 31;t4++){
{t6 = 0;for(;t6+15<=(99);t6+=16){size_t rv_vl12=16;{
fv rv_v13=f_load(&E[t4][t6],4,rv_vl12);
total[t4]=f_red(rv_v13,total[t4],rv_vl12);
}}if(t6<=(99)){size_t rv_vl12=f_vl((size_t)(((99)-t6)/1+1));{
fv rv_v13=f_load(&E[t4][t6],4,rv_vl12);
total[t4]=f_red(rv_v13,total[t4],rv_vl12);
}t6+=(int)rv_vl12*1;}}
}
for(t4 = 0;t4 <= 31;t4++){
{t6 = 0;for(;t6+15<=(99);t6+=16){size_t rv_vl14=16;{
fv rv_v15=f_load(&E[t4][t6],4,rv_vl14);
fv rv_v16=f_splat((float)(total[t4]),rv_vl14);
fv rv_v17=f_div(rv_v15,rv_v16,rv_vl14);
f_store(&Y[t4][t6],4,rv_v17,rv_vl14);
}}if(t6<=(99)){size_t rv_vl14=f_vl((size_t)(((99)-t6)/1+1));{
fv rv_v15=f_load(&E[t4][t6],4,rv_vl14);
fv rv_v16=f_splat((float)(total[t4]),rv_vl14);
fv rv_v17=f_div(rv_v15,rv_v16,rv_vl14);
f_store(&Y[t4][t6],4,rv_v17,rv_vl14);
}t6+=(int)rv_vl14*1;}}
}
}

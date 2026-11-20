#include <math.h>
#include "fusion_rvv.h"
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][64][16][16];
float R[32][64][16][16];
float bn_mean[64];
float bn_var[64];
float bn_gamma[64];
float bn_beta[64];
float bn_running_mean[64];
float bn_running_var[64];
float bn_sum[64];
float bn_sqsum[64];
float bn_invstd[32][64];
float Xnorm[32][64][16][16];
float Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void)
{
{
int s1;
int s2;
int s3;
int s4;
int s5;
int s6;
int s7;
int s8;
int s9;
int s10;
int s11;
int s12;
int s13;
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
int t13;
int t14;
int t15;
int t16;
int t17;
int t18;
register int lbv;
register int ubv;
for(t2 = 0;t2 <= 1;t2++){
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl1=16;
{
fv rv_v2=f_splat((float)(0.0f),rv_vl1);
f_store(&bn_sqsum[t5],4,rv_v2,rv_vl1);
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl3=16;
{
fv rv_v4=f_splat((float)(0.0f),rv_vl3);
f_store(&bn_sum[t5],4,rv_v4,rv_vl3);
}
}
}
}
for(t4 = 0;t4 <= 15;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
long v_origin;
size_t rv_region5_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=bias[t5];
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region5_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t11][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t11][0][0]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][1 + t9][v_origin])+z*(4));
for(size_t z=0;z+1<rv_region5_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region5_vl-1]=*(&I[t7][t11][t9][1 + v_origin]+rv_region5_vl-1);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t11][0][1]),vr[0][z]);
for(size_t z=0;z+1<rv_region5_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region5_vl-1]=*(&I[t7][t11][t9][2 + v_origin]+rv_region5_vl-1);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t11][0][2]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][1][0]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t11][2 + t9][v_origin])+z*(4));
for(size_t z=0;z+1<rv_region5_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region5_vl-1]=*(&I[t7][t11][1 + t9][1 + v_origin]+rv_region5_vl-1);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][1][1]),vr[0][z]);
for(size_t z=0;z+1<rv_region5_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region5_vl-1]=*(&I[t7][t11][1 + t9][2 + v_origin]+rv_region5_vl-1);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][1][2]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t11][2][0]),vr[0][z]);
for(size_t z=0;z+1<rv_region5_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region5_vl-1]=*(&I[t7][t11][2 + t9][1 + v_origin]+rv_region5_vl-1);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t11][2][1]),vr[0][z]);
for(size_t z=0;z+1<rv_region5_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region5_vl-1]=*(&I[t7][t11][2 + t9][2 + v_origin]+rv_region5_vl-1);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t11][2][2]),vr[0][z]);
}
for(size_t z=0;z<rv_region5_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
vr[1][0]=bn_sum[t5];
for(size_t z=0;z<rv_region5_vl;z++) vr[1][0]+=vr[0][z];
bn_sum[t5]=vr[1][0];
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl6=16;
{
fv rv_v7=f_load(&bn_sum[t5],4,rv_vl6);
fv rv_v8=f_splat((float)(1.0f / 8192),rv_vl6);
fv rv_v9=f_mul(rv_v7,rv_v8,rv_vl6);
f_store(&bn_mean[t5],4,rv_v9,rv_vl6);
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl10=16;
{
fv rv_v11=f_splat((float)(1.0f - 0.1f),rv_vl10);
fv rv_v12=f_load(&bn_running_mean[t5],4,rv_vl10);
fv rv_v13=f_mul(rv_v11,rv_v12,rv_vl10);
fv rv_v14=f_splat((float)(0.1f),rv_vl10);
fv rv_v15=f_load(&bn_mean[t5],4,rv_vl10);
fv rv_v16=f_mul(rv_v14,rv_v15,rv_vl10);
fv rv_v17=f_add(rv_v13,rv_v16,rv_vl10);
f_store(&bn_running_mean[t5],4,rv_v17,rv_vl10);
}
}
}
}
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region18_vl=16;float vr[32][16];
vr[0][0]=bn_sqsum[t5];
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
for(size_t z=0;z<rv_region18_vl;z++) vr[1][z]=*(float*)((char*)(&R[(-31) + t7][t5][(-15) + t9][(-15) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[3][z];
}
}
bn_sqsum[t5]=vr[0][0];
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl19=16;
{
fv rv_v20=f_load(&bn_sqsum[t5],4,rv_vl19);
fv rv_v21=f_splat((float)(1.0f / 8192),rv_vl19);
fv rv_v22=f_mul(rv_v20,rv_v21,rv_vl19);
f_store(&bn_var[t5],4,rv_v22,rv_vl19);
}
}
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl23=16;
{
fv rv_v24=f_load(&R[0][t5][0][0],1024,rv_vl23);
fv rv_v25=f_load(&bn_mean[t5],4,rv_vl23);
fv rv_v26=f_sub(rv_v24,rv_v25,rv_vl23);
fv rv_v27=f_load(&bn_invstd[0][t5],4,rv_vl23);
fv rv_v28=f_mul(rv_v26,rv_v27,rv_vl23);
f_store(&Xnorm[0][t5][0][0],1024,rv_v28,rv_vl23);
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl29=16;
{
fv rv_v30=f_load(&bn_gamma[t5],4,rv_vl29);
fv rv_v31=f_load(&Xnorm[0][t5][0][0],1024,rv_vl29);
fv rv_v32=f_mul(rv_v30,rv_v31,rv_vl29);
fv rv_v33=f_load(&bn_beta[t5],4,rv_vl29);
fv rv_v34=f_add(rv_v32,rv_v33,rv_vl29);
f_store(&Y[0][t5][0][0],1024,rv_v34,rv_vl29);
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl35=16;
{
fv rv_v36=f_splat((float)(1.0f - 0.1f),rv_vl35);
fv rv_v37=f_load(&bn_running_var[t5],4,rv_vl35);
fv rv_v38=f_mul(rv_v36,rv_v37,rv_vl35);
fv rv_v39=f_splat((float)(0.1f),rv_vl35);
fv rv_v40=f_load(&bn_var[t5],4,rv_vl35);
fv rv_v41=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl35);
fv rv_v42=f_mul(rv_v40,rv_v41,rv_vl35);
fv rv_v43=f_mul(rv_v39,rv_v42,rv_vl35);
fv rv_v44=f_add(rv_v38,rv_v43,rv_vl35);
f_store(&bn_running_var[t5],4,rv_v44,rv_vl35);
}
}
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl45=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v46=f_load(&R[0][t5][0][t7 - 30],4,rv_vl45);
fv rv_v47=f_splat((float)(bn_mean[t5]),rv_vl45);
fv rv_v48=f_sub(rv_v46,rv_v47,rv_vl45);
fv rv_v49=f_splat((float)(bn_invstd[0][t5]),rv_vl45);
fv rv_v50=f_mul(rv_v48,rv_v49,rv_vl45);
f_store(&Xnorm[0][t5][0][t7 - 30],4,rv_v50,rv_vl45);
fv rv_v51=f_splat((float)(bn_gamma[t5]),rv_vl45);
fv rv_v52=f_mul(rv_v51,rv_v50,rv_vl45);
fv rv_v53=f_splat((float)(bn_beta[t5]),rv_vl45);
fv rv_v54=f_add(rv_v52,rv_v53,rv_vl45);
f_store(&Y[0][t5][0][t7 - 30],4,rv_v54,rv_vl45);
}
t7+=(int)rv_vl45*1;
}
}
}
}
for(t4 = 15;t4 <= 18;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
{
t9 = 30;
{
size_t rv_vl55=16;
{
fv rv_v56=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl55);
fv rv_v57=f_splat((float)(bn_mean[t5]),rv_vl55);
fv rv_v58=f_sub(rv_v56,rv_v57,rv_vl55);
fv rv_v59=f_splat((float)(bn_invstd[0][t5]),rv_vl55);
fv rv_v60=f_mul(rv_v58,rv_v59,rv_vl55);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v60,rv_vl55);
fv rv_v61=f_splat((float)(bn_gamma[t5]),rv_vl55);
fv rv_v62=f_mul(rv_v61,rv_v60,rv_vl55);
fv rv_v63=f_splat((float)(bn_beta[t5]),rv_vl55);
fv rv_v64=f_add(rv_v62,rv_v63,rv_vl55);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v64,rv_vl55);
}
}
t9+=16;
}
}
}
}
for(t4 = 19;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 30;
{
size_t rv_vl65=8;
{
fv rv_v66=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl65);
fv rv_v67=f_splat((float)(bn_mean[t5]),rv_vl65);
fv rv_v68=f_sub(rv_v66,rv_v67,rv_vl65);
fv rv_v69=f_splat((float)(bn_invstd[0][t5]),rv_vl65);
fv rv_v70=f_mul(rv_v68,rv_v69,rv_vl65);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v70,rv_vl65);
fv rv_v71=f_splat((float)(bn_gamma[t5]),rv_vl65);
fv rv_v72=f_mul(rv_v71,rv_v70,rv_vl65);
fv rv_v73=f_splat((float)(bn_beta[t5]),rv_vl65);
fv rv_v74=f_add(rv_v72,rv_v73,rv_vl65);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v74,rv_vl65);
}
}
t9+=8;
}
{
t9 = 38;
{
size_t rv_vl75=8;
{
fv rv_v76=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl75);
fv rv_v77=f_splat((float)(bn_mean[t5]),rv_vl75);
fv rv_v78=f_sub(rv_v76,rv_v77,rv_vl75);
fv rv_v79=f_splat((float)(bn_invstd[0][t5]),rv_vl75);
fv rv_v80=f_mul(rv_v78,rv_v79,rv_vl75);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v80,rv_vl75);
fv rv_v81=f_splat((float)(bn_gamma[t5]),rv_vl75);
fv rv_v82=f_mul(rv_v81,rv_v80,rv_vl75);
fv rv_v83=f_splat((float)(bn_beta[t5]),rv_vl75);
fv rv_v84=f_add(rv_v82,rv_v83,rv_vl75);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v84,rv_vl75);
fv rv_v85=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl75);
fv rv_v86=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl75);
mv rv_v87=f_ge(rv_v85,rv_v86,rv_vl75);
fv rv_v88=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl75);
mv rv_v89=f_ge(rv_v85,rv_v88,rv_vl75);
mv rv_v90=m_and(rv_v87,rv_v89,rv_vl75);
fv rv_v91=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl75);
mv rv_v92=f_ge(rv_v85,rv_v91,rv_vl75);
mv rv_v93=m_and(rv_v90,rv_v92,rv_vl75);
iv rv_v94=i_splat((int32_t)(0),rv_vl75);
mv rv_v95=f_ge(rv_v86,rv_v88,rv_vl75);
mv rv_v96=f_ge(rv_v86,rv_v91,rv_vl75);
mv rv_v97=m_and(rv_v95,rv_v96,rv_vl75);
iv rv_v98=i_splat((int32_t)(2),rv_vl75);
mv rv_v99=f_ge(rv_v88,rv_v91,rv_vl75);
iv rv_v100=i_splat((int32_t)(1),rv_vl75);
iv rv_v101=i_splat((int32_t)(3),rv_vl75);
iv rv_v102=i_sel(rv_v101,rv_v100,rv_v99,rv_vl75);
iv rv_v103=i_sel(rv_v102,rv_v98,rv_v97,rv_vl75);
iv rv_v104=i_sel(rv_v103,rv_v94,rv_v93,rv_vl75);
i_store(&PoolIdx[0][t5][t7 - 38][t9 - 38],4,rv_v104,rv_vl75);
fv rv_v105=f_sel(rv_v86,rv_v85,rv_v87,rv_vl75);
fv rv_v106=f_sel(rv_v91,rv_v88,rv_v99,rv_vl75);
mv rv_v107=f_ge(rv_v105,rv_v106,rv_vl75);
fv rv_v108=f_sel(rv_v106,rv_v105,rv_v107,rv_vl75);
f_store(&P[0][t5][t7 - 38][t9 - 38],4,rv_v108,rv_vl75);
}
}
t9+=8;
}
}
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = bn_invstd[0][t5];
for(t9 = 30;t9 <= 37;t9++){
{
t11 = 30;
{
size_t rv_vl109=16;
{
fv rv_v110=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl109);
fv rv_v111=f_splat((float)(bn_mean[t5]),rv_vl109);
fv rv_v112=f_sub(rv_v110,rv_v111,rv_vl109);
fv rv_v113=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl109);
fv rv_v114=f_mul(rv_v112,rv_v113,rv_vl109);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v114,rv_vl109);
fv rv_v115=f_splat((float)(bn_gamma[t5]),rv_vl109);
fv rv_v116=f_mul(rv_v115,rv_v114,rv_vl109);
fv rv_v117=f_splat((float)(bn_beta[t5]),rv_vl109);
fv rv_v118=f_add(rv_v116,rv_v117,rv_vl109);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v118,rv_vl109);
}
}
t11+=16;
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
{
size_t rv_vl119=8;
{
fv rv_v120=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl119);
fv rv_v121=f_splat((float)(bn_mean[t5]),rv_vl119);
fv rv_v122=f_sub(rv_v120,rv_v121,rv_vl119);
fv rv_v123=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl119);
fv rv_v124=f_mul(rv_v122,rv_v123,rv_vl119);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v124,rv_vl119);
fv rv_v125=f_splat((float)(bn_gamma[t5]),rv_vl119);
fv rv_v126=f_mul(rv_v125,rv_v124,rv_vl119);
fv rv_v127=f_splat((float)(bn_beta[t5]),rv_vl119);
fv rv_v128=f_add(rv_v126,rv_v127,rv_vl119);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v128,rv_vl119);
}
}
t11+=8;
}
{
t11 = 38;
{
size_t rv_vl129=8;
{
fv rv_v130=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl129);
fv rv_v131=f_splat((float)(bn_mean[t5]),rv_vl129);
fv rv_v132=f_sub(rv_v130,rv_v131,rv_vl129);
fv rv_v133=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl129);
fv rv_v134=f_mul(rv_v132,rv_v133,rv_vl129);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v134,rv_vl129);
fv rv_v135=f_splat((float)(bn_gamma[t5]),rv_vl129);
fv rv_v136=f_mul(rv_v135,rv_v134,rv_vl129);
fv rv_v137=f_splat((float)(bn_beta[t5]),rv_vl129);
fv rv_v138=f_add(rv_v136,rv_v137,rv_vl129);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v138,rv_vl129);
fv rv_v139=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl129);
fv rv_v140=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl129);
mv rv_v141=f_ge(rv_v139,rv_v140,rv_vl129);
fv rv_v142=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl129);
mv rv_v143=f_ge(rv_v139,rv_v142,rv_vl129);
mv rv_v144=m_and(rv_v141,rv_v143,rv_vl129);
fv rv_v145=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl129);
mv rv_v146=f_ge(rv_v139,rv_v145,rv_vl129);
mv rv_v147=m_and(rv_v144,rv_v146,rv_vl129);
iv rv_v148=i_splat((int32_t)(0),rv_vl129);
mv rv_v149=f_ge(rv_v140,rv_v142,rv_vl129);
mv rv_v150=f_ge(rv_v140,rv_v145,rv_vl129);
mv rv_v151=m_and(rv_v149,rv_v150,rv_vl129);
iv rv_v152=i_splat((int32_t)(2),rv_vl129);
mv rv_v153=f_ge(rv_v142,rv_v145,rv_vl129);
iv rv_v154=i_splat((int32_t)(1),rv_vl129);
iv rv_v155=i_splat((int32_t)(3),rv_vl129);
iv rv_v156=i_sel(rv_v155,rv_v154,rv_v153,rv_vl129);
iv rv_v157=i_sel(rv_v156,rv_v152,rv_v151,rv_vl129);
iv rv_v158=i_sel(rv_v157,rv_v148,rv_v147,rv_vl129);
i_store(&PoolIdx[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v158,rv_vl129);
fv rv_v159=f_sel(rv_v140,rv_v139,rv_v141,rv_vl129);
fv rv_v160=f_sel(rv_v145,rv_v142,rv_v153,rv_vl129);
mv rv_v161=f_ge(rv_v159,rv_v160,rv_vl129);
fv rv_v162=f_sel(rv_v160,rv_v159,rv_v161,rv_vl129);
f_store(&P[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v162,rv_vl129);
}
}
t11+=8;
}
}
}
}
}
}
}
}

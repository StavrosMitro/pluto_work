#include <math.h>
#include "fusion_rvv.h"
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[32][16][16][64];
float R[32][16][16][64];
float bn_mean[64];
float bn_var[64];
float bn_gamma[64];
float bn_beta[64];
float bn_running_mean[64];
float bn_running_var[64];
float bn_sum[64];
float bn_sqsum[64];
float bn_invstd[32][64];
float Xnorm[32][16][16][64];
float Y[32][16][16][64];
float P[32][8][8][64];
int PoolIdx[32][8][8][64];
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
int t19;
int t20;
int t21;
int t22;
int t23;
int t24;
int t25;
int t26;
register int lbv;
register int ubv;
for(t2 = 0;t2 <= 7;t2++){
for(t13 = 4 * t2;t13 <= ((4 * t2) + 3);t13++){
for(t15 = 0;t15 <= 15;t15++){
for(t17 = 0;t17 <= 15;t17++){
for(t19 = 0;t19 <= 63;t19++){
long v_origin;
size_t rv_region1_vl=16;float vr[32][16];
for(size_t z=0;z<rv_region1_vl;z++)vr[0][z]=bias[t19];
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region1_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15][t17][v_origin])+z*(4));
for(size_t z=0;z<rv_region1_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][0][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region1_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region1_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region1_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15][1 + t17][v_origin])+z*(4));
for(size_t z=0;z<rv_region1_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][1][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region1_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region1_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region1_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15][2 + t17][v_origin])+z*(4));
for(size_t z=0;z<rv_region1_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][2][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region1_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region1_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region1_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][1 + t15][t17][v_origin])+z*(4));
for(size_t z=0;z<rv_region1_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][0][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region1_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region1_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region1_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][1 + t15][1 + t17][v_origin])+z*(4));
for(size_t z=0;z<rv_region1_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][1][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region1_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region1_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region1_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][1 + t15][2 + t17][v_origin])+z*(4));
for(size_t z=0;z<rv_region1_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][2][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region1_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region1_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region1_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][2 + t15][t17][v_origin])+z*(4));
for(size_t z=0;z<rv_region1_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][0][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region1_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region1_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region1_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][2 + t15][1 + t17][v_origin])+z*(4));
for(size_t z=0;z<rv_region1_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][1][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region1_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region1_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region1_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][2 + t15][2 + t17][v_origin])+z*(4));
for(size_t z=0;z<rv_region1_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][2][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region1_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region1_vl;z++) vr[0][0]+=vr[5][z];
}
O[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region1_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
}
}
}
}
}
}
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
{
t5 = 4 * t2;
{
size_t rv_vl2=4;
{
fv rv_v3=f_splat((float)(0.0f),rv_vl2);
f_store(&bn_sqsum[t5],4,rv_v3,rv_vl2);
}
}
t5+=4;
}
{
t5 = 4 * t2;
{
size_t rv_vl4=4;
{
fv rv_v5=f_splat((float)(0.0f),rv_vl4);
f_store(&bn_sum[t5],4,rv_v5,rv_vl4);
}
}
t5+=4;
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
long v_origin;
size_t rv_region6_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region6_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[1][z];
}
}
}
bn_sum[t5]=vr[0][0];
}
{
t5 = 4 * t2;
{
size_t rv_vl7=4;
{
fv rv_v8=f_load(&bn_sum[t5],4,rv_vl7);
fv rv_v9=f_splat((float)(1.0f / 8192),rv_vl7);
fv rv_v10=f_mul(rv_v8,rv_v9,rv_vl7);
f_store(&bn_mean[t5],4,rv_v10,rv_vl7);
}
}
t5+=4;
}
{
t5 = 4 * t2;
{
size_t rv_vl11=4;
{
fv rv_v12=f_splat((float)(1.0f - 0.1f),rv_vl11);
fv rv_v13=f_load(&bn_running_mean[t5],4,rv_vl11);
fv rv_v14=f_mul(rv_v12,rv_v13,rv_vl11);
fv rv_v15=f_splat((float)(0.1f),rv_vl11);
fv rv_v16=f_load(&bn_mean[t5],4,rv_vl11);
fv rv_v17=f_mul(rv_v15,rv_v16,rv_vl11);
fv rv_v18=f_add(rv_v14,rv_v17,rv_vl11);
f_store(&bn_running_mean[t5],4,rv_v18,rv_vl11);
}
}
t5+=4;
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
long v_origin;
size_t rv_region19_vl=16;float vr[32][16];
vr[0][0]=bn_sqsum[t5];
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
for(size_t z=0;z<rv_region19_vl;z++) vr[1][z]=*(float*)((char*)(&R[(-31) + t7][(-15) + t9][(-15) + v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[3][z];
}
}
}
bn_sqsum[t5]=vr[0][0];
}
{
t5 = 4 * t2;
{
size_t rv_vl20=4;
{
fv rv_v21=f_load(&bn_sqsum[t5],4,rv_vl20);
fv rv_v22=f_splat((float)(1.0f / 8192),rv_vl20);
fv rv_v23=f_mul(rv_v21,rv_v22,rv_vl20);
f_store(&bn_var[t5],4,rv_v23,rv_vl20);
}
}
t5+=4;
}
for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 4 * t2;
{
size_t rv_vl24=4;
{
fv rv_v25=f_load(&R[0][0][0][t5],4,rv_vl24);
fv rv_v26=f_load(&bn_mean[t5],4,rv_vl24);
fv rv_v27=f_sub(rv_v25,rv_v26,rv_vl24);
fv rv_v28=f_load(&bn_invstd[0][t5],4,rv_vl24);
fv rv_v29=f_mul(rv_v27,rv_v28,rv_vl24);
f_store(&Xnorm[0][0][0][t5],4,rv_v29,rv_vl24);
}
}
t5+=4;
}
{
t5 = 4 * t2;
{
size_t rv_vl30=4;
{
fv rv_v31=f_load(&bn_gamma[t5],4,rv_vl30);
fv rv_v32=f_load(&Xnorm[0][0][0][t5],4,rv_vl30);
fv rv_v33=f_mul(rv_v31,rv_v32,rv_vl30);
fv rv_v34=f_load(&bn_beta[t5],4,rv_vl30);
fv rv_v35=f_add(rv_v33,rv_v34,rv_vl30);
f_store(&Y[0][0][0][t5],4,rv_v35,rv_vl30);
}
}
t5+=4;
}
{
t5 = 4 * t2;
{
size_t rv_vl36=4;
{
fv rv_v37=f_splat((float)(1.0f - 0.1f),rv_vl36);
fv rv_v38=f_load(&bn_running_var[t5],4,rv_vl36);
fv rv_v39=f_mul(rv_v37,rv_v38,rv_vl36);
fv rv_v40=f_splat((float)(0.1f),rv_vl36);
fv rv_v41=f_load(&bn_var[t5],4,rv_vl36);
fv rv_v42=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl36);
fv rv_v43=f_mul(rv_v41,rv_v42,rv_vl36);
fv rv_v44=f_mul(rv_v40,rv_v43,rv_vl36);
fv rv_v45=f_add(rv_v39,rv_v44,rv_vl36);
f_store(&bn_running_var[t5],4,rv_v45,rv_vl36);
}
}
t5+=4;
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
{
t7 = 31;
{
size_t rv_vl46=15;
{
fv rv_v47=f_load(&R[0][0][t7 - 30][t5],256,rv_vl46);
fv rv_v48=f_splat((float)(bn_mean[t5]),rv_vl46);
fv rv_v49=f_sub(rv_v47,rv_v48,rv_vl46);
fv rv_v50=f_splat((float)(bn_invstd[0][t5]),rv_vl46);
fv rv_v51=f_mul(rv_v49,rv_v50,rv_vl46);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v51,rv_vl46);
fv rv_v52=f_splat((float)(bn_gamma[t5]),rv_vl46);
fv rv_v53=f_mul(rv_v52,rv_v51,rv_vl46);
fv rv_v54=f_splat((float)(bn_beta[t5]),rv_vl46);
fv rv_v55=f_add(rv_v53,rv_v54,rv_vl46);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v55,rv_vl46);
}
}
t7+=15;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 37;t7++){
{
t9 = 30;
{
size_t rv_vl56=16;
{
fv rv_v57=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl56);
fv rv_v58=f_splat((float)(bn_mean[t5]),rv_vl56);
fv rv_v59=f_sub(rv_v57,rv_v58,rv_vl56);
fv rv_v60=f_splat((float)(bn_invstd[0][t5]),rv_vl56);
fv rv_v61=f_mul(rv_v59,rv_v60,rv_vl56);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v61,rv_vl56);
fv rv_v62=f_splat((float)(bn_gamma[t5]),rv_vl56);
fv rv_v63=f_mul(rv_v62,rv_v61,rv_vl56);
fv rv_v64=f_splat((float)(bn_beta[t5]),rv_vl56);
fv rv_v65=f_add(rv_v63,rv_v64,rv_vl56);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v65,rv_vl56);
}
}
t9+=16;
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 38;t7 <= 45;t7++){
{
t9 = 30;
{
size_t rv_vl66=8;
{
fv rv_v67=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl66);
fv rv_v68=f_splat((float)(bn_mean[t5]),rv_vl66);
fv rv_v69=f_sub(rv_v67,rv_v68,rv_vl66);
fv rv_v70=f_splat((float)(bn_invstd[0][t5]),rv_vl66);
fv rv_v71=f_mul(rv_v69,rv_v70,rv_vl66);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v71,rv_vl66);
fv rv_v72=f_splat((float)(bn_gamma[t5]),rv_vl66);
fv rv_v73=f_mul(rv_v72,rv_v71,rv_vl66);
fv rv_v74=f_splat((float)(bn_beta[t5]),rv_vl66);
fv rv_v75=f_add(rv_v73,rv_v74,rv_vl66);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v75,rv_vl66);
}
}
t9+=8;
}
{
t9 = 38;
{
size_t rv_vl76=8;
{
fv rv_v77=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl76);
fv rv_v78=f_splat((float)(bn_mean[t5]),rv_vl76);
fv rv_v79=f_sub(rv_v77,rv_v78,rv_vl76);
fv rv_v80=f_splat((float)(bn_invstd[0][t5]),rv_vl76);
fv rv_v81=f_mul(rv_v79,rv_v80,rv_vl76);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v81,rv_vl76);
fv rv_v82=f_splat((float)(bn_gamma[t5]),rv_vl76);
fv rv_v83=f_mul(rv_v82,rv_v81,rv_vl76);
fv rv_v84=f_splat((float)(bn_beta[t5]),rv_vl76);
fv rv_v85=f_add(rv_v83,rv_v84,rv_vl76);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v85,rv_vl76);
fv rv_v86=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl76);
fv rv_v87=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl76);
mv rv_v88=f_ge(rv_v86,rv_v87,rv_vl76);
fv rv_v89=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl76);
mv rv_v90=f_ge(rv_v86,rv_v89,rv_vl76);
mv rv_v91=m_and(rv_v88,rv_v90,rv_vl76);
fv rv_v92=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl76);
mv rv_v93=f_ge(rv_v86,rv_v92,rv_vl76);
mv rv_v94=m_and(rv_v91,rv_v93,rv_vl76);
iv rv_v95=i_splat((int32_t)(0),rv_vl76);
mv rv_v96=f_ge(rv_v87,rv_v89,rv_vl76);
mv rv_v97=f_ge(rv_v87,rv_v92,rv_vl76);
mv rv_v98=m_and(rv_v96,rv_v97,rv_vl76);
iv rv_v99=i_splat((int32_t)(2),rv_vl76);
mv rv_v100=f_ge(rv_v89,rv_v92,rv_vl76);
iv rv_v101=i_splat((int32_t)(1),rv_vl76);
iv rv_v102=i_splat((int32_t)(3),rv_vl76);
iv rv_v103=i_sel(rv_v102,rv_v101,rv_v100,rv_vl76);
iv rv_v104=i_sel(rv_v103,rv_v99,rv_v98,rv_vl76);
iv rv_v105=i_sel(rv_v104,rv_v95,rv_v94,rv_vl76);
i_store(&PoolIdx[0][t7 - 38][t9 - 38][t5],256,rv_v105,rv_vl76);
fv rv_v106=f_sel(rv_v87,rv_v86,rv_v88,rv_vl76);
fv rv_v107=f_sel(rv_v92,rv_v89,rv_v100,rv_vl76);
mv rv_v108=f_ge(rv_v106,rv_v107,rv_vl76);
fv rv_v109=f_sel(rv_v107,rv_v106,rv_v108,rv_vl76);
f_store(&P[0][t7 - 38][t9 - 38][t5],256,rv_v109,rv_vl76);
}
}
t9+=8;
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 63;t7 <= 93;t7++){
bn_invstd[t7 - 62][t5] = bn_invstd[0][t5];
for(t9 = 30;t9 <= 37;t9++){
{
t11 = 30;
{
size_t rv_vl110=16;
{
fv rv_v111=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl110);
fv rv_v112=f_splat((float)(bn_mean[t5]),rv_vl110);
fv rv_v113=f_sub(rv_v111,rv_v112,rv_vl110);
fv rv_v114=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl110);
fv rv_v115=f_mul(rv_v113,rv_v114,rv_vl110);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v115,rv_vl110);
fv rv_v116=f_splat((float)(bn_gamma[t5]),rv_vl110);
fv rv_v117=f_mul(rv_v116,rv_v115,rv_vl110);
fv rv_v118=f_splat((float)(bn_beta[t5]),rv_vl110);
fv rv_v119=f_add(rv_v117,rv_v118,rv_vl110);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v119,rv_vl110);
}
}
t11+=16;
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
{
size_t rv_vl120=8;
{
fv rv_v121=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl120);
fv rv_v122=f_splat((float)(bn_mean[t5]),rv_vl120);
fv rv_v123=f_sub(rv_v121,rv_v122,rv_vl120);
fv rv_v124=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl120);
fv rv_v125=f_mul(rv_v123,rv_v124,rv_vl120);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v125,rv_vl120);
fv rv_v126=f_splat((float)(bn_gamma[t5]),rv_vl120);
fv rv_v127=f_mul(rv_v126,rv_v125,rv_vl120);
fv rv_v128=f_splat((float)(bn_beta[t5]),rv_vl120);
fv rv_v129=f_add(rv_v127,rv_v128,rv_vl120);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v129,rv_vl120);
}
}
t11+=8;
}
{
t11 = 38;
{
size_t rv_vl130=8;
{
fv rv_v131=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl130);
fv rv_v132=f_splat((float)(bn_mean[t5]),rv_vl130);
fv rv_v133=f_sub(rv_v131,rv_v132,rv_vl130);
fv rv_v134=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl130);
fv rv_v135=f_mul(rv_v133,rv_v134,rv_vl130);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v135,rv_vl130);
fv rv_v136=f_splat((float)(bn_gamma[t5]),rv_vl130);
fv rv_v137=f_mul(rv_v136,rv_v135,rv_vl130);
fv rv_v138=f_splat((float)(bn_beta[t5]),rv_vl130);
fv rv_v139=f_add(rv_v137,rv_v138,rv_vl130);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v139,rv_vl130);
fv rv_v140=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl130);
fv rv_v141=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl130);
mv rv_v142=f_ge(rv_v140,rv_v141,rv_vl130);
fv rv_v143=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl130);
mv rv_v144=f_ge(rv_v140,rv_v143,rv_vl130);
mv rv_v145=m_and(rv_v142,rv_v144,rv_vl130);
fv rv_v146=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl130);
mv rv_v147=f_ge(rv_v140,rv_v146,rv_vl130);
mv rv_v148=m_and(rv_v145,rv_v147,rv_vl130);
iv rv_v149=i_splat((int32_t)(0),rv_vl130);
mv rv_v150=f_ge(rv_v141,rv_v143,rv_vl130);
mv rv_v151=f_ge(rv_v141,rv_v146,rv_vl130);
mv rv_v152=m_and(rv_v150,rv_v151,rv_vl130);
iv rv_v153=i_splat((int32_t)(2),rv_vl130);
mv rv_v154=f_ge(rv_v143,rv_v146,rv_vl130);
iv rv_v155=i_splat((int32_t)(1),rv_vl130);
iv rv_v156=i_splat((int32_t)(3),rv_vl130);
iv rv_v157=i_sel(rv_v156,rv_v155,rv_v154,rv_vl130);
iv rv_v158=i_sel(rv_v157,rv_v153,rv_v152,rv_vl130);
iv rv_v159=i_sel(rv_v158,rv_v149,rv_v148,rv_vl130);
i_store(&PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v159,rv_vl130);
fv rv_v160=f_sel(rv_v141,rv_v140,rv_v142,rv_vl130);
fv rv_v161=f_sel(rv_v146,rv_v143,rv_v154,rv_vl130);
mv rv_v162=f_ge(rv_v160,rv_v161,rv_vl130);
fv rv_v163=f_sel(rv_v161,rv_v160,rv_v162,rv_vl130);
f_store(&P[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v163,rv_vl130);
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

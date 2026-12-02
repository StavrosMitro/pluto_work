#include <math.h>
#include "fusion_rvv.h"
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[32][64][288];
float R[32][64][288];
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
{
long v_origin;
size_t rv_region5_vl=16;float vr[32][16];
for(v_origin=0;v_origin<=(0)+272;v_origin+=16){
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=bias[t5];
for(t9 = 0;t9 <= 63;t9++){
for(size_t z=0;z<rv_region5_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t9][0][0]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9][18 + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region5_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region5_vl-1]=*(&I[t7][t9][1 + v_origin]+rv_region5_vl-1);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t9][0][1]),vr[0][z]);
for(size_t z=0;z+1<rv_region5_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region5_vl-1]=*(&I[t7][t9][2 + v_origin]+rv_region5_vl-1);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t9][0][2]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t9][1][0]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9][36 + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region5_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region5_vl-1]=*(&I[t7][t9][19 + v_origin]+rv_region5_vl-1);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t9][1][1]),vr[0][z]);
for(size_t z=0;z+1<rv_region5_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region5_vl-1]=*(&I[t7][t9][20 + v_origin]+rv_region5_vl-1);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t9][1][2]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t9][2][0]),vr[0][z]);
for(size_t z=0;z+1<rv_region5_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region5_vl-1]=*(&I[t7][t9][37 + v_origin]+rv_region5_vl-1);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t9][2][1]),vr[0][z]);
for(size_t z=0;z+1<rv_region5_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region5_vl-1]=*(&I[t7][t9][38 + v_origin]+rv_region5_vl-1);
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t9][2][2]),vr[0][z]);
}
for(size_t z=0;z<rv_region5_vl;z++) (&O[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t7][t5][v_origin])[z]=vr[0][z];
}
}
{
long v_origin;
size_t rv_region6_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
for(size_t z=0;z<rv_region6_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][v_origin + (3 * t9)])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[1][z];
}
}
bn_sum[t5]=vr[0][0];
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl7=16;
{
fv rv_v8=f_load(&bn_sum[t5],4,rv_vl7);
fv rv_v9=f_splat((float)(1.0f / 8192),rv_vl7);
fv rv_v10=f_mul(rv_v8,rv_v9,rv_vl7);
f_store(&bn_mean[t5],4,rv_v10,rv_vl7);
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl11=16;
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
}
}
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region19_vl=16;float vr[32][16];
vr[0][0]=bn_sqsum[t5];
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
for(size_t z=0;z<rv_region19_vl;z++) vr[1][z]=*(float*)((char*)(&R[(-31) + t7][t5][v_origin + (3 * t9)])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[3][z];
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
size_t rv_vl20=16;
{
fv rv_v21=f_load(&bn_sqsum[t5],4,rv_vl20);
fv rv_v22=f_splat((float)(1.0f / 8192),rv_vl20);
fv rv_v23=f_mul(rv_v21,rv_v22,rv_vl20);
f_store(&bn_var[t5],4,rv_v23,rv_vl20);
}
}
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

for(t4 = 0;t4 <= 7;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = 2 * t4;
{
size_t rv_vl24=2;
{
fv rv_v25=f_load(&R[0][t5][t7],4,rv_vl24);
fv rv_v26=f_splat((float)(bn_mean[t5]),rv_vl24);
fv rv_v27=f_sub(rv_v25,rv_v26,rv_vl24);
fv rv_v28=f_splat((float)(bn_invstd[0][t5]),rv_vl24);
fv rv_v29=f_mul(rv_v27,rv_v28,rv_vl24);
f_store(&Xnorm[0][t5][0][t7],4,rv_v29,rv_vl24);
fv rv_v30=f_splat((float)(bn_gamma[t5]),rv_vl24);
fv rv_v31=f_mul(rv_v30,rv_v29,rv_vl24);
fv rv_v32=f_splat((float)(bn_beta[t5]),rv_vl24);
fv rv_v33=f_add(rv_v31,rv_v32,rv_vl24);
f_store(&Y[0][t5][0][t7],4,rv_v33,rv_vl24);
}
}
t7+=2;
}
}
}
for(t4 = 0;t4 <= 7;t4++){
if(t4 >= 1){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
Xnorm[0][t5][2 * t4][0] = (R[0][t5][(18 * 2) * t4] - bn_mean[t5]) * bn_invstd[0][t5];
Y[0][t5][2 * t4][0] = (bn_gamma[t5] * Xnorm[0][t5][2 * t4][0]) + bn_beta[t5];
{
t9 = 1;
{
size_t rv_vl34=15;
{
fv rv_v35=f_load(&R[0][t5][((18 * 2) * t4) + t9],4,rv_vl34);
fv rv_v36=f_splat((float)(bn_mean[t5]),rv_vl34);
fv rv_v37=f_sub(rv_v35,rv_v36,rv_vl34);
fv rv_v38=f_splat((float)(bn_invstd[0][t5]),rv_vl34);
fv rv_v39=f_mul(rv_v37,rv_v38,rv_vl34);
f_store(&Xnorm[0][t5][2 * t4][t9],4,rv_v39,rv_vl34);
fv rv_v40=f_splat((float)(bn_gamma[t5]),rv_vl34);
fv rv_v41=f_mul(rv_v40,rv_v39,rv_vl34);
fv rv_v42=f_splat((float)(bn_beta[t5]),rv_vl34);
fv rv_v43=f_add(rv_v41,rv_v42,rv_vl34);
f_store(&Y[0][t5][2 * t4][t9],4,rv_v43,rv_vl34);
}
}
t9+=15;
}
Xnorm[0][t5][(2 * t4) + 1][0] = (R[0][t5][18 * ((2 * t4) + 1)] - bn_mean[t5]) * bn_invstd[0][t5];
Y[0][t5][(2 * t4) + 1][0] = (bn_gamma[t5] * Xnorm[0][t5][(2 * t4) + 1][0]) + bn_beta[t5];
{
t9 = 1;
{
size_t rv_vl44=15;
{
fv rv_v45=f_load(&R[0][t5][(18 * ((2 * t4) + 1)) + t9],4,rv_vl44);
fv rv_v46=f_splat((float)(bn_mean[t5]),rv_vl44);
fv rv_v47=f_sub(rv_v45,rv_v46,rv_vl44);
fv rv_v48=f_splat((float)(bn_invstd[0][t5]),rv_vl44);
fv rv_v49=f_mul(rv_v47,rv_v48,rv_vl44);
f_store(&Xnorm[0][t5][(2 * t4) + 1][t9],4,rv_v49,rv_vl44);
fv rv_v50=f_splat((float)(bn_gamma[t5]),rv_vl44);
fv rv_v51=f_mul(rv_v50,rv_v49,rv_vl44);
fv rv_v52=f_splat((float)(bn_beta[t5]),rv_vl44);
fv rv_v53=f_add(rv_v51,rv_v52,rv_vl44);
f_store(&Y[0][t5][(2 * t4) + 1][t9],4,rv_v53,rv_vl44);
}
{int rv_saved54=t9;t9+=(t9%2==0);
size_t rv_vl55=8;
{
fv rv_v56=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl55);
fv rv_v57=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl55);
mv rv_v58=f_ge(rv_v56,rv_v57,rv_vl55);
fv rv_v59=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl55);
mv rv_v60=f_ge(rv_v56,rv_v59,rv_vl55);
mv rv_v61=m_and(rv_v58,rv_v60,rv_vl55);
fv rv_v62=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl55);
mv rv_v63=f_ge(rv_v56,rv_v62,rv_vl55);
mv rv_v64=m_and(rv_v61,rv_v63,rv_vl55);
iv rv_v65=i_splat((int32_t)(0),rv_vl55);
mv rv_v66=f_ge(rv_v57,rv_v59,rv_vl55);
mv rv_v67=f_ge(rv_v57,rv_v62,rv_vl55);
mv rv_v68=m_and(rv_v66,rv_v67,rv_vl55);
iv rv_v69=i_splat((int32_t)(2),rv_vl55);
mv rv_v70=f_ge(rv_v59,rv_v62,rv_vl55);
iv rv_v71=i_splat((int32_t)(1),rv_vl55);
iv rv_v72=i_splat((int32_t)(3),rv_vl55);
iv rv_v73=i_sel(rv_v72,rv_v71,rv_v70,rv_vl55);
iv rv_v74=i_sel(rv_v73,rv_v69,rv_v68,rv_vl55);
iv rv_v75=i_sel(rv_v74,rv_v65,rv_v64,rv_vl55);
i_store(&PoolIdx[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v75,rv_vl55);
}
t9=rv_saved54;}
{int rv_saved76=t9;t9+=(t9%2==0);
size_t rv_vl77=8;
{
fv rv_v78=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl77);
fv rv_v79=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl77);
mv rv_v80=f_ge(rv_v78,rv_v79,rv_vl77);
fv rv_v81=f_sel(rv_v79,rv_v78,rv_v80,rv_vl77);
fv rv_v82=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl77);
fv rv_v83=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl77);
mv rv_v84=f_ge(rv_v82,rv_v83,rv_vl77);
fv rv_v85=f_sel(rv_v83,rv_v82,rv_v84,rv_vl77);
mv rv_v86=f_ge(rv_v81,rv_v85,rv_vl77);
fv rv_v87=f_sel(rv_v85,rv_v81,rv_v86,rv_vl77);
f_store(&P[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v87,rv_vl77);
}
t9=rv_saved76;}
}
t9+=15;
}
}
}
if(t4 == 0){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
Xnorm[0][t5][1][0] = (R[0][t5][18 * 1] - bn_mean[t5]) * bn_invstd[0][t5];
Y[0][t5][1][0] = (bn_gamma[t5] * Xnorm[0][t5][1][0]) + bn_beta[t5];
{
t9 = 1;
{
size_t rv_vl88=15;
{
fv rv_v89=f_load(&R[0][t5][(18 * 1) + t9],4,rv_vl88);
fv rv_v90=f_splat((float)(bn_mean[t5]),rv_vl88);
fv rv_v91=f_sub(rv_v89,rv_v90,rv_vl88);
fv rv_v92=f_splat((float)(bn_invstd[0][t5]),rv_vl88);
fv rv_v93=f_mul(rv_v91,rv_v92,rv_vl88);
f_store(&Xnorm[0][t5][1][t9],4,rv_v93,rv_vl88);
fv rv_v94=f_splat((float)(bn_gamma[t5]),rv_vl88);
fv rv_v95=f_mul(rv_v94,rv_v93,rv_vl88);
fv rv_v96=f_splat((float)(bn_beta[t5]),rv_vl88);
fv rv_v97=f_add(rv_v95,rv_v96,rv_vl88);
f_store(&Y[0][t5][1][t9],4,rv_v97,rv_vl88);
}
{int rv_saved98=t9;t9+=(t9%2==0);
size_t rv_vl99=8;
{
fv rv_v100=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl99);
fv rv_v101=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl99);
mv rv_v102=f_ge(rv_v100,rv_v101,rv_vl99);
fv rv_v103=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl99);
mv rv_v104=f_ge(rv_v100,rv_v103,rv_vl99);
mv rv_v105=m_and(rv_v102,rv_v104,rv_vl99);
fv rv_v106=f_load(&Y[0][t5][1][t9],8,rv_vl99);
mv rv_v107=f_ge(rv_v100,rv_v106,rv_vl99);
mv rv_v108=m_and(rv_v105,rv_v107,rv_vl99);
iv rv_v109=i_splat((int32_t)(0),rv_vl99);
mv rv_v110=f_ge(rv_v101,rv_v103,rv_vl99);
mv rv_v111=f_ge(rv_v101,rv_v106,rv_vl99);
mv rv_v112=m_and(rv_v110,rv_v111,rv_vl99);
iv rv_v113=i_splat((int32_t)(2),rv_vl99);
mv rv_v114=f_ge(rv_v103,rv_v106,rv_vl99);
iv rv_v115=i_splat((int32_t)(1),rv_vl99);
iv rv_v116=i_splat((int32_t)(3),rv_vl99);
iv rv_v117=i_sel(rv_v116,rv_v115,rv_v114,rv_vl99);
iv rv_v118=i_sel(rv_v117,rv_v113,rv_v112,rv_vl99);
iv rv_v119=i_sel(rv_v118,rv_v109,rv_v108,rv_vl99);
i_store(&PoolIdx[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v119,rv_vl99);
}
t9=rv_saved98;}
{int rv_saved120=t9;t9+=(t9%2==0);
size_t rv_vl121=8;
{
fv rv_v122=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl121);
fv rv_v123=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl121);
mv rv_v124=f_ge(rv_v122,rv_v123,rv_vl121);
fv rv_v125=f_sel(rv_v123,rv_v122,rv_v124,rv_vl121);
fv rv_v126=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl121);
fv rv_v127=f_load(&Y[0][t5][1][t9],8,rv_vl121);
mv rv_v128=f_ge(rv_v126,rv_v127,rv_vl121);
fv rv_v129=f_sel(rv_v127,rv_v126,rv_v128,rv_vl121);
mv rv_v130=f_ge(rv_v125,rv_v129,rv_vl121);
fv rv_v131=f_sel(rv_v129,rv_v125,rv_v130,rv_vl121);
f_store(&P[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v131,rv_vl121);
}
t9=rv_saved120;}
}
t9+=15;
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl132=16;
{
fv rv_v133=f_splat((float)(1.0f - 0.1f),rv_vl132);
fv rv_v134=f_load(&bn_running_var[t5],4,rv_vl132);
fv rv_v135=f_mul(rv_v133,rv_v134,rv_vl132);
fv rv_v136=f_splat((float)(0.1f),rv_vl132);
fv rv_v137=f_load(&bn_var[t5],4,rv_vl132);
fv rv_v138=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl132);
fv rv_v139=f_mul(rv_v137,rv_v138,rv_vl132);
fv rv_v140=f_mul(rv_v136,rv_v139,rv_vl132);
fv rv_v141=f_add(rv_v135,rv_v140,rv_vl132);
f_store(&bn_running_var[t5],4,rv_v141,rv_vl132);
}
}
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = bn_invstd[0][t5];
{
t9 = 0;
{
size_t rv_vl142=16;
{
fv rv_v143=f_load(&R[t7 - 62][t5][t9],4,rv_vl142);
fv rv_v144=f_splat((float)(bn_mean[t5]),rv_vl142);
fv rv_v145=f_sub(rv_v143,rv_v144,rv_vl142);
fv rv_v146=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl142);
fv rv_v147=f_mul(rv_v145,rv_v146,rv_vl142);
f_store(&Xnorm[t7 - 62][t5][0][t9],4,rv_v147,rv_vl142);
fv rv_v148=f_splat((float)(bn_gamma[t5]),rv_vl142);
fv rv_v149=f_mul(rv_v148,rv_v147,rv_vl142);
fv rv_v150=f_splat((float)(bn_beta[t5]),rv_vl142);
fv rv_v151=f_add(rv_v149,rv_v150,rv_vl142);
f_store(&Y[t7 - 62][t5][0][t9],4,rv_v151,rv_vl142);
}
}
t9+=16;
}
for(t9 = 1;t9 <= 15;t9++){
Xnorm[t7 - 62][t5][t9][0] = (R[t7 - 62][t5][18 * t9] - bn_mean[t5]) * bn_invstd[t7 - 62][t5];
Y[t7 - 62][t5][t9][0] = (bn_gamma[t5] * Xnorm[t7 - 62][t5][t9][0]) + bn_beta[t5];
{
t11 = 1;
{
size_t rv_vl152=15;
{
fv rv_v153=f_load(&R[t7 - 62][t5][(18 * t9) + t11],4,rv_vl152);
fv rv_v154=f_splat((float)(bn_mean[t5]),rv_vl152);
fv rv_v155=f_sub(rv_v153,rv_v154,rv_vl152);
fv rv_v156=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl152);
fv rv_v157=f_mul(rv_v155,rv_v156,rv_vl152);
f_store(&Xnorm[t7 - 62][t5][t9][t11],4,rv_v157,rv_vl152);
fv rv_v158=f_splat((float)(bn_gamma[t5]),rv_vl152);
fv rv_v159=f_mul(rv_v158,rv_v157,rv_vl152);
fv rv_v160=f_splat((float)(bn_beta[t5]),rv_vl152);
fv rv_v161=f_add(rv_v159,rv_v160,rv_vl152);
f_store(&Y[t7 - 62][t5][t9][t11],4,rv_v161,rv_vl152);
}
if(((t9 + 1) % 2) == 0){{int rv_saved162=t11;t11+=(t11%2==0);
size_t rv_vl163=8;
{
fv rv_v164=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl163);
fv rv_v165=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl163);
mv rv_v166=f_ge(rv_v164,rv_v165,rv_vl163);
fv rv_v167=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl163);
mv rv_v168=f_ge(rv_v164,rv_v167,rv_vl163);
mv rv_v169=m_and(rv_v166,rv_v168,rv_vl163);
fv rv_v170=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl163);
mv rv_v171=f_ge(rv_v164,rv_v170,rv_vl163);
mv rv_v172=m_and(rv_v169,rv_v171,rv_vl163);
iv rv_v173=i_splat((int32_t)(0),rv_vl163);
mv rv_v174=f_ge(rv_v165,rv_v167,rv_vl163);
mv rv_v175=f_ge(rv_v165,rv_v170,rv_vl163);
mv rv_v176=m_and(rv_v174,rv_v175,rv_vl163);
iv rv_v177=i_splat((int32_t)(2),rv_vl163);
mv rv_v178=f_ge(rv_v167,rv_v170,rv_vl163);
iv rv_v179=i_splat((int32_t)(1),rv_vl163);
iv rv_v180=i_splat((int32_t)(3),rv_vl163);
iv rv_v181=i_sel(rv_v180,rv_v179,rv_v178,rv_vl163);
iv rv_v182=i_sel(rv_v181,rv_v177,rv_v176,rv_vl163);
iv rv_v183=i_sel(rv_v182,rv_v173,rv_v172,rv_vl163);
i_store(&PoolIdx[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v183,rv_vl163);
}
t11=rv_saved162;}}
if(((t9 + 1) % 2) == 0){{int rv_saved184=t11;t11+=(t11%2==0);
size_t rv_vl185=8;
{
fv rv_v186=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl185);
fv rv_v187=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl185);
mv rv_v188=f_ge(rv_v186,rv_v187,rv_vl185);
fv rv_v189=f_sel(rv_v187,rv_v186,rv_v188,rv_vl185);
fv rv_v190=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl185);
fv rv_v191=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl185);
mv rv_v192=f_ge(rv_v190,rv_v191,rv_vl185);
fv rv_v193=f_sel(rv_v191,rv_v190,rv_v192,rv_vl185);
mv rv_v194=f_ge(rv_v189,rv_v193,rv_vl185);
fv rv_v195=f_sel(rv_v193,rv_v189,rv_v194,rv_vl185);
f_store(&P[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v195,rv_vl185);
}
t11=rv_saved184;}}
}
t11+=15;
}
}
}
}
}
}
}
}

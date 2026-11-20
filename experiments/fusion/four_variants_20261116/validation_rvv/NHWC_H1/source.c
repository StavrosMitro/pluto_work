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
while(t5<=((32 * t2) + 31)){
size_t rv_vl1=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v2=f_splat((float)(0.0f),rv_vl1);
f_store(&bn_sqsum[t5],4,rv_v2,rv_vl1);
}
t5+=(int)rv_vl1*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl3=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v4=f_load(&bias[t5],4,rv_vl3);
f_store(&O[0][0][0][t5],4,rv_v4,rv_vl3);
}
t5+=(int)rv_vl3*1;
}
}
for(t4 = 0;t4 <= 1;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(2, (2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(63)){
size_t rv_vl5=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v6=f_load(&I[0][0][t7][t9],4,rv_vl5);
fv rv_v7=f_load(&W[0][t7][t9][t5],256,rv_vl5);
fv rv_v8=f_mul(rv_v6,rv_v7,rv_vl5);
O[0][0][0][t5]=f_red(rv_v8,O[0][0][0][t5],rv_vl5);
}
t9+=(int)rv_vl5*1;
}
}
}
}
}
for(t4 = 1;t4 <= 2;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(4, (2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(63)){
size_t rv_vl9=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v10=f_load(&I[0][1][t7 - 2][t9],4,rv_vl9);
fv rv_v11=f_load(&W[1][t7 - 2][t9][t5],256,rv_vl9);
fv rv_v12=f_mul(rv_v10,rv_v11,rv_vl9);
O[0][0][0][t5]=f_red(rv_v12,O[0][0][0][t5],rv_vl9);
}
t9+=(int)rv_vl9*1;
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl13=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v14=f_splat((float)(0.0f),rv_vl13);
f_store(&bn_sum[t5],4,rv_v14,rv_vl13);
}
t5+=(int)rv_vl13*1;
}
}
for(t4 = 2;t4 <= 3;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(63)){
size_t rv_vl15=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v16=f_load(&I[0][2][t7 - 4][t9],4,rv_vl15);
fv rv_v17=f_load(&W[2][t7 - 4][t9][t5],256,rv_vl15);
fv rv_v18=f_mul(rv_v16,rv_v17,rv_vl15);
O[0][0][0][t5]=f_red(rv_v18,O[0][0][0][t5],rv_vl15);
}
t9+=(int)rv_vl15*1;
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl19=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v20=f_load(&O[0][0][0][t5],4,rv_vl19);
fv rv_v21=f_splat((float)(0.0f),rv_vl19);
mv rv_v22=f_gt(rv_v20,rv_v21,rv_vl19);
fv rv_v23=f_sel(rv_v21,rv_v20,rv_v22,rv_vl19);
f_store(&R[0][0][0][t5],4,rv_v23,rv_vl19);
}
t5+=(int)rv_vl19*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl24=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v25=f_load(&R[0][0][0][t5],4,rv_vl24);
fv rv_v26=f_load(&bn_sum[t5],4,rv_vl24);
fv rv_v27=f_add(rv_v26,rv_v25,rv_vl24);
f_store(&bn_sum[t5],4,rv_v27,rv_vl24);
}
t5+=(int)rv_vl24*1;
}
}
for(t4 = 0;t4 <= 7;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5] = bias[t5];
;
for(t9 = 0;t9 <= 2;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
{
t13 = 0;
while(t13<=(63)){
size_t rv_vl28=f_vl((size_t)(((63)-t13)/1+1));
{
fv rv_v29=f_load(&I[0][t9][(t7 - (2 * t9)) + t11][t13],4,rv_vl28);
fv rv_v30=f_load(&W[t9][((-2) * t9) + t11][t13][t5],256,rv_vl28);
fv rv_v31=f_mul(rv_v29,rv_v30,rv_vl28);
O[0][0][t7][t5]=f_red(rv_v31,O[0][0][t7][t5],rv_vl28);
}
t13+=(int)rv_vl28*1;
}
}
}
}
R[0][0][t7][t5] = (O[0][0][t7][t5] > 0.0f) ? (O[0][0][t7][t5]) : (0.0f);
;
bn_sum[t5] += R[0][0][t7][t5];
;
}
}
}
for(t4 = 0;t4 <= 7;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
;
for(t11 = 0;t11 <= 2;t11++){
for(t13 = 2 * t11;t13 <= ((2 * t11) + 2);t13++){
{
t15 = 0;
while(t15<=(63)){
size_t rv_vl32=f_vl((size_t)(((63)-t15)/1+1));
{
fv rv_v33=f_load(&I[0][t7 + t11][(t9 - (2 * t11)) + t13][t15],4,rv_vl32);
fv rv_v34=f_load(&W[t11][((-2) * t11) + t13][t15][t5],256,rv_vl32);
fv rv_v35=f_mul(rv_v33,rv_v34,rv_vl32);
O[0][t7][t9][t5]=f_red(rv_v35,O[0][t7][t9][t5],rv_vl32);
}
t15+=(int)rv_vl32*1;
}
}
}
}
R[0][t7][t9][t5] = (O[0][t7][t9][t5] > 0.0f) ? (O[0][t7][t9][t5]) : (0.0f);
;
bn_sum[t5] += R[0][t7][t9][t5];
;
}
}
}
}
for(t4 = 0;t4 <= 15;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
for(t11 = 0;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
;
for(t13 = 0;t13 <= 2;t13++){
for(t15 = 2 * t13;t15 <= ((2 * t13) + 2);t15++){
{
t17 = 0;
while(t17<=(63)){
size_t rv_vl36=f_vl((size_t)(((63)-t17)/1+1));
{
fv rv_v37=f_load(&I[t7][t9 + t13][(t11 - (2 * t13)) + t15][t17],4,rv_vl36);
fv rv_v38=f_load(&W[t13][((-2) * t13) + t15][t17][t5],256,rv_vl36);
fv rv_v39=f_mul(rv_v37,rv_v38,rv_vl36);
O[t7][t9][t11][t5]=f_red(rv_v39,O[t7][t9][t11][t5],rv_vl36);
}
t17+=(int)rv_vl36*1;
}
}
}
}
R[t7][t9][t11][t5] = (O[t7][t9][t11][t5] > 0.0f) ? (O[t7][t9][t11][t5]) : (0.0f);
;
bn_sum[t5] += R[t7][t9][t11][t5];
;
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl40=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v41=f_load(&bn_sum[t5],4,rv_vl40);
fv rv_v42=f_splat((float)(1.0f / 8192),rv_vl40);
fv rv_v43=f_mul(rv_v41,rv_v42,rv_vl40);
f_store(&bn_mean[t5],4,rv_v43,rv_vl40);
}
t5+=(int)rv_vl40*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl44=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v45=f_splat((float)(1.0f - 0.1f),rv_vl44);
fv rv_v46=f_load(&bn_running_mean[t5],4,rv_vl44);
fv rv_v47=f_mul(rv_v45,rv_v46,rv_vl44);
fv rv_v48=f_splat((float)(0.1f),rv_vl44);
fv rv_v49=f_load(&bn_mean[t5],4,rv_vl44);
fv rv_v50=f_mul(rv_v48,rv_v49,rv_vl44);
fv rv_v51=f_add(rv_v47,rv_v50,rv_vl44);
f_store(&bn_running_mean[t5],4,rv_v51,rv_vl44);
}
t5+=(int)rv_vl44*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
for(t9 = 15;t9 <= 30;t9++){
{
t11 = 15;
while(t11<=(30)){
size_t rv_vl52=f_vl((size_t)(((30)-t11)/1+1));
{
fv rv_v53=f_load(&R[t7 - 31][t9 - 15][t11 - 15][t5],256,rv_vl52);
fv rv_v54=f_splat((float)(bn_mean[t5]),rv_vl52);
fv rv_v55=f_sub(rv_v53,rv_v54,rv_vl52);
fv rv_v56=f_mul(rv_v55,rv_v55,rv_vl52);
bn_sqsum[t5]=f_red(rv_v56,bn_sqsum[t5],rv_vl52);
}
t11+=(int)rv_vl52*1;
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl57=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v58=f_load(&bn_sqsum[t5],4,rv_vl57);
fv rv_v59=f_splat((float)(1.0f / 8192),rv_vl57);
fv rv_v60=f_mul(rv_v58,rv_v59,rv_vl57);
f_store(&bn_var[t5],4,rv_v60,rv_vl57);
}
t5+=(int)rv_vl57*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl61=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v62=f_load(&R[0][0][0][t5],4,rv_vl61);
fv rv_v63=f_load(&bn_mean[t5],4,rv_vl61);
fv rv_v64=f_sub(rv_v62,rv_v63,rv_vl61);
fv rv_v65=f_load(&bn_invstd[0][t5],4,rv_vl61);
fv rv_v66=f_mul(rv_v64,rv_v65,rv_vl61);
f_store(&Xnorm[0][0][0][t5],4,rv_v66,rv_vl61);
}
t5+=(int)rv_vl61*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl67=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v68=f_load(&bn_gamma[t5],4,rv_vl67);
fv rv_v69=f_load(&Xnorm[0][0][0][t5],4,rv_vl67);
fv rv_v70=f_mul(rv_v68,rv_v69,rv_vl67);
fv rv_v71=f_load(&bn_beta[t5],4,rv_vl67);
fv rv_v72=f_add(rv_v70,rv_v71,rv_vl67);
f_store(&Y[0][0][0][t5],4,rv_v72,rv_vl67);
}
t5+=(int)rv_vl67*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl73=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v74=f_splat((float)(1.0f - 0.1f),rv_vl73);
fv rv_v75=f_load(&bn_running_var[t5],4,rv_vl73);
fv rv_v76=f_mul(rv_v74,rv_v75,rv_vl73);
fv rv_v77=f_splat((float)(0.1f),rv_vl73);
fv rv_v78=f_load(&bn_var[t5],4,rv_vl73);
fv rv_v79=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl73);
fv rv_v80=f_mul(rv_v78,rv_v79,rv_vl73);
fv rv_v81=f_mul(rv_v77,rv_v80,rv_vl73);
fv rv_v82=f_add(rv_v76,rv_v81,rv_vl73);
f_store(&bn_running_var[t5],4,rv_v82,rv_vl73);
}
t5+=(int)rv_vl73*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl83=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v84=f_load(&R[0][0][t7 - 30][t5],256,rv_vl83);
fv rv_v85=f_splat((float)(bn_mean[t5]),rv_vl83);
fv rv_v86=f_sub(rv_v84,rv_v85,rv_vl83);
fv rv_v87=f_splat((float)(bn_invstd[0][t5]),rv_vl83);
fv rv_v88=f_mul(rv_v86,rv_v87,rv_vl83);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v88,rv_vl83);
fv rv_v89=f_splat((float)(bn_gamma[t5]),rv_vl83);
fv rv_v90=f_mul(rv_v89,rv_v88,rv_vl83);
fv rv_v91=f_splat((float)(bn_beta[t5]),rv_vl83);
fv rv_v92=f_add(rv_v90,rv_v91,rv_vl83);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v92,rv_vl83);
}
t7+=(int)rv_vl83*1;
}
}
}
}
for(t4 = 15;t4 <= 18;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
{
t9 = 30;
while(t9<=(45)){
size_t rv_vl93=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v94=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl93);
fv rv_v95=f_splat((float)(bn_mean[t5]),rv_vl93);
fv rv_v96=f_sub(rv_v94,rv_v95,rv_vl93);
fv rv_v97=f_splat((float)(bn_invstd[0][t5]),rv_vl93);
fv rv_v98=f_mul(rv_v96,rv_v97,rv_vl93);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v98,rv_vl93);
fv rv_v99=f_splat((float)(bn_gamma[t5]),rv_vl93);
fv rv_v100=f_mul(rv_v99,rv_v98,rv_vl93);
fv rv_v101=f_splat((float)(bn_beta[t5]),rv_vl93);
fv rv_v102=f_add(rv_v100,rv_v101,rv_vl93);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v102,rv_vl93);
}
t9+=(int)rv_vl93*1;
}
}
}
}
}
for(t4 = 19;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 30;
while(t9<=(37)){
size_t rv_vl103=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v104=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl103);
fv rv_v105=f_splat((float)(bn_mean[t5]),rv_vl103);
fv rv_v106=f_sub(rv_v104,rv_v105,rv_vl103);
fv rv_v107=f_splat((float)(bn_invstd[0][t5]),rv_vl103);
fv rv_v108=f_mul(rv_v106,rv_v107,rv_vl103);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v108,rv_vl103);
fv rv_v109=f_splat((float)(bn_gamma[t5]),rv_vl103);
fv rv_v110=f_mul(rv_v109,rv_v108,rv_vl103);
fv rv_v111=f_splat((float)(bn_beta[t5]),rv_vl103);
fv rv_v112=f_add(rv_v110,rv_v111,rv_vl103);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v112,rv_vl103);
}
t9+=(int)rv_vl103*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl113=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v114=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl113);
fv rv_v115=f_splat((float)(bn_mean[t5]),rv_vl113);
fv rv_v116=f_sub(rv_v114,rv_v115,rv_vl113);
fv rv_v117=f_splat((float)(bn_invstd[0][t5]),rv_vl113);
fv rv_v118=f_mul(rv_v116,rv_v117,rv_vl113);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v118,rv_vl113);
fv rv_v119=f_splat((float)(bn_gamma[t5]),rv_vl113);
fv rv_v120=f_mul(rv_v119,rv_v118,rv_vl113);
fv rv_v121=f_splat((float)(bn_beta[t5]),rv_vl113);
fv rv_v122=f_add(rv_v120,rv_v121,rv_vl113);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v122,rv_vl113);
fv rv_v123=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl113);
fv rv_v124=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl113);
mv rv_v125=f_ge(rv_v123,rv_v124,rv_vl113);
fv rv_v126=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl113);
mv rv_v127=f_ge(rv_v123,rv_v126,rv_vl113);
mv rv_v128=m_and(rv_v125,rv_v127,rv_vl113);
fv rv_v129=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl113);
mv rv_v130=f_ge(rv_v123,rv_v129,rv_vl113);
mv rv_v131=m_and(rv_v128,rv_v130,rv_vl113);
iv rv_v132=i_splat((int32_t)(0),rv_vl113);
mv rv_v133=f_ge(rv_v124,rv_v126,rv_vl113);
mv rv_v134=f_ge(rv_v124,rv_v129,rv_vl113);
mv rv_v135=m_and(rv_v133,rv_v134,rv_vl113);
iv rv_v136=i_splat((int32_t)(2),rv_vl113);
mv rv_v137=f_ge(rv_v126,rv_v129,rv_vl113);
iv rv_v138=i_splat((int32_t)(1),rv_vl113);
iv rv_v139=i_splat((int32_t)(3),rv_vl113);
iv rv_v140=i_sel(rv_v139,rv_v138,rv_v137,rv_vl113);
iv rv_v141=i_sel(rv_v140,rv_v136,rv_v135,rv_vl113);
iv rv_v142=i_sel(rv_v141,rv_v132,rv_v131,rv_vl113);
i_store(&PoolIdx[0][t7 - 38][t9 - 38][t5],256,rv_v142,rv_vl113);
fv rv_v143=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl113);
fv rv_v144=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl113);
mv rv_v145=f_ge(rv_v143,rv_v144,rv_vl113);
fv rv_v146=f_sel(rv_v144,rv_v143,rv_v145,rv_vl113);
fv rv_v147=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl113);
fv rv_v148=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl113);
mv rv_v149=f_ge(rv_v147,rv_v148,rv_vl113);
fv rv_v150=f_sel(rv_v148,rv_v147,rv_v149,rv_vl113);
mv rv_v151=f_ge(rv_v146,rv_v150,rv_vl113);
fv rv_v152=f_sel(rv_v150,rv_v146,rv_v151,rv_vl113);
f_store(&P[0][t7 - 38][t9 - 38][t5],256,rv_v152,rv_vl113);
}
t9+=(int)rv_vl113*1;
}
}
}
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
;
for(t9 = 30;t9 <= 37;t9++){
{
t11 = 30;
while(t11<=(45)){
size_t rv_vl153=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v154=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl153);
fv rv_v155=f_splat((float)(bn_mean[t5]),rv_vl153);
fv rv_v156=f_sub(rv_v154,rv_v155,rv_vl153);
fv rv_v157=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl153);
fv rv_v158=f_mul(rv_v156,rv_v157,rv_vl153);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v158,rv_vl153);
fv rv_v159=f_splat((float)(bn_gamma[t5]),rv_vl153);
fv rv_v160=f_mul(rv_v159,rv_v158,rv_vl153);
fv rv_v161=f_splat((float)(bn_beta[t5]),rv_vl153);
fv rv_v162=f_add(rv_v160,rv_v161,rv_vl153);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v162,rv_vl153);
}
t11+=(int)rv_vl153*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl163=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v164=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl163);
fv rv_v165=f_splat((float)(bn_mean[t5]),rv_vl163);
fv rv_v166=f_sub(rv_v164,rv_v165,rv_vl163);
fv rv_v167=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl163);
fv rv_v168=f_mul(rv_v166,rv_v167,rv_vl163);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v168,rv_vl163);
fv rv_v169=f_splat((float)(bn_gamma[t5]),rv_vl163);
fv rv_v170=f_mul(rv_v169,rv_v168,rv_vl163);
fv rv_v171=f_splat((float)(bn_beta[t5]),rv_vl163);
fv rv_v172=f_add(rv_v170,rv_v171,rv_vl163);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v172,rv_vl163);
}
t11+=(int)rv_vl163*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl173=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v174=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl173);
fv rv_v175=f_splat((float)(bn_mean[t5]),rv_vl173);
fv rv_v176=f_sub(rv_v174,rv_v175,rv_vl173);
fv rv_v177=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl173);
fv rv_v178=f_mul(rv_v176,rv_v177,rv_vl173);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v178,rv_vl173);
fv rv_v179=f_splat((float)(bn_gamma[t5]),rv_vl173);
fv rv_v180=f_mul(rv_v179,rv_v178,rv_vl173);
fv rv_v181=f_splat((float)(bn_beta[t5]),rv_vl173);
fv rv_v182=f_add(rv_v180,rv_v181,rv_vl173);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v182,rv_vl173);
fv rv_v183=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl173);
fv rv_v184=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl173);
mv rv_v185=f_ge(rv_v183,rv_v184,rv_vl173);
fv rv_v186=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl173);
mv rv_v187=f_ge(rv_v183,rv_v186,rv_vl173);
mv rv_v188=m_and(rv_v185,rv_v187,rv_vl173);
fv rv_v189=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl173);
mv rv_v190=f_ge(rv_v183,rv_v189,rv_vl173);
mv rv_v191=m_and(rv_v188,rv_v190,rv_vl173);
iv rv_v192=i_splat((int32_t)(0),rv_vl173);
mv rv_v193=f_ge(rv_v184,rv_v186,rv_vl173);
mv rv_v194=f_ge(rv_v184,rv_v189,rv_vl173);
mv rv_v195=m_and(rv_v193,rv_v194,rv_vl173);
iv rv_v196=i_splat((int32_t)(2),rv_vl173);
mv rv_v197=f_ge(rv_v186,rv_v189,rv_vl173);
iv rv_v198=i_splat((int32_t)(1),rv_vl173);
iv rv_v199=i_splat((int32_t)(3),rv_vl173);
iv rv_v200=i_sel(rv_v199,rv_v198,rv_v197,rv_vl173);
iv rv_v201=i_sel(rv_v200,rv_v196,rv_v195,rv_vl173);
iv rv_v202=i_sel(rv_v201,rv_v192,rv_v191,rv_vl173);
i_store(&PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v202,rv_vl173);
fv rv_v203=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl173);
fv rv_v204=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl173);
mv rv_v205=f_ge(rv_v203,rv_v204,rv_vl173);
fv rv_v206=f_sel(rv_v204,rv_v203,rv_v205,rv_vl173);
fv rv_v207=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl173);
fv rv_v208=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl173);
mv rv_v209=f_ge(rv_v207,rv_v208,rv_vl173);
fv rv_v210=f_sel(rv_v208,rv_v207,rv_v209,rv_vl173);
mv rv_v211=f_ge(rv_v206,rv_v210,rv_vl173);
fv rv_v212=f_sel(rv_v210,rv_v206,rv_v211,rv_vl173);
f_store(&P[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v212,rv_vl173);
}
t11+=(int)rv_vl173*1;
}
}
}
}
}
}
}
}
}

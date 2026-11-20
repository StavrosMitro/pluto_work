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
{
t19 = 0;
while(t19<=(63)){
size_t rv_vl1=f_vl((size_t)(((63)-t19)/1+1));
{
fv rv_v2=f_load(&bias[t19],4,rv_vl1);
f_store(&O[t13][t15][t17][t19],4,rv_v2,rv_vl1);
}
t19+=(int)rv_vl1*1;
}
}
}
}
}
for(t13 = 4 * t2;t13 <= ((4 * t2) + 3);t13++){
for(t15 = 0;t15 <= 15;t15++){
for(t17 = 0;t17 <= 15;t17++){
{
for(t19 = 0;t19 <= (63 - 3);t19 += 4){
for(t21 = 0;t21 <= 2;t21++){
for(t23 = 2 * t21;t23 <= ((2 * t21) + 2);t23++){
{
t25 = 0;
while(t25<=(63)){
size_t rv_vl3=f_vl((size_t)(((63)-t25)/1+1));
{
fv rv_v4=f_load(&I[t13][t15 + t21][(t17 - (2 * t21)) + t23][t25],4,rv_vl3);
fv rv_v5=f_load(&W[t21][((-2) * t21) + t23][t25][t19],256,rv_vl3);
fv rv_v6=f_mul(rv_v4,rv_v5,rv_vl3);
O[t13][t15][t17][t19]=f_red(rv_v6,O[t13][t15][t17][t19],rv_vl3);
fv rv_v7=f_load(&I[t13][t15 + t21][(t17 - (2 * t21)) + t23][t25],4,rv_vl3);
fv rv_v8=f_load(&W[t21][((-2) * t21) + t23][t25][t19 + 1],256,rv_vl3);
fv rv_v9=f_mul(rv_v7,rv_v8,rv_vl3);
O[t13][t15][t17][t19 + 1]=f_red(rv_v9,O[t13][t15][t17][t19 + 1],rv_vl3);
fv rv_v10=f_load(&I[t13][t15 + t21][(t17 - (2 * t21)) + t23][t25],4,rv_vl3);
fv rv_v11=f_load(&W[t21][((-2) * t21) + t23][t25][t19 + 2],256,rv_vl3);
fv rv_v12=f_mul(rv_v10,rv_v11,rv_vl3);
O[t13][t15][t17][t19 + 2]=f_red(rv_v12,O[t13][t15][t17][t19 + 2],rv_vl3);
fv rv_v13=f_load(&I[t13][t15 + t21][(t17 - (2 * t21)) + t23][t25],4,rv_vl3);
fv rv_v14=f_load(&W[t21][((-2) * t21) + t23][t25][t19 + 3],256,rv_vl3);
fv rv_v15=f_mul(rv_v13,rv_v14,rv_vl3);
O[t13][t15][t17][t19 + 3]=f_red(rv_v15,O[t13][t15][t17][t19 + 3],rv_vl3);
}
t25+=(int)rv_vl3*1;
}
}
}
}
}
for(t19 = t19;t19 <= 63;t19++){
for(t21 = 0;t21 <= 2;t21++){
for(t23 = 2 * t21;t23 <= ((2 * t21) + 2);t23++){
{
t25 = 0;
while(t25<=(63)){
size_t rv_vl16=f_vl((size_t)(((63)-t25)/1+1));
{
fv rv_v17=f_load(&I[t13][t15 + t21][(t17 - (2 * t21)) + t23][t25],4,rv_vl16);
fv rv_v18=f_load(&W[t21][((-2) * t21) + t23][t25][t19],256,rv_vl16);
fv rv_v19=f_mul(rv_v17,rv_v18,rv_vl16);
O[t13][t15][t17][t19]=f_red(rv_v19,O[t13][t15][t17][t19],rv_vl16);
}
t25+=(int)rv_vl16*1;
}
}
}
}
}
}
}
}
}
for(t13 = 4 * t2;t13 <= ((4 * t2) + 3);t13++){
for(t15 = 0;t15 <= 15;t15++){
for(t17 = 0;t17 <= 15;t17++){
{
t19 = 0;
while(t19<=(63)){
size_t rv_vl20=f_vl((size_t)(((63)-t19)/1+1));
{
fv rv_v21=f_load(&O[t13][t15][t17][t19],4,rv_vl20);
fv rv_v22=f_splat((float)(0.0f),rv_vl20);
mv rv_v23=f_gt(rv_v21,rv_v22,rv_vl20);
fv rv_v24=f_sel(rv_v22,rv_v21,rv_v23,rv_vl20);
f_store(&R[t13][t15][t17][t19],4,rv_v24,rv_vl20);
}
t19+=(int)rv_vl20*1;
}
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
while(t5<=((4 * t2) + 3)){
size_t rv_vl25=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v26=f_splat((float)(0.0f),rv_vl25);
f_store(&bn_sqsum[t5],4,rv_v26,rv_vl25);
}
t5+=(int)rv_vl25*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl27=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v28=f_splat((float)(0.0f),rv_vl27);
f_store(&bn_sum[t5],4,rv_v28,rv_vl27);
}
t5+=(int)rv_vl27*1;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl29=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v30=f_load(&R[t7][t9][t11][t5],256,rv_vl29);
bn_sum[t5]=f_red(rv_v30,bn_sum[t5],rv_vl29);
}
t11+=(int)rv_vl29*1;
}
}
}
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl31=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v32=f_load(&bn_sum[t5],4,rv_vl31);
fv rv_v33=f_splat((float)(1.0f / 8192),rv_vl31);
fv rv_v34=f_mul(rv_v32,rv_v33,rv_vl31);
f_store(&bn_mean[t5],4,rv_v34,rv_vl31);
}
t5+=(int)rv_vl31*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl35=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v36=f_splat((float)(1.0f - 0.1f),rv_vl35);
fv rv_v37=f_load(&bn_running_mean[t5],4,rv_vl35);
fv rv_v38=f_mul(rv_v36,rv_v37,rv_vl35);
fv rv_v39=f_splat((float)(0.1f),rv_vl35);
fv rv_v40=f_load(&bn_mean[t5],4,rv_vl35);
fv rv_v41=f_mul(rv_v39,rv_v40,rv_vl35);
fv rv_v42=f_add(rv_v38,rv_v41,rv_vl35);
f_store(&bn_running_mean[t5],4,rv_v42,rv_vl35);
}
t5+=(int)rv_vl35*1;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
{
t11 = 15;
while(t11<=(30)){
size_t rv_vl43=f_vl((size_t)(((30)-t11)/1+1));
{
fv rv_v44=f_load(&R[t7 - 31][t9 - 15][t11 - 15][t5],256,rv_vl43);
fv rv_v45=f_splat((float)(bn_mean[t5]),rv_vl43);
fv rv_v46=f_sub(rv_v44,rv_v45,rv_vl43);
fv rv_v47=f_mul(rv_v46,rv_v46,rv_vl43);
bn_sqsum[t5]=f_red(rv_v47,bn_sqsum[t5],rv_vl43);
}
t11+=(int)rv_vl43*1;
}
}
}
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl48=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v49=f_load(&bn_sqsum[t5],4,rv_vl48);
fv rv_v50=f_splat((float)(1.0f / 8192),rv_vl48);
fv rv_v51=f_mul(rv_v49,rv_v50,rv_vl48);
f_store(&bn_var[t5],4,rv_v51,rv_vl48);
}
t5+=(int)rv_vl48*1;
}
}
for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl52=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v53=f_load(&R[0][0][0][t5],4,rv_vl52);
fv rv_v54=f_load(&bn_mean[t5],4,rv_vl52);
fv rv_v55=f_sub(rv_v53,rv_v54,rv_vl52);
fv rv_v56=f_load(&bn_invstd[0][t5],4,rv_vl52);
fv rv_v57=f_mul(rv_v55,rv_v56,rv_vl52);
f_store(&Xnorm[0][0][0][t5],4,rv_v57,rv_vl52);
}
t5+=(int)rv_vl52*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl58=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v59=f_load(&bn_gamma[t5],4,rv_vl58);
fv rv_v60=f_load(&Xnorm[0][0][0][t5],4,rv_vl58);
fv rv_v61=f_mul(rv_v59,rv_v60,rv_vl58);
fv rv_v62=f_load(&bn_beta[t5],4,rv_vl58);
fv rv_v63=f_add(rv_v61,rv_v62,rv_vl58);
f_store(&Y[0][0][0][t5],4,rv_v63,rv_vl58);
}
t5+=(int)rv_vl58*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl64=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v65=f_splat((float)(1.0f - 0.1f),rv_vl64);
fv rv_v66=f_load(&bn_running_var[t5],4,rv_vl64);
fv rv_v67=f_mul(rv_v65,rv_v66,rv_vl64);
fv rv_v68=f_splat((float)(0.1f),rv_vl64);
fv rv_v69=f_load(&bn_var[t5],4,rv_vl64);
fv rv_v70=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl64);
fv rv_v71=f_mul(rv_v69,rv_v70,rv_vl64);
fv rv_v72=f_mul(rv_v68,rv_v71,rv_vl64);
fv rv_v73=f_add(rv_v67,rv_v72,rv_vl64);
f_store(&bn_running_var[t5],4,rv_v73,rv_vl64);
}
t5+=(int)rv_vl64*1;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
{
t7 = 31;
while(t7<=(45)){
size_t rv_vl74=f_vl((size_t)(((45)-t7)/1+1));
{
fv rv_v75=f_load(&R[0][0][t7 - 30][t5],256,rv_vl74);
fv rv_v76=f_splat((float)(bn_mean[t5]),rv_vl74);
fv rv_v77=f_sub(rv_v75,rv_v76,rv_vl74);
fv rv_v78=f_splat((float)(bn_invstd[0][t5]),rv_vl74);
fv rv_v79=f_mul(rv_v77,rv_v78,rv_vl74);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v79,rv_vl74);
fv rv_v80=f_splat((float)(bn_gamma[t5]),rv_vl74);
fv rv_v81=f_mul(rv_v80,rv_v79,rv_vl74);
fv rv_v82=f_splat((float)(bn_beta[t5]),rv_vl74);
fv rv_v83=f_add(rv_v81,rv_v82,rv_vl74);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v83,rv_vl74);
}
t7+=(int)rv_vl74*1;
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 37;t7++){
{
t9 = 30;
while(t9<=(45)){
size_t rv_vl84=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v85=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl84);
fv rv_v86=f_splat((float)(bn_mean[t5]),rv_vl84);
fv rv_v87=f_sub(rv_v85,rv_v86,rv_vl84);
fv rv_v88=f_splat((float)(bn_invstd[0][t5]),rv_vl84);
fv rv_v89=f_mul(rv_v87,rv_v88,rv_vl84);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v89,rv_vl84);
fv rv_v90=f_splat((float)(bn_gamma[t5]),rv_vl84);
fv rv_v91=f_mul(rv_v90,rv_v89,rv_vl84);
fv rv_v92=f_splat((float)(bn_beta[t5]),rv_vl84);
fv rv_v93=f_add(rv_v91,rv_v92,rv_vl84);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v93,rv_vl84);
}
t9+=(int)rv_vl84*1;
}
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 38;t7 <= 45;t7++){
{
t9 = 30;
while(t9<=(37)){
size_t rv_vl94=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v95=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl94);
fv rv_v96=f_splat((float)(bn_mean[t5]),rv_vl94);
fv rv_v97=f_sub(rv_v95,rv_v96,rv_vl94);
fv rv_v98=f_splat((float)(bn_invstd[0][t5]),rv_vl94);
fv rv_v99=f_mul(rv_v97,rv_v98,rv_vl94);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v99,rv_vl94);
fv rv_v100=f_splat((float)(bn_gamma[t5]),rv_vl94);
fv rv_v101=f_mul(rv_v100,rv_v99,rv_vl94);
fv rv_v102=f_splat((float)(bn_beta[t5]),rv_vl94);
fv rv_v103=f_add(rv_v101,rv_v102,rv_vl94);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v103,rv_vl94);
}
t9+=(int)rv_vl94*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl104=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v105=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl104);
fv rv_v106=f_splat((float)(bn_mean[t5]),rv_vl104);
fv rv_v107=f_sub(rv_v105,rv_v106,rv_vl104);
fv rv_v108=f_splat((float)(bn_invstd[0][t5]),rv_vl104);
fv rv_v109=f_mul(rv_v107,rv_v108,rv_vl104);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v109,rv_vl104);
fv rv_v110=f_splat((float)(bn_gamma[t5]),rv_vl104);
fv rv_v111=f_mul(rv_v110,rv_v109,rv_vl104);
fv rv_v112=f_splat((float)(bn_beta[t5]),rv_vl104);
fv rv_v113=f_add(rv_v111,rv_v112,rv_vl104);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v113,rv_vl104);
fv rv_v114=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl104);
fv rv_v115=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl104);
mv rv_v116=f_ge(rv_v114,rv_v115,rv_vl104);
fv rv_v117=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl104);
mv rv_v118=f_ge(rv_v114,rv_v117,rv_vl104);
mv rv_v119=m_and(rv_v116,rv_v118,rv_vl104);
fv rv_v120=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl104);
mv rv_v121=f_ge(rv_v114,rv_v120,rv_vl104);
mv rv_v122=m_and(rv_v119,rv_v121,rv_vl104);
iv rv_v123=i_splat((int32_t)(0),rv_vl104);
mv rv_v124=f_ge(rv_v115,rv_v117,rv_vl104);
mv rv_v125=f_ge(rv_v115,rv_v120,rv_vl104);
mv rv_v126=m_and(rv_v124,rv_v125,rv_vl104);
iv rv_v127=i_splat((int32_t)(2),rv_vl104);
mv rv_v128=f_ge(rv_v117,rv_v120,rv_vl104);
iv rv_v129=i_splat((int32_t)(1),rv_vl104);
iv rv_v130=i_splat((int32_t)(3),rv_vl104);
iv rv_v131=i_sel(rv_v130,rv_v129,rv_v128,rv_vl104);
iv rv_v132=i_sel(rv_v131,rv_v127,rv_v126,rv_vl104);
iv rv_v133=i_sel(rv_v132,rv_v123,rv_v122,rv_vl104);
i_store(&PoolIdx[0][t7 - 38][t9 - 38][t5],256,rv_v133,rv_vl104);
fv rv_v134=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl104);
fv rv_v135=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl104);
mv rv_v136=f_ge(rv_v134,rv_v135,rv_vl104);
fv rv_v137=f_sel(rv_v135,rv_v134,rv_v136,rv_vl104);
fv rv_v138=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl104);
fv rv_v139=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl104);
mv rv_v140=f_ge(rv_v138,rv_v139,rv_vl104);
fv rv_v141=f_sel(rv_v139,rv_v138,rv_v140,rv_vl104);
mv rv_v142=f_ge(rv_v137,rv_v141,rv_vl104);
fv rv_v143=f_sel(rv_v141,rv_v137,rv_v142,rv_vl104);
f_store(&P[0][t7 - 38][t9 - 38][t5],256,rv_v143,rv_vl104);
}
t9+=(int)rv_vl104*1;
}
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 63;t7 <= 93;t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
;
for(t9 = 30;t9 <= 37;t9++){
{
t11 = 30;
while(t11<=(45)){
size_t rv_vl144=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v145=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl144);
fv rv_v146=f_splat((float)(bn_mean[t5]),rv_vl144);
fv rv_v147=f_sub(rv_v145,rv_v146,rv_vl144);
fv rv_v148=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl144);
fv rv_v149=f_mul(rv_v147,rv_v148,rv_vl144);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v149,rv_vl144);
fv rv_v150=f_splat((float)(bn_gamma[t5]),rv_vl144);
fv rv_v151=f_mul(rv_v150,rv_v149,rv_vl144);
fv rv_v152=f_splat((float)(bn_beta[t5]),rv_vl144);
fv rv_v153=f_add(rv_v151,rv_v152,rv_vl144);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v153,rv_vl144);
}
t11+=(int)rv_vl144*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl154=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v155=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl154);
fv rv_v156=f_splat((float)(bn_mean[t5]),rv_vl154);
fv rv_v157=f_sub(rv_v155,rv_v156,rv_vl154);
fv rv_v158=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl154);
fv rv_v159=f_mul(rv_v157,rv_v158,rv_vl154);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v159,rv_vl154);
fv rv_v160=f_splat((float)(bn_gamma[t5]),rv_vl154);
fv rv_v161=f_mul(rv_v160,rv_v159,rv_vl154);
fv rv_v162=f_splat((float)(bn_beta[t5]),rv_vl154);
fv rv_v163=f_add(rv_v161,rv_v162,rv_vl154);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v163,rv_vl154);
}
t11+=(int)rv_vl154*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl164=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v165=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl164);
fv rv_v166=f_splat((float)(bn_mean[t5]),rv_vl164);
fv rv_v167=f_sub(rv_v165,rv_v166,rv_vl164);
fv rv_v168=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl164);
fv rv_v169=f_mul(rv_v167,rv_v168,rv_vl164);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v169,rv_vl164);
fv rv_v170=f_splat((float)(bn_gamma[t5]),rv_vl164);
fv rv_v171=f_mul(rv_v170,rv_v169,rv_vl164);
fv rv_v172=f_splat((float)(bn_beta[t5]),rv_vl164);
fv rv_v173=f_add(rv_v171,rv_v172,rv_vl164);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v173,rv_vl164);
fv rv_v174=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl164);
fv rv_v175=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl164);
mv rv_v176=f_ge(rv_v174,rv_v175,rv_vl164);
fv rv_v177=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl164);
mv rv_v178=f_ge(rv_v174,rv_v177,rv_vl164);
mv rv_v179=m_and(rv_v176,rv_v178,rv_vl164);
fv rv_v180=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl164);
mv rv_v181=f_ge(rv_v174,rv_v180,rv_vl164);
mv rv_v182=m_and(rv_v179,rv_v181,rv_vl164);
iv rv_v183=i_splat((int32_t)(0),rv_vl164);
mv rv_v184=f_ge(rv_v175,rv_v177,rv_vl164);
mv rv_v185=f_ge(rv_v175,rv_v180,rv_vl164);
mv rv_v186=m_and(rv_v184,rv_v185,rv_vl164);
iv rv_v187=i_splat((int32_t)(2),rv_vl164);
mv rv_v188=f_ge(rv_v177,rv_v180,rv_vl164);
iv rv_v189=i_splat((int32_t)(1),rv_vl164);
iv rv_v190=i_splat((int32_t)(3),rv_vl164);
iv rv_v191=i_sel(rv_v190,rv_v189,rv_v188,rv_vl164);
iv rv_v192=i_sel(rv_v191,rv_v187,rv_v186,rv_vl164);
iv rv_v193=i_sel(rv_v192,rv_v183,rv_v182,rv_vl164);
i_store(&PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v193,rv_vl164);
fv rv_v194=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl164);
fv rv_v195=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl164);
mv rv_v196=f_ge(rv_v194,rv_v195,rv_vl164);
fv rv_v197=f_sel(rv_v195,rv_v194,rv_v196,rv_vl164);
fv rv_v198=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl164);
fv rv_v199=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl164);
mv rv_v200=f_ge(rv_v198,rv_v199,rv_vl164);
fv rv_v201=f_sel(rv_v199,rv_v198,rv_v200,rv_vl164);
mv rv_v202=f_ge(rv_v197,rv_v201,rv_vl164);
fv rv_v203=f_sel(rv_v201,rv_v197,rv_v202,rv_vl164);
f_store(&P[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v203,rv_vl164);
}
t11+=(int)rv_vl164*1;
}
}
}
}
}
}
}
}

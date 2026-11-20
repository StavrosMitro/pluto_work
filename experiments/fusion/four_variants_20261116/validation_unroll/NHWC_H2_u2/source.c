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
for(t19 = 0;t19 <= (63 - 1);t19 += 2){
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
size_t rv_vl10=f_vl((size_t)(((63)-t25)/1+1));
{
fv rv_v11=f_load(&I[t13][t15 + t21][(t17 - (2 * t21)) + t23][t25],4,rv_vl10);
fv rv_v12=f_load(&W[t21][((-2) * t21) + t23][t25][t19],256,rv_vl10);
fv rv_v13=f_mul(rv_v11,rv_v12,rv_vl10);
O[t13][t15][t17][t19]=f_red(rv_v13,O[t13][t15][t17][t19],rv_vl10);
}
t25+=(int)rv_vl10*1;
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
size_t rv_vl14=f_vl((size_t)(((63)-t19)/1+1));
{
fv rv_v15=f_load(&O[t13][t15][t17][t19],4,rv_vl14);
fv rv_v16=f_splat((float)(0.0f),rv_vl14);
mv rv_v17=f_gt(rv_v15,rv_v16,rv_vl14);
fv rv_v18=f_sel(rv_v16,rv_v15,rv_v17,rv_vl14);
f_store(&R[t13][t15][t17][t19],4,rv_v18,rv_vl14);
}
t19+=(int)rv_vl14*1;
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
size_t rv_vl19=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v20=f_splat((float)(0.0f),rv_vl19);
f_store(&bn_sqsum[t5],4,rv_v20,rv_vl19);
}
t5+=(int)rv_vl19*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl21=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v22=f_splat((float)(0.0f),rv_vl21);
f_store(&bn_sum[t5],4,rv_v22,rv_vl21);
}
t5+=(int)rv_vl21*1;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl23=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v24=f_load(&R[t7][t9][t11][t5],256,rv_vl23);
bn_sum[t5]=f_red(rv_v24,bn_sum[t5],rv_vl23);
}
t11+=(int)rv_vl23*1;
}
}
}
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl25=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v26=f_load(&bn_sum[t5],4,rv_vl25);
fv rv_v27=f_splat((float)(1.0f / 8192),rv_vl25);
fv rv_v28=f_mul(rv_v26,rv_v27,rv_vl25);
f_store(&bn_mean[t5],4,rv_v28,rv_vl25);
}
t5+=(int)rv_vl25*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl29=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v30=f_splat((float)(1.0f - 0.1f),rv_vl29);
fv rv_v31=f_load(&bn_running_mean[t5],4,rv_vl29);
fv rv_v32=f_mul(rv_v30,rv_v31,rv_vl29);
fv rv_v33=f_splat((float)(0.1f),rv_vl29);
fv rv_v34=f_load(&bn_mean[t5],4,rv_vl29);
fv rv_v35=f_mul(rv_v33,rv_v34,rv_vl29);
fv rv_v36=f_add(rv_v32,rv_v35,rv_vl29);
f_store(&bn_running_mean[t5],4,rv_v36,rv_vl29);
}
t5+=(int)rv_vl29*1;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
{
t11 = 15;
while(t11<=(30)){
size_t rv_vl37=f_vl((size_t)(((30)-t11)/1+1));
{
fv rv_v38=f_load(&R[t7 - 31][t9 - 15][t11 - 15][t5],256,rv_vl37);
fv rv_v39=f_splat((float)(bn_mean[t5]),rv_vl37);
fv rv_v40=f_sub(rv_v38,rv_v39,rv_vl37);
fv rv_v41=f_mul(rv_v40,rv_v40,rv_vl37);
bn_sqsum[t5]=f_red(rv_v41,bn_sqsum[t5],rv_vl37);
}
t11+=(int)rv_vl37*1;
}
}
}
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl42=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v43=f_load(&bn_sqsum[t5],4,rv_vl42);
fv rv_v44=f_splat((float)(1.0f / 8192),rv_vl42);
fv rv_v45=f_mul(rv_v43,rv_v44,rv_vl42);
f_store(&bn_var[t5],4,rv_v45,rv_vl42);
}
t5+=(int)rv_vl42*1;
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
size_t rv_vl46=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v47=f_load(&R[0][0][0][t5],4,rv_vl46);
fv rv_v48=f_load(&bn_mean[t5],4,rv_vl46);
fv rv_v49=f_sub(rv_v47,rv_v48,rv_vl46);
fv rv_v50=f_load(&bn_invstd[0][t5],4,rv_vl46);
fv rv_v51=f_mul(rv_v49,rv_v50,rv_vl46);
f_store(&Xnorm[0][0][0][t5],4,rv_v51,rv_vl46);
}
t5+=(int)rv_vl46*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl52=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v53=f_load(&bn_gamma[t5],4,rv_vl52);
fv rv_v54=f_load(&Xnorm[0][0][0][t5],4,rv_vl52);
fv rv_v55=f_mul(rv_v53,rv_v54,rv_vl52);
fv rv_v56=f_load(&bn_beta[t5],4,rv_vl52);
fv rv_v57=f_add(rv_v55,rv_v56,rv_vl52);
f_store(&Y[0][0][0][t5],4,rv_v57,rv_vl52);
}
t5+=(int)rv_vl52*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl58=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v59=f_splat((float)(1.0f - 0.1f),rv_vl58);
fv rv_v60=f_load(&bn_running_var[t5],4,rv_vl58);
fv rv_v61=f_mul(rv_v59,rv_v60,rv_vl58);
fv rv_v62=f_splat((float)(0.1f),rv_vl58);
fv rv_v63=f_load(&bn_var[t5],4,rv_vl58);
fv rv_v64=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl58);
fv rv_v65=f_mul(rv_v63,rv_v64,rv_vl58);
fv rv_v66=f_mul(rv_v62,rv_v65,rv_vl58);
fv rv_v67=f_add(rv_v61,rv_v66,rv_vl58);
f_store(&bn_running_var[t5],4,rv_v67,rv_vl58);
}
t5+=(int)rv_vl58*1;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
{
t7 = 31;
while(t7<=(45)){
size_t rv_vl68=f_vl((size_t)(((45)-t7)/1+1));
{
fv rv_v69=f_load(&R[0][0][t7 - 30][t5],256,rv_vl68);
fv rv_v70=f_splat((float)(bn_mean[t5]),rv_vl68);
fv rv_v71=f_sub(rv_v69,rv_v70,rv_vl68);
fv rv_v72=f_splat((float)(bn_invstd[0][t5]),rv_vl68);
fv rv_v73=f_mul(rv_v71,rv_v72,rv_vl68);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v73,rv_vl68);
fv rv_v74=f_splat((float)(bn_gamma[t5]),rv_vl68);
fv rv_v75=f_mul(rv_v74,rv_v73,rv_vl68);
fv rv_v76=f_splat((float)(bn_beta[t5]),rv_vl68);
fv rv_v77=f_add(rv_v75,rv_v76,rv_vl68);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v77,rv_vl68);
}
t7+=(int)rv_vl68*1;
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 37;t7++){
{
t9 = 30;
while(t9<=(45)){
size_t rv_vl78=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v79=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl78);
fv rv_v80=f_splat((float)(bn_mean[t5]),rv_vl78);
fv rv_v81=f_sub(rv_v79,rv_v80,rv_vl78);
fv rv_v82=f_splat((float)(bn_invstd[0][t5]),rv_vl78);
fv rv_v83=f_mul(rv_v81,rv_v82,rv_vl78);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v83,rv_vl78);
fv rv_v84=f_splat((float)(bn_gamma[t5]),rv_vl78);
fv rv_v85=f_mul(rv_v84,rv_v83,rv_vl78);
fv rv_v86=f_splat((float)(bn_beta[t5]),rv_vl78);
fv rv_v87=f_add(rv_v85,rv_v86,rv_vl78);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v87,rv_vl78);
}
t9+=(int)rv_vl78*1;
}
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 38;t7 <= 45;t7++){
{
t9 = 30;
while(t9<=(37)){
size_t rv_vl88=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v89=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl88);
fv rv_v90=f_splat((float)(bn_mean[t5]),rv_vl88);
fv rv_v91=f_sub(rv_v89,rv_v90,rv_vl88);
fv rv_v92=f_splat((float)(bn_invstd[0][t5]),rv_vl88);
fv rv_v93=f_mul(rv_v91,rv_v92,rv_vl88);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v93,rv_vl88);
fv rv_v94=f_splat((float)(bn_gamma[t5]),rv_vl88);
fv rv_v95=f_mul(rv_v94,rv_v93,rv_vl88);
fv rv_v96=f_splat((float)(bn_beta[t5]),rv_vl88);
fv rv_v97=f_add(rv_v95,rv_v96,rv_vl88);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v97,rv_vl88);
}
t9+=(int)rv_vl88*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl98=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v99=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl98);
fv rv_v100=f_splat((float)(bn_mean[t5]),rv_vl98);
fv rv_v101=f_sub(rv_v99,rv_v100,rv_vl98);
fv rv_v102=f_splat((float)(bn_invstd[0][t5]),rv_vl98);
fv rv_v103=f_mul(rv_v101,rv_v102,rv_vl98);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v103,rv_vl98);
fv rv_v104=f_splat((float)(bn_gamma[t5]),rv_vl98);
fv rv_v105=f_mul(rv_v104,rv_v103,rv_vl98);
fv rv_v106=f_splat((float)(bn_beta[t5]),rv_vl98);
fv rv_v107=f_add(rv_v105,rv_v106,rv_vl98);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v107,rv_vl98);
fv rv_v108=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl98);
fv rv_v109=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl98);
mv rv_v110=f_ge(rv_v108,rv_v109,rv_vl98);
fv rv_v111=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl98);
mv rv_v112=f_ge(rv_v108,rv_v111,rv_vl98);
mv rv_v113=m_and(rv_v110,rv_v112,rv_vl98);
fv rv_v114=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl98);
mv rv_v115=f_ge(rv_v108,rv_v114,rv_vl98);
mv rv_v116=m_and(rv_v113,rv_v115,rv_vl98);
iv rv_v117=i_splat((int32_t)(0),rv_vl98);
mv rv_v118=f_ge(rv_v109,rv_v111,rv_vl98);
mv rv_v119=f_ge(rv_v109,rv_v114,rv_vl98);
mv rv_v120=m_and(rv_v118,rv_v119,rv_vl98);
iv rv_v121=i_splat((int32_t)(2),rv_vl98);
mv rv_v122=f_ge(rv_v111,rv_v114,rv_vl98);
iv rv_v123=i_splat((int32_t)(1),rv_vl98);
iv rv_v124=i_splat((int32_t)(3),rv_vl98);
iv rv_v125=i_sel(rv_v124,rv_v123,rv_v122,rv_vl98);
iv rv_v126=i_sel(rv_v125,rv_v121,rv_v120,rv_vl98);
iv rv_v127=i_sel(rv_v126,rv_v117,rv_v116,rv_vl98);
i_store(&PoolIdx[0][t7 - 38][t9 - 38][t5],256,rv_v127,rv_vl98);
fv rv_v128=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl98);
fv rv_v129=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl98);
mv rv_v130=f_ge(rv_v128,rv_v129,rv_vl98);
fv rv_v131=f_sel(rv_v129,rv_v128,rv_v130,rv_vl98);
fv rv_v132=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl98);
fv rv_v133=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl98);
mv rv_v134=f_ge(rv_v132,rv_v133,rv_vl98);
fv rv_v135=f_sel(rv_v133,rv_v132,rv_v134,rv_vl98);
mv rv_v136=f_ge(rv_v131,rv_v135,rv_vl98);
fv rv_v137=f_sel(rv_v135,rv_v131,rv_v136,rv_vl98);
f_store(&P[0][t7 - 38][t9 - 38][t5],256,rv_v137,rv_vl98);
}
t9+=(int)rv_vl98*1;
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
size_t rv_vl138=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v139=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl138);
fv rv_v140=f_splat((float)(bn_mean[t5]),rv_vl138);
fv rv_v141=f_sub(rv_v139,rv_v140,rv_vl138);
fv rv_v142=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl138);
fv rv_v143=f_mul(rv_v141,rv_v142,rv_vl138);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v143,rv_vl138);
fv rv_v144=f_splat((float)(bn_gamma[t5]),rv_vl138);
fv rv_v145=f_mul(rv_v144,rv_v143,rv_vl138);
fv rv_v146=f_splat((float)(bn_beta[t5]),rv_vl138);
fv rv_v147=f_add(rv_v145,rv_v146,rv_vl138);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v147,rv_vl138);
}
t11+=(int)rv_vl138*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl148=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v149=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl148);
fv rv_v150=f_splat((float)(bn_mean[t5]),rv_vl148);
fv rv_v151=f_sub(rv_v149,rv_v150,rv_vl148);
fv rv_v152=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl148);
fv rv_v153=f_mul(rv_v151,rv_v152,rv_vl148);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v153,rv_vl148);
fv rv_v154=f_splat((float)(bn_gamma[t5]),rv_vl148);
fv rv_v155=f_mul(rv_v154,rv_v153,rv_vl148);
fv rv_v156=f_splat((float)(bn_beta[t5]),rv_vl148);
fv rv_v157=f_add(rv_v155,rv_v156,rv_vl148);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v157,rv_vl148);
}
t11+=(int)rv_vl148*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl158=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v159=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl158);
fv rv_v160=f_splat((float)(bn_mean[t5]),rv_vl158);
fv rv_v161=f_sub(rv_v159,rv_v160,rv_vl158);
fv rv_v162=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl158);
fv rv_v163=f_mul(rv_v161,rv_v162,rv_vl158);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v163,rv_vl158);
fv rv_v164=f_splat((float)(bn_gamma[t5]),rv_vl158);
fv rv_v165=f_mul(rv_v164,rv_v163,rv_vl158);
fv rv_v166=f_splat((float)(bn_beta[t5]),rv_vl158);
fv rv_v167=f_add(rv_v165,rv_v166,rv_vl158);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v167,rv_vl158);
fv rv_v168=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl158);
fv rv_v169=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl158);
mv rv_v170=f_ge(rv_v168,rv_v169,rv_vl158);
fv rv_v171=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl158);
mv rv_v172=f_ge(rv_v168,rv_v171,rv_vl158);
mv rv_v173=m_and(rv_v170,rv_v172,rv_vl158);
fv rv_v174=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl158);
mv rv_v175=f_ge(rv_v168,rv_v174,rv_vl158);
mv rv_v176=m_and(rv_v173,rv_v175,rv_vl158);
iv rv_v177=i_splat((int32_t)(0),rv_vl158);
mv rv_v178=f_ge(rv_v169,rv_v171,rv_vl158);
mv rv_v179=f_ge(rv_v169,rv_v174,rv_vl158);
mv rv_v180=m_and(rv_v178,rv_v179,rv_vl158);
iv rv_v181=i_splat((int32_t)(2),rv_vl158);
mv rv_v182=f_ge(rv_v171,rv_v174,rv_vl158);
iv rv_v183=i_splat((int32_t)(1),rv_vl158);
iv rv_v184=i_splat((int32_t)(3),rv_vl158);
iv rv_v185=i_sel(rv_v184,rv_v183,rv_v182,rv_vl158);
iv rv_v186=i_sel(rv_v185,rv_v181,rv_v180,rv_vl158);
iv rv_v187=i_sel(rv_v186,rv_v177,rv_v176,rv_vl158);
i_store(&PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v187,rv_vl158);
fv rv_v188=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl158);
fv rv_v189=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl158);
mv rv_v190=f_ge(rv_v188,rv_v189,rv_vl158);
fv rv_v191=f_sel(rv_v189,rv_v188,rv_v190,rv_vl158);
fv rv_v192=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl158);
fv rv_v193=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl158);
mv rv_v194=f_ge(rv_v192,rv_v193,rv_vl158);
fv rv_v195=f_sel(rv_v193,rv_v192,rv_v194,rv_vl158);
mv rv_v196=f_ge(rv_v191,rv_v195,rv_vl158);
fv rv_v197=f_sel(rv_v195,rv_v191,rv_v196,rv_vl158);
f_store(&P[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v197,rv_vl158);
}
t11+=(int)rv_vl158*1;
}
}
}
}
}
}
}
}

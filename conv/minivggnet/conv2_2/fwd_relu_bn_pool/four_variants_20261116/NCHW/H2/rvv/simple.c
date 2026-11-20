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
int t27;
int t28;
register int lbv;
register int ubv;
for(t2 = 0;t2 <= 3;t2++){
for(t15 = 8 * t2;t15 <= ((8 * t2) + 7);t15++){
for(t17 = 0;t17 <= 63;t17++){
for(t19 = 0;t19 <= 15;t19++){
{
t21 = 0;
while(t21<=(15)){
size_t rv_vl1=f_vl((size_t)(((15)-t21)/1+1));
{
fv rv_v2=f_splat((float)(bias[t17]),rv_vl1);
f_store(&O[t15][t17][t19][t21],4,rv_v2,rv_vl1);
}
t21+=(int)rv_vl1*1;
}
}
}
}
}
for(t15 = 8 * t2;t15 <= ((8 * t2) + 7);t15++){
for(t17 = 0;t17 <= 63;t17++){
for(t19 = 0;t19 <= 15;t19++){
for(t21 = 0;t21 <= 63;t21++){
for(t23 = 2 * t21;t23 <= ((2 * t21) + 2);t23++){
for(t25 = (2 * t21) + (2 * t23);t25 <= (((2 * t21) + (2 * t23)) + 2);t25++){
{
t27 = 0;
while(t27<=(15)){
size_t rv_vl3=f_vl((size_t)(((15)-t27)/1+1));
{
fv rv_v4=f_load(&I[t15][t21][(t19 - (2 * t21)) + t23][((((-2) * t21) - (2 * t23)) + t25) + t27],4,rv_vl3);
fv rv_v5=f_splat((float)(W[t17][t21][((-2) * t21) + t23][(((-2) * t21) - (2 * t23)) + t25]),rv_vl3);
fv rv_v6=f_mul(rv_v4,rv_v5,rv_vl3);
fv rv_v7=f_load(&O[t15][t17][t19][t27],4,rv_vl3);
fv rv_v8=f_add(rv_v7,rv_v6,rv_vl3);
f_store(&O[t15][t17][t19][t27],4,rv_v8,rv_vl3);
}
t27+=(int)rv_vl3*1;
}
}
}
}
}
}
}
}
for(t15 = 8 * t2;t15 <= ((8 * t2) + 7);t15++){
for(t17 = 0;t17 <= 63;t17++){
for(t19 = 0;t19 <= 15;t19++){
{
t21 = 0;
while(t21<=(15)){
size_t rv_vl9=f_vl((size_t)(((15)-t21)/1+1));
{
fv rv_v10=f_load(&O[t15][t17][t19][t21],4,rv_vl9);
fv rv_v11=f_splat((float)(0.0f),rv_vl9);
mv rv_v12=f_gt(rv_v10,rv_v11,rv_vl9);
fv rv_v13=f_sel(rv_v11,rv_v10,rv_v12,rv_vl9);
f_store(&R[t15][t17][t19][t21],4,rv_v13,rv_vl9);
}
t21+=(int)rv_vl9*1;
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
size_t rv_vl14=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v15=f_splat((float)(0.0f),rv_vl14);
f_store(&bn_sqsum[t5],4,rv_v15,rv_vl14);
}
t5+=(int)rv_vl14*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl16=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v17=f_splat((float)(0.0f),rv_vl16);
f_store(&bn_sum[t5],4,rv_v17,rv_vl16);
}
t5+=(int)rv_vl16*1;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl18=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v19=f_load(&R[t7][t5][t9][t11],4,rv_vl18);
bn_sum[t5]=f_red(rv_v19,bn_sum[t5],rv_vl18);
}
t11+=(int)rv_vl18*1;
}
}
}
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl20=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v21=f_load(&bn_sum[t5],4,rv_vl20);
fv rv_v22=f_splat((float)(1.0f / 8192),rv_vl20);
fv rv_v23=f_mul(rv_v21,rv_v22,rv_vl20);
f_store(&bn_mean[t5],4,rv_v23,rv_vl20);
}
t5+=(int)rv_vl20*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl24=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v25=f_splat((float)(1.0f - 0.1f),rv_vl24);
fv rv_v26=f_load(&bn_running_mean[t5],4,rv_vl24);
fv rv_v27=f_mul(rv_v25,rv_v26,rv_vl24);
fv rv_v28=f_splat((float)(0.1f),rv_vl24);
fv rv_v29=f_load(&bn_mean[t5],4,rv_vl24);
fv rv_v30=f_mul(rv_v28,rv_v29,rv_vl24);
fv rv_v31=f_add(rv_v27,rv_v30,rv_vl24);
f_store(&bn_running_mean[t5],4,rv_v31,rv_vl24);
}
t5+=(int)rv_vl24*1;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
{
t11 = 15;
while(t11<=(30)){
size_t rv_vl32=f_vl((size_t)(((30)-t11)/1+1));
{
fv rv_v33=f_load(&R[t7 - 31][t5][t9 - 15][t11 - 15],4,rv_vl32);
fv rv_v34=f_splat((float)(bn_mean[t5]),rv_vl32);
fv rv_v35=f_sub(rv_v33,rv_v34,rv_vl32);
fv rv_v36=f_mul(rv_v35,rv_v35,rv_vl32);
bn_sqsum[t5]=f_red(rv_v36,bn_sqsum[t5],rv_vl32);
}
t11+=(int)rv_vl32*1;
}
}
}
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl37=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v38=f_load(&bn_sqsum[t5],4,rv_vl37);
fv rv_v39=f_splat((float)(1.0f / 8192),rv_vl37);
fv rv_v40=f_mul(rv_v38,rv_v39,rv_vl37);
f_store(&bn_var[t5],4,rv_v40,rv_vl37);
}
t5+=(int)rv_vl37*1;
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
size_t rv_vl41=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v42=f_load(&R[0][t5][0][0],1024,rv_vl41);
fv rv_v43=f_load(&bn_mean[t5],4,rv_vl41);
fv rv_v44=f_sub(rv_v42,rv_v43,rv_vl41);
fv rv_v45=f_load(&bn_invstd[0][t5],4,rv_vl41);
fv rv_v46=f_mul(rv_v44,rv_v45,rv_vl41);
f_store(&Xnorm[0][t5][0][0],1024,rv_v46,rv_vl41);
}
t5+=(int)rv_vl41*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl47=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v48=f_load(&bn_gamma[t5],4,rv_vl47);
fv rv_v49=f_load(&Xnorm[0][t5][0][0],1024,rv_vl47);
fv rv_v50=f_mul(rv_v48,rv_v49,rv_vl47);
fv rv_v51=f_load(&bn_beta[t5],4,rv_vl47);
fv rv_v52=f_add(rv_v50,rv_v51,rv_vl47);
f_store(&Y[0][t5][0][0],1024,rv_v52,rv_vl47);
}
t5+=(int)rv_vl47*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl53=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v54=f_splat((float)(1.0f - 0.1f),rv_vl53);
fv rv_v55=f_load(&bn_running_var[t5],4,rv_vl53);
fv rv_v56=f_mul(rv_v54,rv_v55,rv_vl53);
fv rv_v57=f_splat((float)(0.1f),rv_vl53);
fv rv_v58=f_load(&bn_var[t5],4,rv_vl53);
fv rv_v59=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl53);
fv rv_v60=f_mul(rv_v58,rv_v59,rv_vl53);
fv rv_v61=f_mul(rv_v57,rv_v60,rv_vl53);
fv rv_v62=f_add(rv_v56,rv_v61,rv_vl53);
f_store(&bn_running_var[t5],4,rv_v62,rv_vl53);
}
t5+=(int)rv_vl53*1;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
{
t7 = 31;
while(t7<=(45)){
size_t rv_vl63=f_vl((size_t)(((45)-t7)/1+1));
{
fv rv_v64=f_load(&R[0][t5][0][t7 - 30],4,rv_vl63);
fv rv_v65=f_splat((float)(bn_mean[t5]),rv_vl63);
fv rv_v66=f_sub(rv_v64,rv_v65,rv_vl63);
fv rv_v67=f_splat((float)(bn_invstd[0][t5]),rv_vl63);
fv rv_v68=f_mul(rv_v66,rv_v67,rv_vl63);
f_store(&Xnorm[0][t5][0][t7 - 30],4,rv_v68,rv_vl63);
fv rv_v69=f_splat((float)(bn_gamma[t5]),rv_vl63);
fv rv_v70=f_mul(rv_v69,rv_v68,rv_vl63);
fv rv_v71=f_splat((float)(bn_beta[t5]),rv_vl63);
fv rv_v72=f_add(rv_v70,rv_v71,rv_vl63);
f_store(&Y[0][t5][0][t7 - 30],4,rv_v72,rv_vl63);
}
t7+=(int)rv_vl63*1;
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 37;t7++){
{
t9 = 30;
while(t9<=(45)){
size_t rv_vl73=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v74=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl73);
fv rv_v75=f_splat((float)(bn_mean[t5]),rv_vl73);
fv rv_v76=f_sub(rv_v74,rv_v75,rv_vl73);
fv rv_v77=f_splat((float)(bn_invstd[0][t5]),rv_vl73);
fv rv_v78=f_mul(rv_v76,rv_v77,rv_vl73);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v78,rv_vl73);
fv rv_v79=f_splat((float)(bn_gamma[t5]),rv_vl73);
fv rv_v80=f_mul(rv_v79,rv_v78,rv_vl73);
fv rv_v81=f_splat((float)(bn_beta[t5]),rv_vl73);
fv rv_v82=f_add(rv_v80,rv_v81,rv_vl73);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v82,rv_vl73);
}
t9+=(int)rv_vl73*1;
}
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 38;t7 <= 45;t7++){
{
t9 = 30;
while(t9<=(37)){
size_t rv_vl83=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v84=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl83);
fv rv_v85=f_splat((float)(bn_mean[t5]),rv_vl83);
fv rv_v86=f_sub(rv_v84,rv_v85,rv_vl83);
fv rv_v87=f_splat((float)(bn_invstd[0][t5]),rv_vl83);
fv rv_v88=f_mul(rv_v86,rv_v87,rv_vl83);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v88,rv_vl83);
fv rv_v89=f_splat((float)(bn_gamma[t5]),rv_vl83);
fv rv_v90=f_mul(rv_v89,rv_v88,rv_vl83);
fv rv_v91=f_splat((float)(bn_beta[t5]),rv_vl83);
fv rv_v92=f_add(rv_v90,rv_v91,rv_vl83);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v92,rv_vl83);
}
t9+=(int)rv_vl83*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl93=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v94=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl93);
fv rv_v95=f_splat((float)(bn_mean[t5]),rv_vl93);
fv rv_v96=f_sub(rv_v94,rv_v95,rv_vl93);
fv rv_v97=f_splat((float)(bn_invstd[0][t5]),rv_vl93);
fv rv_v98=f_mul(rv_v96,rv_v97,rv_vl93);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v98,rv_vl93);
fv rv_v99=f_splat((float)(bn_gamma[t5]),rv_vl93);
fv rv_v100=f_mul(rv_v99,rv_v98,rv_vl93);
fv rv_v101=f_splat((float)(bn_beta[t5]),rv_vl93);
fv rv_v102=f_add(rv_v100,rv_v101,rv_vl93);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v102,rv_vl93);
fv rv_v103=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl93);
fv rv_v104=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl93);
mv rv_v105=f_ge(rv_v103,rv_v104,rv_vl93);
fv rv_v106=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl93);
mv rv_v107=f_ge(rv_v103,rv_v106,rv_vl93);
mv rv_v108=m_and(rv_v105,rv_v107,rv_vl93);
fv rv_v109=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl93);
mv rv_v110=f_ge(rv_v103,rv_v109,rv_vl93);
mv rv_v111=m_and(rv_v108,rv_v110,rv_vl93);
iv rv_v112=i_splat((int32_t)(0),rv_vl93);
mv rv_v113=f_ge(rv_v104,rv_v106,rv_vl93);
mv rv_v114=f_ge(rv_v104,rv_v109,rv_vl93);
mv rv_v115=m_and(rv_v113,rv_v114,rv_vl93);
iv rv_v116=i_splat((int32_t)(2),rv_vl93);
mv rv_v117=f_ge(rv_v106,rv_v109,rv_vl93);
iv rv_v118=i_splat((int32_t)(1),rv_vl93);
iv rv_v119=i_splat((int32_t)(3),rv_vl93);
iv rv_v120=i_sel(rv_v119,rv_v118,rv_v117,rv_vl93);
iv rv_v121=i_sel(rv_v120,rv_v116,rv_v115,rv_vl93);
iv rv_v122=i_sel(rv_v121,rv_v112,rv_v111,rv_vl93);
i_store(&PoolIdx[0][t5][t7 - 38][t9 - 38],4,rv_v122,rv_vl93);
fv rv_v123=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl93);
fv rv_v124=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl93);
mv rv_v125=f_ge(rv_v123,rv_v124,rv_vl93);
fv rv_v126=f_sel(rv_v124,rv_v123,rv_v125,rv_vl93);
fv rv_v127=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl93);
fv rv_v128=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl93);
mv rv_v129=f_ge(rv_v127,rv_v128,rv_vl93);
fv rv_v130=f_sel(rv_v128,rv_v127,rv_v129,rv_vl93);
mv rv_v131=f_ge(rv_v126,rv_v130,rv_vl93);
fv rv_v132=f_sel(rv_v130,rv_v126,rv_v131,rv_vl93);
f_store(&P[0][t5][t7 - 38][t9 - 38],4,rv_v132,rv_vl93);
}
t9+=(int)rv_vl93*1;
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
size_t rv_vl133=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v134=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl133);
fv rv_v135=f_splat((float)(bn_mean[t5]),rv_vl133);
fv rv_v136=f_sub(rv_v134,rv_v135,rv_vl133);
fv rv_v137=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl133);
fv rv_v138=f_mul(rv_v136,rv_v137,rv_vl133);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v138,rv_vl133);
fv rv_v139=f_splat((float)(bn_gamma[t5]),rv_vl133);
fv rv_v140=f_mul(rv_v139,rv_v138,rv_vl133);
fv rv_v141=f_splat((float)(bn_beta[t5]),rv_vl133);
fv rv_v142=f_add(rv_v140,rv_v141,rv_vl133);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v142,rv_vl133);
}
t11+=(int)rv_vl133*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl143=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v144=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl143);
fv rv_v145=f_splat((float)(bn_mean[t5]),rv_vl143);
fv rv_v146=f_sub(rv_v144,rv_v145,rv_vl143);
fv rv_v147=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl143);
fv rv_v148=f_mul(rv_v146,rv_v147,rv_vl143);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v148,rv_vl143);
fv rv_v149=f_splat((float)(bn_gamma[t5]),rv_vl143);
fv rv_v150=f_mul(rv_v149,rv_v148,rv_vl143);
fv rv_v151=f_splat((float)(bn_beta[t5]),rv_vl143);
fv rv_v152=f_add(rv_v150,rv_v151,rv_vl143);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v152,rv_vl143);
}
t11+=(int)rv_vl143*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl153=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v154=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl153);
fv rv_v155=f_splat((float)(bn_mean[t5]),rv_vl153);
fv rv_v156=f_sub(rv_v154,rv_v155,rv_vl153);
fv rv_v157=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl153);
fv rv_v158=f_mul(rv_v156,rv_v157,rv_vl153);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v158,rv_vl153);
fv rv_v159=f_splat((float)(bn_gamma[t5]),rv_vl153);
fv rv_v160=f_mul(rv_v159,rv_v158,rv_vl153);
fv rv_v161=f_splat((float)(bn_beta[t5]),rv_vl153);
fv rv_v162=f_add(rv_v160,rv_v161,rv_vl153);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v162,rv_vl153);
fv rv_v163=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl153);
fv rv_v164=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl153);
mv rv_v165=f_ge(rv_v163,rv_v164,rv_vl153);
fv rv_v166=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl153);
mv rv_v167=f_ge(rv_v163,rv_v166,rv_vl153);
mv rv_v168=m_and(rv_v165,rv_v167,rv_vl153);
fv rv_v169=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl153);
mv rv_v170=f_ge(rv_v163,rv_v169,rv_vl153);
mv rv_v171=m_and(rv_v168,rv_v170,rv_vl153);
iv rv_v172=i_splat((int32_t)(0),rv_vl153);
mv rv_v173=f_ge(rv_v164,rv_v166,rv_vl153);
mv rv_v174=f_ge(rv_v164,rv_v169,rv_vl153);
mv rv_v175=m_and(rv_v173,rv_v174,rv_vl153);
iv rv_v176=i_splat((int32_t)(2),rv_vl153);
mv rv_v177=f_ge(rv_v166,rv_v169,rv_vl153);
iv rv_v178=i_splat((int32_t)(1),rv_vl153);
iv rv_v179=i_splat((int32_t)(3),rv_vl153);
iv rv_v180=i_sel(rv_v179,rv_v178,rv_v177,rv_vl153);
iv rv_v181=i_sel(rv_v180,rv_v176,rv_v175,rv_vl153);
iv rv_v182=i_sel(rv_v181,rv_v172,rv_v171,rv_vl153);
i_store(&PoolIdx[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v182,rv_vl153);
fv rv_v183=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl153);
fv rv_v184=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl153);
mv rv_v185=f_ge(rv_v183,rv_v184,rv_vl153);
fv rv_v186=f_sel(rv_v184,rv_v183,rv_v185,rv_vl153);
fv rv_v187=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl153);
fv rv_v188=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl153);
mv rv_v189=f_ge(rv_v187,rv_v188,rv_vl153);
fv rv_v190=f_sel(rv_v188,rv_v187,rv_v189,rv_vl153);
mv rv_v191=f_ge(rv_v186,rv_v190,rv_vl153);
fv rv_v192=f_sel(rv_v190,rv_v186,rv_v191,rv_vl153);
f_store(&P[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v192,rv_vl153);
}
t11+=(int)rv_vl153*1;
}
}
}
}
}
}
}
}

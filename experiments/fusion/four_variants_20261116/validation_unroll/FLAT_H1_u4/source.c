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
fv rv_v4=f_splat((float)(0.0f),rv_vl3);
f_store(&bn_sum[t5],4,rv_v4,rv_vl3);
}
t5+=(int)rv_vl3*1;
}
}
for(t4 = 0;t4 <= 15;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 3);t5 += 4){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl5=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v6=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7][t5][t9],4,rv_v6,rv_vl5);
}
t9+=(int)rv_vl5*1;
}
}
for(t9 = 0;t9 <= 63;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
for(t13 = (2 * t9) + (2 * t11);t13 <= (((2 * t9) + (2 * t11)) + 2);t13++){
{
t15 = 0;
while(t15<=(287)){
size_t rv_vl7=f_vl((size_t)(((287)-t15)/1+1));
{
fv rv_v8=f_load(&I[t7][t9][((((-38) * t9) + (16 * t11)) + t13) + t15],4,rv_vl7);
fv rv_v9=f_splat((float)(W[t5][t9][((-2) * t9) + t11][(((-2) * t9) - (2 * t11)) + t13]),rv_vl7);
fv rv_v10=f_mul(rv_v8,rv_v9,rv_vl7);
fv rv_v11=f_load(&O[t7][t5][t15],4,rv_vl7);
fv rv_v12=f_add(rv_v11,rv_v10,rv_vl7);
f_store(&O[t7][t5][t15],4,rv_v12,rv_vl7);
}
t15+=(int)rv_vl7*1;
}
}
}
}
}
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl13=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v14=f_load(&O[t7][t5][t9],4,rv_vl13);
fv rv_v15=f_splat((float)(0.0f),rv_vl13);
mv rv_v16=f_gt(rv_v14,rv_v15,rv_vl13);
fv rv_v17=f_sel(rv_v15,rv_v14,rv_v16,rv_vl13);
f_store(&R[t7][t5][t9],4,rv_v17,rv_vl13);
}
t9+=(int)rv_vl13*1;
}
}
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 15 * t9;
while(t11<=((15 * t9) + 15)){
size_t rv_vl18=f_vl((size_t)((((15 * t9) + 15)-t11)/1+1));
{
fv rv_v19=f_load(&R[t7][t5][(3 * t9) + t11],4,rv_vl18);
bn_sum[t5]=f_red(rv_v19,bn_sum[t5],rv_vl18);
}
t11+=(int)rv_vl18*1;
}
}
}
}
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl20=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v21=f_splat((float)(bias[t5 + 1]),rv_vl20);
f_store(&O[t7][t5 + 1][t9],4,rv_v21,rv_vl20);
}
t9+=(int)rv_vl20*1;
}
}
for(t9 = 0;t9 <= 63;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
for(t13 = (2 * t9) + (2 * t11);t13 <= (((2 * t9) + (2 * t11)) + 2);t13++){
{
t15 = 0;
while(t15<=(287)){
size_t rv_vl22=f_vl((size_t)(((287)-t15)/1+1));
{
fv rv_v23=f_load(&I[t7][t9][((((-38) * t9) + (16 * t11)) + t13) + t15],4,rv_vl22);
fv rv_v24=f_splat((float)(W[t5 + 1][t9][((-2) * t9) + t11][(((-2) * t9) - (2 * t11)) + t13]),rv_vl22);
fv rv_v25=f_mul(rv_v23,rv_v24,rv_vl22);
fv rv_v26=f_load(&O[t7][t5 + 1][t15],4,rv_vl22);
fv rv_v27=f_add(rv_v26,rv_v25,rv_vl22);
f_store(&O[t7][t5 + 1][t15],4,rv_v27,rv_vl22);
}
t15+=(int)rv_vl22*1;
}
}
}
}
}
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl28=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v29=f_load(&O[t7][t5 + 1][t9],4,rv_vl28);
fv rv_v30=f_splat((float)(0.0f),rv_vl28);
mv rv_v31=f_gt(rv_v29,rv_v30,rv_vl28);
fv rv_v32=f_sel(rv_v30,rv_v29,rv_v31,rv_vl28);
f_store(&R[t7][t5 + 1][t9],4,rv_v32,rv_vl28);
}
t9+=(int)rv_vl28*1;
}
}
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 15 * t9;
while(t11<=((15 * t9) + 15)){
size_t rv_vl33=f_vl((size_t)((((15 * t9) + 15)-t11)/1+1));
{
fv rv_v34=f_load(&R[t7][t5 + 1][(3 * t9) + t11],4,rv_vl33);
bn_sum[t5 + 1]=f_red(rv_v34,bn_sum[t5 + 1],rv_vl33);
}
t11+=(int)rv_vl33*1;
}
}
}
}
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl35=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v36=f_splat((float)(bias[t5 + 2]),rv_vl35);
f_store(&O[t7][t5 + 2][t9],4,rv_v36,rv_vl35);
}
t9+=(int)rv_vl35*1;
}
}
for(t9 = 0;t9 <= 63;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
for(t13 = (2 * t9) + (2 * t11);t13 <= (((2 * t9) + (2 * t11)) + 2);t13++){
{
t15 = 0;
while(t15<=(287)){
size_t rv_vl37=f_vl((size_t)(((287)-t15)/1+1));
{
fv rv_v38=f_load(&I[t7][t9][((((-38) * t9) + (16 * t11)) + t13) + t15],4,rv_vl37);
fv rv_v39=f_splat((float)(W[t5 + 2][t9][((-2) * t9) + t11][(((-2) * t9) - (2 * t11)) + t13]),rv_vl37);
fv rv_v40=f_mul(rv_v38,rv_v39,rv_vl37);
fv rv_v41=f_load(&O[t7][t5 + 2][t15],4,rv_vl37);
fv rv_v42=f_add(rv_v41,rv_v40,rv_vl37);
f_store(&O[t7][t5 + 2][t15],4,rv_v42,rv_vl37);
}
t15+=(int)rv_vl37*1;
}
}
}
}
}
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl43=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v44=f_load(&O[t7][t5 + 2][t9],4,rv_vl43);
fv rv_v45=f_splat((float)(0.0f),rv_vl43);
mv rv_v46=f_gt(rv_v44,rv_v45,rv_vl43);
fv rv_v47=f_sel(rv_v45,rv_v44,rv_v46,rv_vl43);
f_store(&R[t7][t5 + 2][t9],4,rv_v47,rv_vl43);
}
t9+=(int)rv_vl43*1;
}
}
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 15 * t9;
while(t11<=((15 * t9) + 15)){
size_t rv_vl48=f_vl((size_t)((((15 * t9) + 15)-t11)/1+1));
{
fv rv_v49=f_load(&R[t7][t5 + 2][(3 * t9) + t11],4,rv_vl48);
bn_sum[t5 + 2]=f_red(rv_v49,bn_sum[t5 + 2],rv_vl48);
}
t11+=(int)rv_vl48*1;
}
}
}
}
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl50=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v51=f_splat((float)(bias[t5 + 3]),rv_vl50);
f_store(&O[t7][t5 + 3][t9],4,rv_v51,rv_vl50);
}
t9+=(int)rv_vl50*1;
}
}
for(t9 = 0;t9 <= 63;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
for(t13 = (2 * t9) + (2 * t11);t13 <= (((2 * t9) + (2 * t11)) + 2);t13++){
{
t15 = 0;
while(t15<=(287)){
size_t rv_vl52=f_vl((size_t)(((287)-t15)/1+1));
{
fv rv_v53=f_load(&I[t7][t9][((((-38) * t9) + (16 * t11)) + t13) + t15],4,rv_vl52);
fv rv_v54=f_splat((float)(W[t5 + 3][t9][((-2) * t9) + t11][(((-2) * t9) - (2 * t11)) + t13]),rv_vl52);
fv rv_v55=f_mul(rv_v53,rv_v54,rv_vl52);
fv rv_v56=f_load(&O[t7][t5 + 3][t15],4,rv_vl52);
fv rv_v57=f_add(rv_v56,rv_v55,rv_vl52);
f_store(&O[t7][t5 + 3][t15],4,rv_v57,rv_vl52);
}
t15+=(int)rv_vl52*1;
}
}
}
}
}
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl58=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v59=f_load(&O[t7][t5 + 3][t9],4,rv_vl58);
fv rv_v60=f_splat((float)(0.0f),rv_vl58);
mv rv_v61=f_gt(rv_v59,rv_v60,rv_vl58);
fv rv_v62=f_sel(rv_v60,rv_v59,rv_v61,rv_vl58);
f_store(&R[t7][t5 + 3][t9],4,rv_v62,rv_vl58);
}
t9+=(int)rv_vl58*1;
}
}
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 15 * t9;
while(t11<=((15 * t9) + 15)){
size_t rv_vl63=f_vl((size_t)((((15 * t9) + 15)-t11)/1+1));
{
fv rv_v64=f_load(&R[t7][t5 + 3][(3 * t9) + t11],4,rv_vl63);
bn_sum[t5 + 3]=f_red(rv_v64,bn_sum[t5 + 3],rv_vl63);
}
t11+=(int)rv_vl63*1;
}
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl65=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v66=f_splat((float)(bias[t5]),rv_vl65);
f_store(&O[t7][t5][t9],4,rv_v66,rv_vl65);
}
t9+=(int)rv_vl65*1;
}
}
for(t9 = 0;t9 <= 63;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
for(t13 = (2 * t9) + (2 * t11);t13 <= (((2 * t9) + (2 * t11)) + 2);t13++){
{
t15 = 0;
while(t15<=(287)){
size_t rv_vl67=f_vl((size_t)(((287)-t15)/1+1));
{
fv rv_v68=f_load(&I[t7][t9][((((-38) * t9) + (16 * t11)) + t13) + t15],4,rv_vl67);
fv rv_v69=f_splat((float)(W[t5][t9][((-2) * t9) + t11][(((-2) * t9) - (2 * t11)) + t13]),rv_vl67);
fv rv_v70=f_mul(rv_v68,rv_v69,rv_vl67);
fv rv_v71=f_load(&O[t7][t5][t15],4,rv_vl67);
fv rv_v72=f_add(rv_v71,rv_v70,rv_vl67);
f_store(&O[t7][t5][t15],4,rv_v72,rv_vl67);
}
t15+=(int)rv_vl67*1;
}
}
}
}
}
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl73=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v74=f_load(&O[t7][t5][t9],4,rv_vl73);
fv rv_v75=f_splat((float)(0.0f),rv_vl73);
mv rv_v76=f_gt(rv_v74,rv_v75,rv_vl73);
fv rv_v77=f_sel(rv_v75,rv_v74,rv_v76,rv_vl73);
f_store(&R[t7][t5][t9],4,rv_v77,rv_vl73);
}
t9+=(int)rv_vl73*1;
}
}
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 15 * t9;
while(t11<=((15 * t9) + 15)){
size_t rv_vl78=f_vl((size_t)((((15 * t9) + 15)-t11)/1+1));
{
fv rv_v79=f_load(&R[t7][t5][(3 * t9) + t11],4,rv_vl78);
bn_sum[t5]=f_red(rv_v79,bn_sum[t5],rv_vl78);
}
t11+=(int)rv_vl78*1;
}
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl80=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v81=f_load(&bn_sum[t5],4,rv_vl80);
fv rv_v82=f_splat((float)(1.0f / 8192),rv_vl80);
fv rv_v83=f_mul(rv_v81,rv_v82,rv_vl80);
f_store(&bn_mean[t5],4,rv_v83,rv_vl80);
}
t5+=(int)rv_vl80*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl84=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v85=f_splat((float)(1.0f - 0.1f),rv_vl84);
fv rv_v86=f_load(&bn_running_mean[t5],4,rv_vl84);
fv rv_v87=f_mul(rv_v85,rv_v86,rv_vl84);
fv rv_v88=f_splat((float)(0.1f),rv_vl84);
fv rv_v89=f_load(&bn_mean[t5],4,rv_vl84);
fv rv_v90=f_mul(rv_v88,rv_v89,rv_vl84);
fv rv_v91=f_add(rv_v87,rv_v90,rv_vl84);
f_store(&bn_running_mean[t5],4,rv_v91,rv_vl84);
}
t5+=(int)rv_vl84*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 15 * t9;
while(t11<=((15 * t9) + 15)){
size_t rv_vl92=f_vl((size_t)((((15 * t9) + 15)-t11)/1+1));
{
fv rv_v93=f_load(&R[t7 - 31][t5][(3 * t9) + t11],4,rv_vl92);
fv rv_v94=f_splat((float)(bn_mean[t5]),rv_vl92);
fv rv_v95=f_sub(rv_v93,rv_v94,rv_vl92);
fv rv_v96=f_mul(rv_v95,rv_v95,rv_vl92);
bn_sqsum[t5]=f_red(rv_v96,bn_sqsum[t5],rv_vl92);
}
t11+=(int)rv_vl92*1;
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl97=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v98=f_load(&bn_sqsum[t5],4,rv_vl97);
fv rv_v99=f_splat((float)(1.0f / 8192),rv_vl97);
fv rv_v100=f_mul(rv_v98,rv_v99,rv_vl97);
f_store(&bn_var[t5],4,rv_v100,rv_vl97);
}
t5+=(int)rv_vl97*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

for(t4 = 0;t4 <= 7;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = 2 * t4;
while(t7<=((2 * t4) + 1)){
size_t rv_vl101=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v102=f_load(&R[0][t5][t7],4,rv_vl101);
fv rv_v103=f_splat((float)(bn_mean[t5]),rv_vl101);
fv rv_v104=f_sub(rv_v102,rv_v103,rv_vl101);
fv rv_v105=f_splat((float)(bn_invstd[0][t5]),rv_vl101);
fv rv_v106=f_mul(rv_v104,rv_v105,rv_vl101);
f_store(&Xnorm[0][t5][0][t7],4,rv_v106,rv_vl101);
fv rv_v107=f_splat((float)(bn_gamma[t5]),rv_vl101);
fv rv_v108=f_mul(rv_v107,rv_v106,rv_vl101);
fv rv_v109=f_splat((float)(bn_beta[t5]),rv_vl101);
fv rv_v110=f_add(rv_v108,rv_v109,rv_vl101);
f_store(&Y[0][t5][0][t7],4,rv_v110,rv_vl101);
}
t7+=(int)rv_vl101*1;
}
}
}
}
for(t4 = 0;t4 <= 7;t4++){
if(t4 >= 1){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
Xnorm[0][t5][2 * t4][0] = (R[0][t5][(18 * 2) * t4] - bn_mean[t5]) * bn_invstd[0][t5];
;
Y[0][t5][2 * t4][0] = (bn_gamma[t5] * Xnorm[0][t5][2 * t4][0]) + bn_beta[t5];
;
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl111=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v112=f_load(&R[0][t5][((18 * 2) * t4) + t9],4,rv_vl111);
fv rv_v113=f_splat((float)(bn_mean[t5]),rv_vl111);
fv rv_v114=f_sub(rv_v112,rv_v113,rv_vl111);
fv rv_v115=f_splat((float)(bn_invstd[0][t5]),rv_vl111);
fv rv_v116=f_mul(rv_v114,rv_v115,rv_vl111);
f_store(&Xnorm[0][t5][2 * t4][t9],4,rv_v116,rv_vl111);
fv rv_v117=f_splat((float)(bn_gamma[t5]),rv_vl111);
fv rv_v118=f_mul(rv_v117,rv_v116,rv_vl111);
fv rv_v119=f_splat((float)(bn_beta[t5]),rv_vl111);
fv rv_v120=f_add(rv_v118,rv_v119,rv_vl111);
f_store(&Y[0][t5][2 * t4][t9],4,rv_v120,rv_vl111);
}
t9+=(int)rv_vl111*1;
}
}
Xnorm[0][t5][(2 * t4) + 1][0] = (R[0][t5][18 * ((2 * t4) + 1)] - bn_mean[t5]) * bn_invstd[0][t5];
;
Y[0][t5][(2 * t4) + 1][0] = (bn_gamma[t5] * Xnorm[0][t5][(2 * t4) + 1][0]) + bn_beta[t5];
;
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl121=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v122=f_load(&R[0][t5][(18 * ((2 * t4) + 1)) + t9],4,rv_vl121);
fv rv_v123=f_splat((float)(bn_mean[t5]),rv_vl121);
fv rv_v124=f_sub(rv_v122,rv_v123,rv_vl121);
fv rv_v125=f_splat((float)(bn_invstd[0][t5]),rv_vl121);
fv rv_v126=f_mul(rv_v124,rv_v125,rv_vl121);
f_store(&Xnorm[0][t5][(2 * t4) + 1][t9],4,rv_v126,rv_vl121);
fv rv_v127=f_splat((float)(bn_gamma[t5]),rv_vl121);
fv rv_v128=f_mul(rv_v127,rv_v126,rv_vl121);
fv rv_v129=f_splat((float)(bn_beta[t5]),rv_vl121);
fv rv_v130=f_add(rv_v128,rv_v129,rv_vl121);
f_store(&Y[0][t5][(2 * t4) + 1][t9],4,rv_v130,rv_vl121);
}
{
int rv_saved134=t9;int rv_end132=t9+(int)rv_vl121-1;
for(int rv_odd131=t9+((t9%2)==0);rv_odd131<=rv_end132;){
size_t rv_vl133=f_vl((size_t)((rv_end132-rv_odd131)/2+1));t9=rv_odd131;
{
fv rv_v135=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl133);
fv rv_v136=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl133);
mv rv_v137=f_ge(rv_v135,rv_v136,rv_vl133);
fv rv_v138=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl133);
mv rv_v139=f_ge(rv_v135,rv_v138,rv_vl133);
mv rv_v140=m_and(rv_v137,rv_v139,rv_vl133);
fv rv_v141=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl133);
mv rv_v142=f_ge(rv_v135,rv_v141,rv_vl133);
mv rv_v143=m_and(rv_v140,rv_v142,rv_vl133);
iv rv_v144=i_splat((int32_t)(0),rv_vl133);
mv rv_v145=f_ge(rv_v136,rv_v138,rv_vl133);
mv rv_v146=f_ge(rv_v136,rv_v141,rv_vl133);
mv rv_v147=m_and(rv_v145,rv_v146,rv_vl133);
iv rv_v148=i_splat((int32_t)(2),rv_vl133);
mv rv_v149=f_ge(rv_v138,rv_v141,rv_vl133);
iv rv_v150=i_splat((int32_t)(1),rv_vl133);
iv rv_v151=i_splat((int32_t)(3),rv_vl133);
iv rv_v152=i_sel(rv_v151,rv_v150,rv_v149,rv_vl133);
iv rv_v153=i_sel(rv_v152,rv_v148,rv_v147,rv_vl133);
iv rv_v154=i_sel(rv_v153,rv_v144,rv_v143,rv_vl133);
i_store(&PoolIdx[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v154,rv_vl133);
}
rv_odd131+=2*(int)rv_vl133;}
t9=rv_saved134;
}
{
int rv_saved158=t9;int rv_end156=t9+(int)rv_vl121-1;
for(int rv_odd155=t9+((t9%2)==0);rv_odd155<=rv_end156;){
size_t rv_vl157=f_vl((size_t)((rv_end156-rv_odd155)/2+1));t9=rv_odd155;
{
fv rv_v159=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl157);
fv rv_v160=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl157);
mv rv_v161=f_ge(rv_v159,rv_v160,rv_vl157);
fv rv_v162=f_sel(rv_v160,rv_v159,rv_v161,rv_vl157);
fv rv_v163=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl157);
fv rv_v164=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl157);
mv rv_v165=f_ge(rv_v163,rv_v164,rv_vl157);
fv rv_v166=f_sel(rv_v164,rv_v163,rv_v165,rv_vl157);
mv rv_v167=f_ge(rv_v162,rv_v166,rv_vl157);
fv rv_v168=f_sel(rv_v166,rv_v162,rv_v167,rv_vl157);
f_store(&P[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v168,rv_vl157);
}
rv_odd155+=2*(int)rv_vl157;}
t9=rv_saved158;
}
t9+=(int)rv_vl121*1;
}
}
}
}
if(t4 == 0){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
Xnorm[0][t5][1][0] = (R[0][t5][18 * 1] - bn_mean[t5]) * bn_invstd[0][t5];
;
Y[0][t5][1][0] = (bn_gamma[t5] * Xnorm[0][t5][1][0]) + bn_beta[t5];
;
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl169=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v170=f_load(&R[0][t5][(18 * 1) + t9],4,rv_vl169);
fv rv_v171=f_splat((float)(bn_mean[t5]),rv_vl169);
fv rv_v172=f_sub(rv_v170,rv_v171,rv_vl169);
fv rv_v173=f_splat((float)(bn_invstd[0][t5]),rv_vl169);
fv rv_v174=f_mul(rv_v172,rv_v173,rv_vl169);
f_store(&Xnorm[0][t5][1][t9],4,rv_v174,rv_vl169);
fv rv_v175=f_splat((float)(bn_gamma[t5]),rv_vl169);
fv rv_v176=f_mul(rv_v175,rv_v174,rv_vl169);
fv rv_v177=f_splat((float)(bn_beta[t5]),rv_vl169);
fv rv_v178=f_add(rv_v176,rv_v177,rv_vl169);
f_store(&Y[0][t5][1][t9],4,rv_v178,rv_vl169);
}
{
int rv_saved182=t9;int rv_end180=t9+(int)rv_vl169-1;
for(int rv_odd179=t9+((t9%2)==0);rv_odd179<=rv_end180;){
size_t rv_vl181=f_vl((size_t)((rv_end180-rv_odd179)/2+1));t9=rv_odd179;
{
fv rv_v183=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl181);
fv rv_v184=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl181);
mv rv_v185=f_ge(rv_v183,rv_v184,rv_vl181);
fv rv_v186=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl181);
mv rv_v187=f_ge(rv_v183,rv_v186,rv_vl181);
mv rv_v188=m_and(rv_v185,rv_v187,rv_vl181);
fv rv_v189=f_load(&Y[0][t5][1][t9],8,rv_vl181);
mv rv_v190=f_ge(rv_v183,rv_v189,rv_vl181);
mv rv_v191=m_and(rv_v188,rv_v190,rv_vl181);
iv rv_v192=i_splat((int32_t)(0),rv_vl181);
mv rv_v193=f_ge(rv_v184,rv_v186,rv_vl181);
mv rv_v194=f_ge(rv_v184,rv_v189,rv_vl181);
mv rv_v195=m_and(rv_v193,rv_v194,rv_vl181);
iv rv_v196=i_splat((int32_t)(2),rv_vl181);
mv rv_v197=f_ge(rv_v186,rv_v189,rv_vl181);
iv rv_v198=i_splat((int32_t)(1),rv_vl181);
iv rv_v199=i_splat((int32_t)(3),rv_vl181);
iv rv_v200=i_sel(rv_v199,rv_v198,rv_v197,rv_vl181);
iv rv_v201=i_sel(rv_v200,rv_v196,rv_v195,rv_vl181);
iv rv_v202=i_sel(rv_v201,rv_v192,rv_v191,rv_vl181);
i_store(&PoolIdx[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v202,rv_vl181);
}
rv_odd179+=2*(int)rv_vl181;}
t9=rv_saved182;
}
{
int rv_saved206=t9;int rv_end204=t9+(int)rv_vl169-1;
for(int rv_odd203=t9+((t9%2)==0);rv_odd203<=rv_end204;){
size_t rv_vl205=f_vl((size_t)((rv_end204-rv_odd203)/2+1));t9=rv_odd203;
{
fv rv_v207=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl205);
fv rv_v208=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl205);
mv rv_v209=f_ge(rv_v207,rv_v208,rv_vl205);
fv rv_v210=f_sel(rv_v208,rv_v207,rv_v209,rv_vl205);
fv rv_v211=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl205);
fv rv_v212=f_load(&Y[0][t5][1][t9],8,rv_vl205);
mv rv_v213=f_ge(rv_v211,rv_v212,rv_vl205);
fv rv_v214=f_sel(rv_v212,rv_v211,rv_v213,rv_vl205);
mv rv_v215=f_ge(rv_v210,rv_v214,rv_vl205);
fv rv_v216=f_sel(rv_v214,rv_v210,rv_v215,rv_vl205);
f_store(&P[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v216,rv_vl205);
}
rv_odd203+=2*(int)rv_vl205;}
t9=rv_saved206;
}
t9+=(int)rv_vl169*1;
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl217=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v218=f_splat((float)(1.0f - 0.1f),rv_vl217);
fv rv_v219=f_load(&bn_running_var[t5],4,rv_vl217);
fv rv_v220=f_mul(rv_v218,rv_v219,rv_vl217);
fv rv_v221=f_splat((float)(0.1f),rv_vl217);
fv rv_v222=f_load(&bn_var[t5],4,rv_vl217);
fv rv_v223=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl217);
fv rv_v224=f_mul(rv_v222,rv_v223,rv_vl217);
fv rv_v225=f_mul(rv_v221,rv_v224,rv_vl217);
fv rv_v226=f_add(rv_v220,rv_v225,rv_vl217);
f_store(&bn_running_var[t5],4,rv_v226,rv_vl217);
}
t5+=(int)rv_vl217*1;
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
;
{
t9 = 0;
while(t9<=(15)){
size_t rv_vl227=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v228=f_load(&R[t7 - 62][t5][t9],4,rv_vl227);
fv rv_v229=f_splat((float)(bn_mean[t5]),rv_vl227);
fv rv_v230=f_sub(rv_v228,rv_v229,rv_vl227);
fv rv_v231=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl227);
fv rv_v232=f_mul(rv_v230,rv_v231,rv_vl227);
f_store(&Xnorm[t7 - 62][t5][0][t9],4,rv_v232,rv_vl227);
fv rv_v233=f_splat((float)(bn_gamma[t5]),rv_vl227);
fv rv_v234=f_mul(rv_v233,rv_v232,rv_vl227);
fv rv_v235=f_splat((float)(bn_beta[t5]),rv_vl227);
fv rv_v236=f_add(rv_v234,rv_v235,rv_vl227);
f_store(&Y[t7 - 62][t5][0][t9],4,rv_v236,rv_vl227);
}
t9+=(int)rv_vl227*1;
}
}
for(t9 = 1;t9 <= 15;t9++){
Xnorm[t7 - 62][t5][t9][0] = (R[t7 - 62][t5][18 * t9] - bn_mean[t5]) * bn_invstd[t7 - 62][t5];
;
Y[t7 - 62][t5][t9][0] = (bn_gamma[t5] * Xnorm[t7 - 62][t5][t9][0]) + bn_beta[t5];
;
{
t11 = 1;
while(t11<=(15)){
size_t rv_vl237=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v238=f_load(&R[t7 - 62][t5][(18 * t9) + t11],4,rv_vl237);
fv rv_v239=f_splat((float)(bn_mean[t5]),rv_vl237);
fv rv_v240=f_sub(rv_v238,rv_v239,rv_vl237);
fv rv_v241=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl237);
fv rv_v242=f_mul(rv_v240,rv_v241,rv_vl237);
f_store(&Xnorm[t7 - 62][t5][t9][t11],4,rv_v242,rv_vl237);
fv rv_v243=f_splat((float)(bn_gamma[t5]),rv_vl237);
fv rv_v244=f_mul(rv_v243,rv_v242,rv_vl237);
fv rv_v245=f_splat((float)(bn_beta[t5]),rv_vl237);
fv rv_v246=f_add(rv_v244,rv_v245,rv_vl237);
f_store(&Y[t7 - 62][t5][t9][t11],4,rv_v246,rv_vl237);
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved250=t11;int rv_end248=t11+(int)rv_vl237-1;
for(int rv_odd247=t11+((t11%2)==0);rv_odd247<=rv_end248;){
size_t rv_vl249=f_vl((size_t)((rv_end248-rv_odd247)/2+1));t11=rv_odd247;
{
fv rv_v251=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl249);
fv rv_v252=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl249);
mv rv_v253=f_ge(rv_v251,rv_v252,rv_vl249);
fv rv_v254=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl249);
mv rv_v255=f_ge(rv_v251,rv_v254,rv_vl249);
mv rv_v256=m_and(rv_v253,rv_v255,rv_vl249);
fv rv_v257=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl249);
mv rv_v258=f_ge(rv_v251,rv_v257,rv_vl249);
mv rv_v259=m_and(rv_v256,rv_v258,rv_vl249);
iv rv_v260=i_splat((int32_t)(0),rv_vl249);
mv rv_v261=f_ge(rv_v252,rv_v254,rv_vl249);
mv rv_v262=f_ge(rv_v252,rv_v257,rv_vl249);
mv rv_v263=m_and(rv_v261,rv_v262,rv_vl249);
iv rv_v264=i_splat((int32_t)(2),rv_vl249);
mv rv_v265=f_ge(rv_v254,rv_v257,rv_vl249);
iv rv_v266=i_splat((int32_t)(1),rv_vl249);
iv rv_v267=i_splat((int32_t)(3),rv_vl249);
iv rv_v268=i_sel(rv_v267,rv_v266,rv_v265,rv_vl249);
iv rv_v269=i_sel(rv_v268,rv_v264,rv_v263,rv_vl249);
iv rv_v270=i_sel(rv_v269,rv_v260,rv_v259,rv_vl249);
i_store(&PoolIdx[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v270,rv_vl249);
}
rv_odd247+=2*(int)rv_vl249;}
t11=rv_saved250;
}
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved274=t11;int rv_end272=t11+(int)rv_vl237-1;
for(int rv_odd271=t11+((t11%2)==0);rv_odd271<=rv_end272;){
size_t rv_vl273=f_vl((size_t)((rv_end272-rv_odd271)/2+1));t11=rv_odd271;
{
fv rv_v275=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl273);
fv rv_v276=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl273);
mv rv_v277=f_ge(rv_v275,rv_v276,rv_vl273);
fv rv_v278=f_sel(rv_v276,rv_v275,rv_v277,rv_vl273);
fv rv_v279=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl273);
fv rv_v280=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl273);
mv rv_v281=f_ge(rv_v279,rv_v280,rv_vl273);
fv rv_v282=f_sel(rv_v280,rv_v279,rv_v281,rv_vl273);
mv rv_v283=f_ge(rv_v278,rv_v282,rv_vl273);
fv rv_v284=f_sel(rv_v282,rv_v278,rv_v283,rv_vl273);
f_store(&P[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v284,rv_vl273);
}
rv_odd271+=2*(int)rv_vl273;}
t11=rv_saved274;
}
}
t11+=(int)rv_vl237*1;
}
}
}
}
}
}
}
}
}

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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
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
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl35=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v36=f_splat((float)(bias[t5]),rv_vl35);
f_store(&O[t7][t5][t9],4,rv_v36,rv_vl35);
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
fv rv_v39=f_splat((float)(W[t5][t9][((-2) * t9) + t11][(((-2) * t9) - (2 * t11)) + t13]),rv_vl37);
fv rv_v40=f_mul(rv_v38,rv_v39,rv_vl37);
fv rv_v41=f_load(&O[t7][t5][t15],4,rv_vl37);
fv rv_v42=f_add(rv_v41,rv_v40,rv_vl37);
f_store(&O[t7][t5][t15],4,rv_v42,rv_vl37);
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
fv rv_v44=f_load(&O[t7][t5][t9],4,rv_vl43);
fv rv_v45=f_splat((float)(0.0f),rv_vl43);
mv rv_v46=f_gt(rv_v44,rv_v45,rv_vl43);
fv rv_v47=f_sel(rv_v45,rv_v44,rv_v46,rv_vl43);
f_store(&R[t7][t5][t9],4,rv_v47,rv_vl43);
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
fv rv_v49=f_load(&R[t7][t5][(3 * t9) + t11],4,rv_vl48);
bn_sum[t5]=f_red(rv_v49,bn_sum[t5],rv_vl48);
}
t11+=(int)rv_vl48*1;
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
size_t rv_vl50=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v51=f_load(&bn_sum[t5],4,rv_vl50);
fv rv_v52=f_splat((float)(1.0f / 8192),rv_vl50);
fv rv_v53=f_mul(rv_v51,rv_v52,rv_vl50);
f_store(&bn_mean[t5],4,rv_v53,rv_vl50);
}
t5+=(int)rv_vl50*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl54=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v55=f_splat((float)(1.0f - 0.1f),rv_vl54);
fv rv_v56=f_load(&bn_running_mean[t5],4,rv_vl54);
fv rv_v57=f_mul(rv_v55,rv_v56,rv_vl54);
fv rv_v58=f_splat((float)(0.1f),rv_vl54);
fv rv_v59=f_load(&bn_mean[t5],4,rv_vl54);
fv rv_v60=f_mul(rv_v58,rv_v59,rv_vl54);
fv rv_v61=f_add(rv_v57,rv_v60,rv_vl54);
f_store(&bn_running_mean[t5],4,rv_v61,rv_vl54);
}
t5+=(int)rv_vl54*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 15 * t9;
while(t11<=((15 * t9) + 15)){
size_t rv_vl62=f_vl((size_t)((((15 * t9) + 15)-t11)/1+1));
{
fv rv_v63=f_load(&R[t7 - 31][t5][(3 * t9) + t11],4,rv_vl62);
fv rv_v64=f_splat((float)(bn_mean[t5]),rv_vl62);
fv rv_v65=f_sub(rv_v63,rv_v64,rv_vl62);
fv rv_v66=f_mul(rv_v65,rv_v65,rv_vl62);
bn_sqsum[t5]=f_red(rv_v66,bn_sqsum[t5],rv_vl62);
}
t11+=(int)rv_vl62*1;
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl67=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v68=f_load(&bn_sqsum[t5],4,rv_vl67);
fv rv_v69=f_splat((float)(1.0f / 8192),rv_vl67);
fv rv_v70=f_mul(rv_v68,rv_v69,rv_vl67);
f_store(&bn_var[t5],4,rv_v70,rv_vl67);
}
t5+=(int)rv_vl67*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  ;
}

for(t4 = 0;t4 <= 7;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(15)){
size_t rv_vl71=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v72=f_load(&R[0][t5][(18 * t7) + t9],4,rv_vl71);
fv rv_v73=f_splat((float)(bn_mean[t5]),rv_vl71);
fv rv_v74=f_sub(rv_v72,rv_v73,rv_vl71);
fv rv_v75=f_splat((float)(bn_invstd[0][t5]),rv_vl71);
fv rv_v76=f_mul(rv_v74,rv_v75,rv_vl71);
f_store(&Xnorm[0][t5][t7][t9],4,rv_v76,rv_vl71);
fv rv_v77=f_splat((float)(bn_gamma[t5]),rv_vl71);
fv rv_v78=f_mul(rv_v77,rv_v76,rv_vl71);
fv rv_v79=f_splat((float)(bn_beta[t5]),rv_vl71);
fv rv_v80=f_add(rv_v78,rv_v79,rv_vl71);
f_store(&Y[0][t5][t7][t9],4,rv_v80,rv_vl71);
}
t9+=(int)rv_vl71*1;
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl81=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v82=f_splat((float)(1.0f - 0.1f),rv_vl81);
fv rv_v83=f_load(&bn_running_var[t5],4,rv_vl81);
fv rv_v84=f_mul(rv_v82,rv_v83,rv_vl81);
fv rv_v85=f_splat((float)(0.1f),rv_vl81);
fv rv_v86=f_load(&bn_var[t5],4,rv_vl81);
fv rv_v87=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl81);
fv rv_v88=f_mul(rv_v86,rv_v87,rv_vl81);
fv rv_v89=f_mul(rv_v85,rv_v88,rv_vl81);
fv rv_v90=f_add(rv_v84,rv_v89,rv_vl81);
f_store(&bn_running_var[t5],4,rv_v90,rv_vl81);
}
t5+=(int)rv_vl81*1;
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
;
for(t9 = 0;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl91=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v92=f_load(&R[t7 - 62][t5][(18 * t9) + t11],4,rv_vl91);
fv rv_v93=f_splat((float)(bn_mean[t5]),rv_vl91);
fv rv_v94=f_sub(rv_v92,rv_v93,rv_vl91);
fv rv_v95=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl91);
fv rv_v96=f_mul(rv_v94,rv_v95,rv_vl91);
f_store(&Xnorm[t7 - 62][t5][t9][t11],4,rv_v96,rv_vl91);
fv rv_v97=f_splat((float)(bn_gamma[t5]),rv_vl91);
fv rv_v98=f_mul(rv_v97,rv_v96,rv_vl91);
fv rv_v99=f_splat((float)(bn_beta[t5]),rv_vl91);
fv rv_v100=f_add(rv_v98,rv_v99,rv_vl91);
f_store(&Y[t7 - 62][t5][t9][t11],4,rv_v100,rv_vl91);
}
t11+=(int)rv_vl91*1;
}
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
register int lbv;
register int ubv;
for(t8 = 0;t8 <= 1;t8++){
for(t9 = 0;t9 <= 31;t9++){
for(t11 = 0;t11 <= 63;t11++){
for(t13 = 0;t13 <= 7;t13++){
{
t15 = 4 * t8;
while(t15<=((4 * t8) + 3)){
size_t rv_vl101=f_vl((size_t)((((4 * t8) + 3)-t15)/1+1));
{
fv rv_v102=f_load(&Y[t9][t11][2 * t13][2 * t15],8,rv_vl101);
fv rv_v103=f_load(&Y[t9][t11][(2 * t13) + 1][2 * t15],8,rv_vl101);
mv rv_v104=f_ge(rv_v102,rv_v103,rv_vl101);
fv rv_v105=f_sel(rv_v103,rv_v102,rv_v104,rv_vl101);
fv rv_v106=f_load(&Y[t9][t11][2 * t13][(2 * t15) + 1],8,rv_vl101);
fv rv_v107=f_load(&Y[t9][t11][(2 * t13) + 1][(2 * t15) + 1],8,rv_vl101);
mv rv_v108=f_ge(rv_v106,rv_v107,rv_vl101);
fv rv_v109=f_sel(rv_v107,rv_v106,rv_v108,rv_vl101);
mv rv_v110=f_ge(rv_v105,rv_v109,rv_vl101);
fv rv_v111=f_sel(rv_v109,rv_v105,rv_v110,rv_vl101);
f_store(&P[t9][t11][t13][t15],4,rv_v111,rv_vl101);
fv rv_v112=f_load(&Y[t9][t11][2 * t13][2 * t15],8,rv_vl101);
fv rv_v113=f_load(&Y[t9][t11][(2 * t13) + 1][2 * t15],8,rv_vl101);
mv rv_v114=f_ge(rv_v112,rv_v113,rv_vl101);
fv rv_v115=f_load(&Y[t9][t11][2 * t13][(2 * t15) + 1],8,rv_vl101);
mv rv_v116=f_ge(rv_v112,rv_v115,rv_vl101);
mv rv_v117=m_and(rv_v114,rv_v116,rv_vl101);
fv rv_v118=f_load(&Y[t9][t11][(2 * t13) + 1][(2 * t15) + 1],8,rv_vl101);
mv rv_v119=f_ge(rv_v112,rv_v118,rv_vl101);
mv rv_v120=m_and(rv_v117,rv_v119,rv_vl101);
iv rv_v121=i_splat((int32_t)(0),rv_vl101);
mv rv_v122=f_ge(rv_v113,rv_v115,rv_vl101);
mv rv_v123=f_ge(rv_v113,rv_v118,rv_vl101);
mv rv_v124=m_and(rv_v122,rv_v123,rv_vl101);
iv rv_v125=i_splat((int32_t)(2),rv_vl101);
mv rv_v126=f_ge(rv_v115,rv_v118,rv_vl101);
iv rv_v127=i_splat((int32_t)(1),rv_vl101);
iv rv_v128=i_splat((int32_t)(3),rv_vl101);
iv rv_v129=i_sel(rv_v128,rv_v127,rv_v126,rv_vl101);
iv rv_v130=i_sel(rv_v129,rv_v125,rv_v124,rv_vl101);
iv rv_v131=i_sel(rv_v130,rv_v121,rv_v120,rv_vl101);
i_store(&PoolIdx[t9][t11][t13][t15],4,rv_v131,rv_vl101);
}
t15+=(int)rv_vl101*1;
}
}
}
}
}
}
}
}

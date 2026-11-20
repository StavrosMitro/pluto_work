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
{
t7 = 2 * t4;
while(t7<=((2 * t4) + 1)){
size_t rv_vl71=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v72=f_load(&R[0][t5][t7],4,rv_vl71);
fv rv_v73=f_splat((float)(bn_mean[t5]),rv_vl71);
fv rv_v74=f_sub(rv_v72,rv_v73,rv_vl71);
fv rv_v75=f_splat((float)(bn_invstd[0][t5]),rv_vl71);
fv rv_v76=f_mul(rv_v74,rv_v75,rv_vl71);
f_store(&Xnorm[0][t5][0][t7],4,rv_v76,rv_vl71);
fv rv_v77=f_splat((float)(bn_gamma[t5]),rv_vl71);
fv rv_v78=f_mul(rv_v77,rv_v76,rv_vl71);
fv rv_v79=f_splat((float)(bn_beta[t5]),rv_vl71);
fv rv_v80=f_add(rv_v78,rv_v79,rv_vl71);
f_store(&Y[0][t5][0][t7],4,rv_v80,rv_vl71);
}
t7+=(int)rv_vl71*1;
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
size_t rv_vl81=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v82=f_load(&R[0][t5][((18 * 2) * t4) + t9],4,rv_vl81);
fv rv_v83=f_splat((float)(bn_mean[t5]),rv_vl81);
fv rv_v84=f_sub(rv_v82,rv_v83,rv_vl81);
fv rv_v85=f_splat((float)(bn_invstd[0][t5]),rv_vl81);
fv rv_v86=f_mul(rv_v84,rv_v85,rv_vl81);
f_store(&Xnorm[0][t5][2 * t4][t9],4,rv_v86,rv_vl81);
fv rv_v87=f_splat((float)(bn_gamma[t5]),rv_vl81);
fv rv_v88=f_mul(rv_v87,rv_v86,rv_vl81);
fv rv_v89=f_splat((float)(bn_beta[t5]),rv_vl81);
fv rv_v90=f_add(rv_v88,rv_v89,rv_vl81);
f_store(&Y[0][t5][2 * t4][t9],4,rv_v90,rv_vl81);
}
t9+=(int)rv_vl81*1;
}
}
Xnorm[0][t5][(2 * t4) + 1][0] = (R[0][t5][18 * ((2 * t4) + 1)] - bn_mean[t5]) * bn_invstd[0][t5];
;
Y[0][t5][(2 * t4) + 1][0] = (bn_gamma[t5] * Xnorm[0][t5][(2 * t4) + 1][0]) + bn_beta[t5];
;
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl91=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v92=f_load(&R[0][t5][(18 * ((2 * t4) + 1)) + t9],4,rv_vl91);
fv rv_v93=f_splat((float)(bn_mean[t5]),rv_vl91);
fv rv_v94=f_sub(rv_v92,rv_v93,rv_vl91);
fv rv_v95=f_splat((float)(bn_invstd[0][t5]),rv_vl91);
fv rv_v96=f_mul(rv_v94,rv_v95,rv_vl91);
f_store(&Xnorm[0][t5][(2 * t4) + 1][t9],4,rv_v96,rv_vl91);
fv rv_v97=f_splat((float)(bn_gamma[t5]),rv_vl91);
fv rv_v98=f_mul(rv_v97,rv_v96,rv_vl91);
fv rv_v99=f_splat((float)(bn_beta[t5]),rv_vl91);
fv rv_v100=f_add(rv_v98,rv_v99,rv_vl91);
f_store(&Y[0][t5][(2 * t4) + 1][t9],4,rv_v100,rv_vl91);
}
{
int rv_saved104=t9;int rv_end102=t9+(int)rv_vl91-1;
for(int rv_odd101=t9+((t9%2)==0);rv_odd101<=rv_end102;){
size_t rv_vl103=f_vl((size_t)((rv_end102-rv_odd101)/2+1));t9=rv_odd101;
{
fv rv_v105=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl103);
fv rv_v106=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl103);
mv rv_v107=f_ge(rv_v105,rv_v106,rv_vl103);
fv rv_v108=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl103);
mv rv_v109=f_ge(rv_v105,rv_v108,rv_vl103);
mv rv_v110=m_and(rv_v107,rv_v109,rv_vl103);
fv rv_v111=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl103);
mv rv_v112=f_ge(rv_v105,rv_v111,rv_vl103);
mv rv_v113=m_and(rv_v110,rv_v112,rv_vl103);
iv rv_v114=i_splat((int32_t)(0),rv_vl103);
mv rv_v115=f_ge(rv_v106,rv_v108,rv_vl103);
mv rv_v116=f_ge(rv_v106,rv_v111,rv_vl103);
mv rv_v117=m_and(rv_v115,rv_v116,rv_vl103);
iv rv_v118=i_splat((int32_t)(2),rv_vl103);
mv rv_v119=f_ge(rv_v108,rv_v111,rv_vl103);
iv rv_v120=i_splat((int32_t)(1),rv_vl103);
iv rv_v121=i_splat((int32_t)(3),rv_vl103);
iv rv_v122=i_sel(rv_v121,rv_v120,rv_v119,rv_vl103);
iv rv_v123=i_sel(rv_v122,rv_v118,rv_v117,rv_vl103);
iv rv_v124=i_sel(rv_v123,rv_v114,rv_v113,rv_vl103);
i_store(&PoolIdx[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v124,rv_vl103);
}
rv_odd101+=2*(int)rv_vl103;}
t9=rv_saved104;
}
{
int rv_saved128=t9;int rv_end126=t9+(int)rv_vl91-1;
for(int rv_odd125=t9+((t9%2)==0);rv_odd125<=rv_end126;){
size_t rv_vl127=f_vl((size_t)((rv_end126-rv_odd125)/2+1));t9=rv_odd125;
{
fv rv_v129=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl127);
fv rv_v130=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl127);
mv rv_v131=f_ge(rv_v129,rv_v130,rv_vl127);
fv rv_v132=f_sel(rv_v130,rv_v129,rv_v131,rv_vl127);
fv rv_v133=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl127);
fv rv_v134=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl127);
mv rv_v135=f_ge(rv_v133,rv_v134,rv_vl127);
fv rv_v136=f_sel(rv_v134,rv_v133,rv_v135,rv_vl127);
mv rv_v137=f_ge(rv_v132,rv_v136,rv_vl127);
fv rv_v138=f_sel(rv_v136,rv_v132,rv_v137,rv_vl127);
f_store(&P[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v138,rv_vl127);
}
rv_odd125+=2*(int)rv_vl127;}
t9=rv_saved128;
}
t9+=(int)rv_vl91*1;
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
size_t rv_vl139=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v140=f_load(&R[0][t5][(18 * 1) + t9],4,rv_vl139);
fv rv_v141=f_splat((float)(bn_mean[t5]),rv_vl139);
fv rv_v142=f_sub(rv_v140,rv_v141,rv_vl139);
fv rv_v143=f_splat((float)(bn_invstd[0][t5]),rv_vl139);
fv rv_v144=f_mul(rv_v142,rv_v143,rv_vl139);
f_store(&Xnorm[0][t5][1][t9],4,rv_v144,rv_vl139);
fv rv_v145=f_splat((float)(bn_gamma[t5]),rv_vl139);
fv rv_v146=f_mul(rv_v145,rv_v144,rv_vl139);
fv rv_v147=f_splat((float)(bn_beta[t5]),rv_vl139);
fv rv_v148=f_add(rv_v146,rv_v147,rv_vl139);
f_store(&Y[0][t5][1][t9],4,rv_v148,rv_vl139);
}
{
int rv_saved152=t9;int rv_end150=t9+(int)rv_vl139-1;
for(int rv_odd149=t9+((t9%2)==0);rv_odd149<=rv_end150;){
size_t rv_vl151=f_vl((size_t)((rv_end150-rv_odd149)/2+1));t9=rv_odd149;
{
fv rv_v153=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl151);
fv rv_v154=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl151);
mv rv_v155=f_ge(rv_v153,rv_v154,rv_vl151);
fv rv_v156=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl151);
mv rv_v157=f_ge(rv_v153,rv_v156,rv_vl151);
mv rv_v158=m_and(rv_v155,rv_v157,rv_vl151);
fv rv_v159=f_load(&Y[0][t5][1][t9],8,rv_vl151);
mv rv_v160=f_ge(rv_v153,rv_v159,rv_vl151);
mv rv_v161=m_and(rv_v158,rv_v160,rv_vl151);
iv rv_v162=i_splat((int32_t)(0),rv_vl151);
mv rv_v163=f_ge(rv_v154,rv_v156,rv_vl151);
mv rv_v164=f_ge(rv_v154,rv_v159,rv_vl151);
mv rv_v165=m_and(rv_v163,rv_v164,rv_vl151);
iv rv_v166=i_splat((int32_t)(2),rv_vl151);
mv rv_v167=f_ge(rv_v156,rv_v159,rv_vl151);
iv rv_v168=i_splat((int32_t)(1),rv_vl151);
iv rv_v169=i_splat((int32_t)(3),rv_vl151);
iv rv_v170=i_sel(rv_v169,rv_v168,rv_v167,rv_vl151);
iv rv_v171=i_sel(rv_v170,rv_v166,rv_v165,rv_vl151);
iv rv_v172=i_sel(rv_v171,rv_v162,rv_v161,rv_vl151);
i_store(&PoolIdx[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v172,rv_vl151);
}
rv_odd149+=2*(int)rv_vl151;}
t9=rv_saved152;
}
{
int rv_saved176=t9;int rv_end174=t9+(int)rv_vl139-1;
for(int rv_odd173=t9+((t9%2)==0);rv_odd173<=rv_end174;){
size_t rv_vl175=f_vl((size_t)((rv_end174-rv_odd173)/2+1));t9=rv_odd173;
{
fv rv_v177=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl175);
fv rv_v178=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl175);
mv rv_v179=f_ge(rv_v177,rv_v178,rv_vl175);
fv rv_v180=f_sel(rv_v178,rv_v177,rv_v179,rv_vl175);
fv rv_v181=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl175);
fv rv_v182=f_load(&Y[0][t5][1][t9],8,rv_vl175);
mv rv_v183=f_ge(rv_v181,rv_v182,rv_vl175);
fv rv_v184=f_sel(rv_v182,rv_v181,rv_v183,rv_vl175);
mv rv_v185=f_ge(rv_v180,rv_v184,rv_vl175);
fv rv_v186=f_sel(rv_v184,rv_v180,rv_v185,rv_vl175);
f_store(&P[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v186,rv_vl175);
}
rv_odd173+=2*(int)rv_vl175;}
t9=rv_saved176;
}
t9+=(int)rv_vl139*1;
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl187=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v188=f_splat((float)(1.0f - 0.1f),rv_vl187);
fv rv_v189=f_load(&bn_running_var[t5],4,rv_vl187);
fv rv_v190=f_mul(rv_v188,rv_v189,rv_vl187);
fv rv_v191=f_splat((float)(0.1f),rv_vl187);
fv rv_v192=f_load(&bn_var[t5],4,rv_vl187);
fv rv_v193=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl187);
fv rv_v194=f_mul(rv_v192,rv_v193,rv_vl187);
fv rv_v195=f_mul(rv_v191,rv_v194,rv_vl187);
fv rv_v196=f_add(rv_v190,rv_v195,rv_vl187);
f_store(&bn_running_var[t5],4,rv_v196,rv_vl187);
}
t5+=(int)rv_vl187*1;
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
size_t rv_vl197=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v198=f_load(&R[t7 - 62][t5][t9],4,rv_vl197);
fv rv_v199=f_splat((float)(bn_mean[t5]),rv_vl197);
fv rv_v200=f_sub(rv_v198,rv_v199,rv_vl197);
fv rv_v201=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl197);
fv rv_v202=f_mul(rv_v200,rv_v201,rv_vl197);
f_store(&Xnorm[t7 - 62][t5][0][t9],4,rv_v202,rv_vl197);
fv rv_v203=f_splat((float)(bn_gamma[t5]),rv_vl197);
fv rv_v204=f_mul(rv_v203,rv_v202,rv_vl197);
fv rv_v205=f_splat((float)(bn_beta[t5]),rv_vl197);
fv rv_v206=f_add(rv_v204,rv_v205,rv_vl197);
f_store(&Y[t7 - 62][t5][0][t9],4,rv_v206,rv_vl197);
}
t9+=(int)rv_vl197*1;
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
size_t rv_vl207=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v208=f_load(&R[t7 - 62][t5][(18 * t9) + t11],4,rv_vl207);
fv rv_v209=f_splat((float)(bn_mean[t5]),rv_vl207);
fv rv_v210=f_sub(rv_v208,rv_v209,rv_vl207);
fv rv_v211=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl207);
fv rv_v212=f_mul(rv_v210,rv_v211,rv_vl207);
f_store(&Xnorm[t7 - 62][t5][t9][t11],4,rv_v212,rv_vl207);
fv rv_v213=f_splat((float)(bn_gamma[t5]),rv_vl207);
fv rv_v214=f_mul(rv_v213,rv_v212,rv_vl207);
fv rv_v215=f_splat((float)(bn_beta[t5]),rv_vl207);
fv rv_v216=f_add(rv_v214,rv_v215,rv_vl207);
f_store(&Y[t7 - 62][t5][t9][t11],4,rv_v216,rv_vl207);
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved220=t11;int rv_end218=t11+(int)rv_vl207-1;
for(int rv_odd217=t11+((t11%2)==0);rv_odd217<=rv_end218;){
size_t rv_vl219=f_vl((size_t)((rv_end218-rv_odd217)/2+1));t11=rv_odd217;
{
fv rv_v221=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl219);
fv rv_v222=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl219);
mv rv_v223=f_ge(rv_v221,rv_v222,rv_vl219);
fv rv_v224=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl219);
mv rv_v225=f_ge(rv_v221,rv_v224,rv_vl219);
mv rv_v226=m_and(rv_v223,rv_v225,rv_vl219);
fv rv_v227=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl219);
mv rv_v228=f_ge(rv_v221,rv_v227,rv_vl219);
mv rv_v229=m_and(rv_v226,rv_v228,rv_vl219);
iv rv_v230=i_splat((int32_t)(0),rv_vl219);
mv rv_v231=f_ge(rv_v222,rv_v224,rv_vl219);
mv rv_v232=f_ge(rv_v222,rv_v227,rv_vl219);
mv rv_v233=m_and(rv_v231,rv_v232,rv_vl219);
iv rv_v234=i_splat((int32_t)(2),rv_vl219);
mv rv_v235=f_ge(rv_v224,rv_v227,rv_vl219);
iv rv_v236=i_splat((int32_t)(1),rv_vl219);
iv rv_v237=i_splat((int32_t)(3),rv_vl219);
iv rv_v238=i_sel(rv_v237,rv_v236,rv_v235,rv_vl219);
iv rv_v239=i_sel(rv_v238,rv_v234,rv_v233,rv_vl219);
iv rv_v240=i_sel(rv_v239,rv_v230,rv_v229,rv_vl219);
i_store(&PoolIdx[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v240,rv_vl219);
}
rv_odd217+=2*(int)rv_vl219;}
t11=rv_saved220;
}
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved244=t11;int rv_end242=t11+(int)rv_vl207-1;
for(int rv_odd241=t11+((t11%2)==0);rv_odd241<=rv_end242;){
size_t rv_vl243=f_vl((size_t)((rv_end242-rv_odd241)/2+1));t11=rv_odd241;
{
fv rv_v245=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl243);
fv rv_v246=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl243);
mv rv_v247=f_ge(rv_v245,rv_v246,rv_vl243);
fv rv_v248=f_sel(rv_v246,rv_v245,rv_v247,rv_vl243);
fv rv_v249=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl243);
fv rv_v250=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl243);
mv rv_v251=f_ge(rv_v249,rv_v250,rv_vl243);
fv rv_v252=f_sel(rv_v250,rv_v249,rv_v251,rv_vl243);
mv rv_v253=f_ge(rv_v248,rv_v252,rv_vl243);
fv rv_v254=f_sel(rv_v252,rv_v248,rv_v253,rv_vl243);
f_store(&P[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v254,rv_vl243);
}
rv_odd241+=2*(int)rv_vl243;}
t11=rv_saved244;
}
}
t11+=(int)rv_vl207*1;
}
}
}
}
}
}
}
}
}

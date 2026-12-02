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
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 1);t9 += 2){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl5=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v6=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7][t5][t9][t11],4,rv_v6,rv_vl5);
}
t11+=(int)rv_vl5*1;
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl7=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v8=f_splat((float)(bias[t5]),rv_vl7);
f_store(&O[t7][t5][t9 + 1][t11],4,rv_v8,rv_vl7);
}
t11+=(int)rv_vl7*1;
}
}
for(t11 = 0;t11 <= 63;t11++){
for(t13 = 2 * t11;t13 <= ((2 * t11) + 2);t13++){
for(t15 = (2 * t11) + (2 * t13);t15 <= (((2 * t11) + (2 * t13)) + 2);t15++){
{
t17 = 0;
while(t17<=(15)){
size_t rv_vl9=f_vl((size_t)(((15)-t17)/1+1));
{
fv rv_v10=f_load(&I[t7][t11][(t9 - (2 * t11)) + t13][((((-2) * t11) - (2 * t13)) + t15) + t17],4,rv_vl9);
fv rv_v11=f_splat((float)(W[t5][t11][((-2) * t11) + t13][(((-2) * t11) - (2 * t13)) + t15]),rv_vl9);
fv rv_v12=f_mul(rv_v10,rv_v11,rv_vl9);
fv rv_v13=f_load(&O[t7][t5][t9][t17],4,rv_vl9);
fv rv_v14=f_add(rv_v13,rv_v12,rv_vl9);
f_store(&O[t7][t5][t9][t17],4,rv_v14,rv_vl9);
fv rv_v15=f_load(&I[t7][t11][((t9 + 1) - (2 * t11)) + t13][((((-2) * t11) - (2 * t13)) + t15) + t17],4,rv_vl9);
fv rv_v16=f_splat((float)(W[t5][t11][((-2) * t11) + t13][(((-2) * t11) - (2 * t13)) + t15]),rv_vl9);
fv rv_v17=f_mul(rv_v15,rv_v16,rv_vl9);
fv rv_v18=f_load(&O[t7][t5][t9 + 1][t17],4,rv_vl9);
fv rv_v19=f_add(rv_v18,rv_v17,rv_vl9);
f_store(&O[t7][t5][t9 + 1][t17],4,rv_v19,rv_vl9);
}
t17+=(int)rv_vl9*1;
}
}
}
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl20=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v21=f_load(&O[t7][t5][t9][t11],4,rv_vl20);
fv rv_v22=f_splat((float)(0.0f),rv_vl20);
mv rv_v23=f_gt(rv_v21,rv_v22,rv_vl20);
fv rv_v24=f_sel(rv_v22,rv_v21,rv_v23,rv_vl20);
f_store(&R[t7][t5][t9][t11],4,rv_v24,rv_vl20);
bn_sum[t5]=f_red(rv_v24,bn_sum[t5],rv_vl20);
}
t11+=(int)rv_vl20*1;
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl25=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v26=f_load(&O[t7][t5][t9 + 1][t11],4,rv_vl25);
fv rv_v27=f_splat((float)(0.0f),rv_vl25);
mv rv_v28=f_gt(rv_v26,rv_v27,rv_vl25);
fv rv_v29=f_sel(rv_v27,rv_v26,rv_v28,rv_vl25);
f_store(&R[t7][t5][t9 + 1][t11],4,rv_v29,rv_vl25);
bn_sum[t5]=f_red(rv_v29,bn_sum[t5],rv_vl25);
}
t11+=(int)rv_vl25*1;
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl30=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v31=f_splat((float)(bias[t5]),rv_vl30);
f_store(&O[t7][t5][t9][t11],4,rv_v31,rv_vl30);
}
t11+=(int)rv_vl30*1;
}
}
for(t11 = 0;t11 <= 63;t11++){
for(t13 = 2 * t11;t13 <= ((2 * t11) + 2);t13++){
for(t15 = (2 * t11) + (2 * t13);t15 <= (((2 * t11) + (2 * t13)) + 2);t15++){
{
t17 = 0;
while(t17<=(15)){
size_t rv_vl32=f_vl((size_t)(((15)-t17)/1+1));
{
fv rv_v33=f_load(&I[t7][t11][(t9 - (2 * t11)) + t13][((((-2) * t11) - (2 * t13)) + t15) + t17],4,rv_vl32);
fv rv_v34=f_splat((float)(W[t5][t11][((-2) * t11) + t13][(((-2) * t11) - (2 * t13)) + t15]),rv_vl32);
fv rv_v35=f_mul(rv_v33,rv_v34,rv_vl32);
fv rv_v36=f_load(&O[t7][t5][t9][t17],4,rv_vl32);
fv rv_v37=f_add(rv_v36,rv_v35,rv_vl32);
f_store(&O[t7][t5][t9][t17],4,rv_v37,rv_vl32);
}
t17+=(int)rv_vl32*1;
}
}
}
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl38=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v39=f_load(&O[t7][t5][t9][t11],4,rv_vl38);
fv rv_v40=f_splat((float)(0.0f),rv_vl38);
mv rv_v41=f_gt(rv_v39,rv_v40,rv_vl38);
fv rv_v42=f_sel(rv_v40,rv_v39,rv_v41,rv_vl38);
f_store(&R[t7][t5][t9][t11],4,rv_v42,rv_vl38);
bn_sum[t5]=f_red(rv_v42,bn_sum[t5],rv_vl38);
}
t11+=(int)rv_vl38*1;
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
size_t rv_vl43=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v44=f_load(&bn_sum[t5],4,rv_vl43);
fv rv_v45=f_splat((float)(1.0f / 8192),rv_vl43);
fv rv_v46=f_mul(rv_v44,rv_v45,rv_vl43);
f_store(&bn_mean[t5],4,rv_v46,rv_vl43);
}
t5+=(int)rv_vl43*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl47=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v48=f_splat((float)(1.0f - 0.1f),rv_vl47);
fv rv_v49=f_load(&bn_running_mean[t5],4,rv_vl47);
fv rv_v50=f_mul(rv_v48,rv_v49,rv_vl47);
fv rv_v51=f_splat((float)(0.1f),rv_vl47);
fv rv_v52=f_load(&bn_mean[t5],4,rv_vl47);
fv rv_v53=f_mul(rv_v51,rv_v52,rv_vl47);
fv rv_v54=f_add(rv_v50,rv_v53,rv_vl47);
f_store(&bn_running_mean[t5],4,rv_v54,rv_vl47);
}
t5+=(int)rv_vl47*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
for(t9 = 15;t9 <= 30;t9++){
{
t11 = 15;
while(t11<=(30)){
size_t rv_vl55=f_vl((size_t)(((30)-t11)/1+1));
{
fv rv_v56=f_load(&R[t7 - 31][t5][t9 - 15][t11 - 15],4,rv_vl55);
fv rv_v57=f_splat((float)(bn_mean[t5]),rv_vl55);
fv rv_v58=f_sub(rv_v56,rv_v57,rv_vl55);
fv rv_v59=f_mul(rv_v58,rv_v58,rv_vl55);
bn_sqsum[t5]=f_red(rv_v59,bn_sqsum[t5],rv_vl55);
}
t11+=(int)rv_vl55*1;
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl60=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v61=f_load(&bn_sqsum[t5],4,rv_vl60);
fv rv_v62=f_splat((float)(1.0f / 8192),rv_vl60);
fv rv_v63=f_mul(rv_v61,rv_v62,rv_vl60);
f_store(&bn_var[t5],4,rv_v63,rv_vl60);
}
t5+=(int)rv_vl60*1;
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
size_t rv_vl64=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v65=f_load(&R[0][t5][0][0],1024,rv_vl64);
fv rv_v66=f_load(&bn_mean[t5],4,rv_vl64);
fv rv_v67=f_sub(rv_v65,rv_v66,rv_vl64);
fv rv_v68=f_load(&bn_invstd[0][t5],4,rv_vl64);
fv rv_v69=f_mul(rv_v67,rv_v68,rv_vl64);
f_store(&Xnorm[0][t5][0][0],1024,rv_v69,rv_vl64);
}
t5+=(int)rv_vl64*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl70=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v71=f_load(&bn_gamma[t5],4,rv_vl70);
fv rv_v72=f_load(&Xnorm[0][t5][0][0],1024,rv_vl70);
fv rv_v73=f_mul(rv_v71,rv_v72,rv_vl70);
fv rv_v74=f_load(&bn_beta[t5],4,rv_vl70);
fv rv_v75=f_add(rv_v73,rv_v74,rv_vl70);
f_store(&Y[0][t5][0][0],1024,rv_v75,rv_vl70);
}
t5+=(int)rv_vl70*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl76=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v77=f_splat((float)(1.0f - 0.1f),rv_vl76);
fv rv_v78=f_load(&bn_running_var[t5],4,rv_vl76);
fv rv_v79=f_mul(rv_v77,rv_v78,rv_vl76);
fv rv_v80=f_splat((float)(0.1f),rv_vl76);
fv rv_v81=f_load(&bn_var[t5],4,rv_vl76);
fv rv_v82=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl76);
fv rv_v83=f_mul(rv_v81,rv_v82,rv_vl76);
fv rv_v84=f_mul(rv_v80,rv_v83,rv_vl76);
fv rv_v85=f_add(rv_v79,rv_v84,rv_vl76);
f_store(&bn_running_var[t5],4,rv_v85,rv_vl76);
}
t5+=(int)rv_vl76*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl86=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v87=f_load(&R[0][t5][0][t7 - 30],4,rv_vl86);
fv rv_v88=f_splat((float)(bn_mean[t5]),rv_vl86);
fv rv_v89=f_sub(rv_v87,rv_v88,rv_vl86);
fv rv_v90=f_splat((float)(bn_invstd[0][t5]),rv_vl86);
fv rv_v91=f_mul(rv_v89,rv_v90,rv_vl86);
f_store(&Xnorm[0][t5][0][t7 - 30],4,rv_v91,rv_vl86);
fv rv_v92=f_splat((float)(bn_gamma[t5]),rv_vl86);
fv rv_v93=f_mul(rv_v92,rv_v91,rv_vl86);
fv rv_v94=f_splat((float)(bn_beta[t5]),rv_vl86);
fv rv_v95=f_add(rv_v93,rv_v94,rv_vl86);
f_store(&Y[0][t5][0][t7 - 30],4,rv_v95,rv_vl86);
}
t7+=(int)rv_vl86*1;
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
size_t rv_vl96=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v97=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl96);
fv rv_v98=f_splat((float)(bn_mean[t5]),rv_vl96);
fv rv_v99=f_sub(rv_v97,rv_v98,rv_vl96);
fv rv_v100=f_splat((float)(bn_invstd[0][t5]),rv_vl96);
fv rv_v101=f_mul(rv_v99,rv_v100,rv_vl96);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v101,rv_vl96);
fv rv_v102=f_splat((float)(bn_gamma[t5]),rv_vl96);
fv rv_v103=f_mul(rv_v102,rv_v101,rv_vl96);
fv rv_v104=f_splat((float)(bn_beta[t5]),rv_vl96);
fv rv_v105=f_add(rv_v103,rv_v104,rv_vl96);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v105,rv_vl96);
}
t9+=(int)rv_vl96*1;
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
size_t rv_vl106=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v107=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl106);
fv rv_v108=f_splat((float)(bn_mean[t5]),rv_vl106);
fv rv_v109=f_sub(rv_v107,rv_v108,rv_vl106);
fv rv_v110=f_splat((float)(bn_invstd[0][t5]),rv_vl106);
fv rv_v111=f_mul(rv_v109,rv_v110,rv_vl106);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v111,rv_vl106);
fv rv_v112=f_splat((float)(bn_gamma[t5]),rv_vl106);
fv rv_v113=f_mul(rv_v112,rv_v111,rv_vl106);
fv rv_v114=f_splat((float)(bn_beta[t5]),rv_vl106);
fv rv_v115=f_add(rv_v113,rv_v114,rv_vl106);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v115,rv_vl106);
}
t9+=(int)rv_vl106*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl116=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v117=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl116);
fv rv_v118=f_splat((float)(bn_mean[t5]),rv_vl116);
fv rv_v119=f_sub(rv_v117,rv_v118,rv_vl116);
fv rv_v120=f_splat((float)(bn_invstd[0][t5]),rv_vl116);
fv rv_v121=f_mul(rv_v119,rv_v120,rv_vl116);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v121,rv_vl116);
fv rv_v122=f_splat((float)(bn_gamma[t5]),rv_vl116);
fv rv_v123=f_mul(rv_v122,rv_v121,rv_vl116);
fv rv_v124=f_splat((float)(bn_beta[t5]),rv_vl116);
fv rv_v125=f_add(rv_v123,rv_v124,rv_vl116);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v125,rv_vl116);
fv rv_v126=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl116);
fv rv_v127=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl116);
mv rv_v128=f_ge(rv_v126,rv_v127,rv_vl116);
fv rv_v129=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl116);
mv rv_v130=f_ge(rv_v126,rv_v129,rv_vl116);
mv rv_v131=m_and(rv_v128,rv_v130,rv_vl116);
fv rv_v132=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl116);
mv rv_v133=f_ge(rv_v126,rv_v132,rv_vl116);
mv rv_v134=m_and(rv_v131,rv_v133,rv_vl116);
iv rv_v135=i_splat((int32_t)(0),rv_vl116);
mv rv_v136=f_ge(rv_v127,rv_v129,rv_vl116);
mv rv_v137=f_ge(rv_v127,rv_v132,rv_vl116);
mv rv_v138=m_and(rv_v136,rv_v137,rv_vl116);
iv rv_v139=i_splat((int32_t)(2),rv_vl116);
mv rv_v140=f_ge(rv_v129,rv_v132,rv_vl116);
iv rv_v141=i_splat((int32_t)(1),rv_vl116);
iv rv_v142=i_splat((int32_t)(3),rv_vl116);
iv rv_v143=i_sel(rv_v142,rv_v141,rv_v140,rv_vl116);
iv rv_v144=i_sel(rv_v143,rv_v139,rv_v138,rv_vl116);
iv rv_v145=i_sel(rv_v144,rv_v135,rv_v134,rv_vl116);
i_store(&PoolIdx[0][t5][t7 - 38][t9 - 38],4,rv_v145,rv_vl116);
fv rv_v146=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl116);
fv rv_v147=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl116);
mv rv_v148=f_ge(rv_v146,rv_v147,rv_vl116);
fv rv_v149=f_sel(rv_v147,rv_v146,rv_v148,rv_vl116);
fv rv_v150=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl116);
fv rv_v151=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl116);
mv rv_v152=f_ge(rv_v150,rv_v151,rv_vl116);
fv rv_v153=f_sel(rv_v151,rv_v150,rv_v152,rv_vl116);
mv rv_v154=f_ge(rv_v149,rv_v153,rv_vl116);
fv rv_v155=f_sel(rv_v153,rv_v149,rv_v154,rv_vl116);
f_store(&P[0][t5][t7 - 38][t9 - 38],4,rv_v155,rv_vl116);
}
t9+=(int)rv_vl116*1;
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
size_t rv_vl156=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v157=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl156);
fv rv_v158=f_splat((float)(bn_mean[t5]),rv_vl156);
fv rv_v159=f_sub(rv_v157,rv_v158,rv_vl156);
fv rv_v160=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl156);
fv rv_v161=f_mul(rv_v159,rv_v160,rv_vl156);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v161,rv_vl156);
fv rv_v162=f_splat((float)(bn_gamma[t5]),rv_vl156);
fv rv_v163=f_mul(rv_v162,rv_v161,rv_vl156);
fv rv_v164=f_splat((float)(bn_beta[t5]),rv_vl156);
fv rv_v165=f_add(rv_v163,rv_v164,rv_vl156);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v165,rv_vl156);
}
t11+=(int)rv_vl156*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl166=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v167=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl166);
fv rv_v168=f_splat((float)(bn_mean[t5]),rv_vl166);
fv rv_v169=f_sub(rv_v167,rv_v168,rv_vl166);
fv rv_v170=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl166);
fv rv_v171=f_mul(rv_v169,rv_v170,rv_vl166);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v171,rv_vl166);
fv rv_v172=f_splat((float)(bn_gamma[t5]),rv_vl166);
fv rv_v173=f_mul(rv_v172,rv_v171,rv_vl166);
fv rv_v174=f_splat((float)(bn_beta[t5]),rv_vl166);
fv rv_v175=f_add(rv_v173,rv_v174,rv_vl166);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v175,rv_vl166);
}
t11+=(int)rv_vl166*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl176=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v177=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl176);
fv rv_v178=f_splat((float)(bn_mean[t5]),rv_vl176);
fv rv_v179=f_sub(rv_v177,rv_v178,rv_vl176);
fv rv_v180=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl176);
fv rv_v181=f_mul(rv_v179,rv_v180,rv_vl176);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v181,rv_vl176);
fv rv_v182=f_splat((float)(bn_gamma[t5]),rv_vl176);
fv rv_v183=f_mul(rv_v182,rv_v181,rv_vl176);
fv rv_v184=f_splat((float)(bn_beta[t5]),rv_vl176);
fv rv_v185=f_add(rv_v183,rv_v184,rv_vl176);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v185,rv_vl176);
fv rv_v186=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl176);
fv rv_v187=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl176);
mv rv_v188=f_ge(rv_v186,rv_v187,rv_vl176);
fv rv_v189=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl176);
mv rv_v190=f_ge(rv_v186,rv_v189,rv_vl176);
mv rv_v191=m_and(rv_v188,rv_v190,rv_vl176);
fv rv_v192=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl176);
mv rv_v193=f_ge(rv_v186,rv_v192,rv_vl176);
mv rv_v194=m_and(rv_v191,rv_v193,rv_vl176);
iv rv_v195=i_splat((int32_t)(0),rv_vl176);
mv rv_v196=f_ge(rv_v187,rv_v189,rv_vl176);
mv rv_v197=f_ge(rv_v187,rv_v192,rv_vl176);
mv rv_v198=m_and(rv_v196,rv_v197,rv_vl176);
iv rv_v199=i_splat((int32_t)(2),rv_vl176);
mv rv_v200=f_ge(rv_v189,rv_v192,rv_vl176);
iv rv_v201=i_splat((int32_t)(1),rv_vl176);
iv rv_v202=i_splat((int32_t)(3),rv_vl176);
iv rv_v203=i_sel(rv_v202,rv_v201,rv_v200,rv_vl176);
iv rv_v204=i_sel(rv_v203,rv_v199,rv_v198,rv_vl176);
iv rv_v205=i_sel(rv_v204,rv_v195,rv_v194,rv_vl176);
i_store(&PoolIdx[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v205,rv_vl176);
fv rv_v206=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl176);
fv rv_v207=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl176);
mv rv_v208=f_ge(rv_v206,rv_v207,rv_vl176);
fv rv_v209=f_sel(rv_v207,rv_v206,rv_v208,rv_vl176);
fv rv_v210=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl176);
fv rv_v211=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl176);
mv rv_v212=f_ge(rv_v210,rv_v211,rv_vl176);
fv rv_v213=f_sel(rv_v211,rv_v210,rv_v212,rv_vl176);
mv rv_v214=f_ge(rv_v209,rv_v213,rv_vl176);
fv rv_v215=f_sel(rv_v213,rv_v209,rv_v214,rv_vl176);
f_store(&P[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v215,rv_vl176);
}
t11+=(int)rv_vl176*1;
}
}
}
}
}
}
}
}
}

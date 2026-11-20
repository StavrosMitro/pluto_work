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
for(t9 = 0;t9 <= (15 - 3);t9 += 4){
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
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl9=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v10=f_splat((float)(bias[t5]),rv_vl9);
f_store(&O[t7][t5][t9 + 2][t11],4,rv_v10,rv_vl9);
}
t11+=(int)rv_vl9*1;
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl11=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v12=f_splat((float)(bias[t5]),rv_vl11);
f_store(&O[t7][t5][t9 + 3][t11],4,rv_v12,rv_vl11);
}
t11+=(int)rv_vl11*1;
}
}
for(t11 = 0;t11 <= 63;t11++){
for(t13 = 2 * t11;t13 <= ((2 * t11) + 2);t13++){
for(t15 = (2 * t11) + (2 * t13);t15 <= (((2 * t11) + (2 * t13)) + 2);t15++){
{
t17 = 0;
while(t17<=(15)){
size_t rv_vl13=f_vl((size_t)(((15)-t17)/1+1));
{
fv rv_v14=f_load(&I[t7][t11][(t9 - (2 * t11)) + t13][((((-2) * t11) - (2 * t13)) + t15) + t17],4,rv_vl13);
fv rv_v15=f_splat((float)(W[t5][t11][((-2) * t11) + t13][(((-2) * t11) - (2 * t13)) + t15]),rv_vl13);
fv rv_v16=f_mul(rv_v14,rv_v15,rv_vl13);
fv rv_v17=f_load(&O[t7][t5][t9][t17],4,rv_vl13);
fv rv_v18=f_add(rv_v17,rv_v16,rv_vl13);
f_store(&O[t7][t5][t9][t17],4,rv_v18,rv_vl13);
fv rv_v19=f_load(&I[t7][t11][((t9 + 1) - (2 * t11)) + t13][((((-2) * t11) - (2 * t13)) + t15) + t17],4,rv_vl13);
fv rv_v20=f_splat((float)(W[t5][t11][((-2) * t11) + t13][(((-2) * t11) - (2 * t13)) + t15]),rv_vl13);
fv rv_v21=f_mul(rv_v19,rv_v20,rv_vl13);
fv rv_v22=f_load(&O[t7][t5][t9 + 1][t17],4,rv_vl13);
fv rv_v23=f_add(rv_v22,rv_v21,rv_vl13);
f_store(&O[t7][t5][t9 + 1][t17],4,rv_v23,rv_vl13);
fv rv_v24=f_load(&I[t7][t11][((t9 + 2) - (2 * t11)) + t13][((((-2) * t11) - (2 * t13)) + t15) + t17],4,rv_vl13);
fv rv_v25=f_splat((float)(W[t5][t11][((-2) * t11) + t13][(((-2) * t11) - (2 * t13)) + t15]),rv_vl13);
fv rv_v26=f_mul(rv_v24,rv_v25,rv_vl13);
fv rv_v27=f_load(&O[t7][t5][t9 + 2][t17],4,rv_vl13);
fv rv_v28=f_add(rv_v27,rv_v26,rv_vl13);
f_store(&O[t7][t5][t9 + 2][t17],4,rv_v28,rv_vl13);
fv rv_v29=f_load(&I[t7][t11][((t9 + 3) - (2 * t11)) + t13][((((-2) * t11) - (2 * t13)) + t15) + t17],4,rv_vl13);
fv rv_v30=f_splat((float)(W[t5][t11][((-2) * t11) + t13][(((-2) * t11) - (2 * t13)) + t15]),rv_vl13);
fv rv_v31=f_mul(rv_v29,rv_v30,rv_vl13);
fv rv_v32=f_load(&O[t7][t5][t9 + 3][t17],4,rv_vl13);
fv rv_v33=f_add(rv_v32,rv_v31,rv_vl13);
f_store(&O[t7][t5][t9 + 3][t17],4,rv_v33,rv_vl13);
}
t17+=(int)rv_vl13*1;
}
}
}
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl34=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v35=f_load(&O[t7][t5][t9][t11],4,rv_vl34);
fv rv_v36=f_splat((float)(0.0f),rv_vl34);
mv rv_v37=f_gt(rv_v35,rv_v36,rv_vl34);
fv rv_v38=f_sel(rv_v36,rv_v35,rv_v37,rv_vl34);
f_store(&R[t7][t5][t9][t11],4,rv_v38,rv_vl34);
bn_sum[t5]=f_red(rv_v38,bn_sum[t5],rv_vl34);
}
t11+=(int)rv_vl34*1;
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl39=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v40=f_load(&O[t7][t5][t9 + 1][t11],4,rv_vl39);
fv rv_v41=f_splat((float)(0.0f),rv_vl39);
mv rv_v42=f_gt(rv_v40,rv_v41,rv_vl39);
fv rv_v43=f_sel(rv_v41,rv_v40,rv_v42,rv_vl39);
f_store(&R[t7][t5][t9 + 1][t11],4,rv_v43,rv_vl39);
bn_sum[t5]=f_red(rv_v43,bn_sum[t5],rv_vl39);
}
t11+=(int)rv_vl39*1;
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl44=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v45=f_load(&O[t7][t5][t9 + 2][t11],4,rv_vl44);
fv rv_v46=f_splat((float)(0.0f),rv_vl44);
mv rv_v47=f_gt(rv_v45,rv_v46,rv_vl44);
fv rv_v48=f_sel(rv_v46,rv_v45,rv_v47,rv_vl44);
f_store(&R[t7][t5][t9 + 2][t11],4,rv_v48,rv_vl44);
bn_sum[t5]=f_red(rv_v48,bn_sum[t5],rv_vl44);
}
t11+=(int)rv_vl44*1;
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl49=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v50=f_load(&O[t7][t5][t9 + 3][t11],4,rv_vl49);
fv rv_v51=f_splat((float)(0.0f),rv_vl49);
mv rv_v52=f_gt(rv_v50,rv_v51,rv_vl49);
fv rv_v53=f_sel(rv_v51,rv_v50,rv_v52,rv_vl49);
f_store(&R[t7][t5][t9 + 3][t11],4,rv_v53,rv_vl49);
bn_sum[t5]=f_red(rv_v53,bn_sum[t5],rv_vl49);
}
t11+=(int)rv_vl49*1;
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl54=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v55=f_splat((float)(bias[t5]),rv_vl54);
f_store(&O[t7][t5][t9][t11],4,rv_v55,rv_vl54);
}
t11+=(int)rv_vl54*1;
}
}
for(t11 = 0;t11 <= 63;t11++){
for(t13 = 2 * t11;t13 <= ((2 * t11) + 2);t13++){
for(t15 = (2 * t11) + (2 * t13);t15 <= (((2 * t11) + (2 * t13)) + 2);t15++){
{
t17 = 0;
while(t17<=(15)){
size_t rv_vl56=f_vl((size_t)(((15)-t17)/1+1));
{
fv rv_v57=f_load(&I[t7][t11][(t9 - (2 * t11)) + t13][((((-2) * t11) - (2 * t13)) + t15) + t17],4,rv_vl56);
fv rv_v58=f_splat((float)(W[t5][t11][((-2) * t11) + t13][(((-2) * t11) - (2 * t13)) + t15]),rv_vl56);
fv rv_v59=f_mul(rv_v57,rv_v58,rv_vl56);
fv rv_v60=f_load(&O[t7][t5][t9][t17],4,rv_vl56);
fv rv_v61=f_add(rv_v60,rv_v59,rv_vl56);
f_store(&O[t7][t5][t9][t17],4,rv_v61,rv_vl56);
}
t17+=(int)rv_vl56*1;
}
}
}
}
}
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl62=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v63=f_load(&O[t7][t5][t9][t11],4,rv_vl62);
fv rv_v64=f_splat((float)(0.0f),rv_vl62);
mv rv_v65=f_gt(rv_v63,rv_v64,rv_vl62);
fv rv_v66=f_sel(rv_v64,rv_v63,rv_v65,rv_vl62);
f_store(&R[t7][t5][t9][t11],4,rv_v66,rv_vl62);
bn_sum[t5]=f_red(rv_v66,bn_sum[t5],rv_vl62);
}
t11+=(int)rv_vl62*1;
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
size_t rv_vl67=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v68=f_load(&bn_sum[t5],4,rv_vl67);
fv rv_v69=f_splat((float)(1.0f / 8192),rv_vl67);
fv rv_v70=f_mul(rv_v68,rv_v69,rv_vl67);
f_store(&bn_mean[t5],4,rv_v70,rv_vl67);
}
t5+=(int)rv_vl67*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl71=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v72=f_splat((float)(1.0f - 0.1f),rv_vl71);
fv rv_v73=f_load(&bn_running_mean[t5],4,rv_vl71);
fv rv_v74=f_mul(rv_v72,rv_v73,rv_vl71);
fv rv_v75=f_splat((float)(0.1f),rv_vl71);
fv rv_v76=f_load(&bn_mean[t5],4,rv_vl71);
fv rv_v77=f_mul(rv_v75,rv_v76,rv_vl71);
fv rv_v78=f_add(rv_v74,rv_v77,rv_vl71);
f_store(&bn_running_mean[t5],4,rv_v78,rv_vl71);
}
t5+=(int)rv_vl71*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
for(t9 = 15;t9 <= 30;t9++){
{
t11 = 15;
while(t11<=(30)){
size_t rv_vl79=f_vl((size_t)(((30)-t11)/1+1));
{
fv rv_v80=f_load(&R[t7 - 31][t5][t9 - 15][t11 - 15],4,rv_vl79);
fv rv_v81=f_splat((float)(bn_mean[t5]),rv_vl79);
fv rv_v82=f_sub(rv_v80,rv_v81,rv_vl79);
fv rv_v83=f_mul(rv_v82,rv_v82,rv_vl79);
bn_sqsum[t5]=f_red(rv_v83,bn_sqsum[t5],rv_vl79);
}
t11+=(int)rv_vl79*1;
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl84=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v85=f_load(&bn_sqsum[t5],4,rv_vl84);
fv rv_v86=f_splat((float)(1.0f / 8192),rv_vl84);
fv rv_v87=f_mul(rv_v85,rv_v86,rv_vl84);
f_store(&bn_var[t5],4,rv_v87,rv_vl84);
}
t5+=(int)rv_vl84*1;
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
size_t rv_vl88=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v89=f_load(&R[0][t5][0][0],1024,rv_vl88);
fv rv_v90=f_load(&bn_mean[t5],4,rv_vl88);
fv rv_v91=f_sub(rv_v89,rv_v90,rv_vl88);
fv rv_v92=f_load(&bn_invstd[0][t5],4,rv_vl88);
fv rv_v93=f_mul(rv_v91,rv_v92,rv_vl88);
f_store(&Xnorm[0][t5][0][0],1024,rv_v93,rv_vl88);
}
t5+=(int)rv_vl88*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl94=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v95=f_load(&bn_gamma[t5],4,rv_vl94);
fv rv_v96=f_load(&Xnorm[0][t5][0][0],1024,rv_vl94);
fv rv_v97=f_mul(rv_v95,rv_v96,rv_vl94);
fv rv_v98=f_load(&bn_beta[t5],4,rv_vl94);
fv rv_v99=f_add(rv_v97,rv_v98,rv_vl94);
f_store(&Y[0][t5][0][0],1024,rv_v99,rv_vl94);
}
t5+=(int)rv_vl94*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl100=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v101=f_splat((float)(1.0f - 0.1f),rv_vl100);
fv rv_v102=f_load(&bn_running_var[t5],4,rv_vl100);
fv rv_v103=f_mul(rv_v101,rv_v102,rv_vl100);
fv rv_v104=f_splat((float)(0.1f),rv_vl100);
fv rv_v105=f_load(&bn_var[t5],4,rv_vl100);
fv rv_v106=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl100);
fv rv_v107=f_mul(rv_v105,rv_v106,rv_vl100);
fv rv_v108=f_mul(rv_v104,rv_v107,rv_vl100);
fv rv_v109=f_add(rv_v103,rv_v108,rv_vl100);
f_store(&bn_running_var[t5],4,rv_v109,rv_vl100);
}
t5+=(int)rv_vl100*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl110=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v111=f_load(&R[0][t5][0][t7 - 30],4,rv_vl110);
fv rv_v112=f_splat((float)(bn_mean[t5]),rv_vl110);
fv rv_v113=f_sub(rv_v111,rv_v112,rv_vl110);
fv rv_v114=f_splat((float)(bn_invstd[0][t5]),rv_vl110);
fv rv_v115=f_mul(rv_v113,rv_v114,rv_vl110);
f_store(&Xnorm[0][t5][0][t7 - 30],4,rv_v115,rv_vl110);
fv rv_v116=f_splat((float)(bn_gamma[t5]),rv_vl110);
fv rv_v117=f_mul(rv_v116,rv_v115,rv_vl110);
fv rv_v118=f_splat((float)(bn_beta[t5]),rv_vl110);
fv rv_v119=f_add(rv_v117,rv_v118,rv_vl110);
f_store(&Y[0][t5][0][t7 - 30],4,rv_v119,rv_vl110);
}
t7+=(int)rv_vl110*1;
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
size_t rv_vl120=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v121=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl120);
fv rv_v122=f_splat((float)(bn_mean[t5]),rv_vl120);
fv rv_v123=f_sub(rv_v121,rv_v122,rv_vl120);
fv rv_v124=f_splat((float)(bn_invstd[0][t5]),rv_vl120);
fv rv_v125=f_mul(rv_v123,rv_v124,rv_vl120);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v125,rv_vl120);
fv rv_v126=f_splat((float)(bn_gamma[t5]),rv_vl120);
fv rv_v127=f_mul(rv_v126,rv_v125,rv_vl120);
fv rv_v128=f_splat((float)(bn_beta[t5]),rv_vl120);
fv rv_v129=f_add(rv_v127,rv_v128,rv_vl120);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v129,rv_vl120);
}
t9+=(int)rv_vl120*1;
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
size_t rv_vl130=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v131=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl130);
fv rv_v132=f_splat((float)(bn_mean[t5]),rv_vl130);
fv rv_v133=f_sub(rv_v131,rv_v132,rv_vl130);
fv rv_v134=f_splat((float)(bn_invstd[0][t5]),rv_vl130);
fv rv_v135=f_mul(rv_v133,rv_v134,rv_vl130);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v135,rv_vl130);
fv rv_v136=f_splat((float)(bn_gamma[t5]),rv_vl130);
fv rv_v137=f_mul(rv_v136,rv_v135,rv_vl130);
fv rv_v138=f_splat((float)(bn_beta[t5]),rv_vl130);
fv rv_v139=f_add(rv_v137,rv_v138,rv_vl130);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v139,rv_vl130);
}
t9+=(int)rv_vl130*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl140=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v141=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl140);
fv rv_v142=f_splat((float)(bn_mean[t5]),rv_vl140);
fv rv_v143=f_sub(rv_v141,rv_v142,rv_vl140);
fv rv_v144=f_splat((float)(bn_invstd[0][t5]),rv_vl140);
fv rv_v145=f_mul(rv_v143,rv_v144,rv_vl140);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v145,rv_vl140);
fv rv_v146=f_splat((float)(bn_gamma[t5]),rv_vl140);
fv rv_v147=f_mul(rv_v146,rv_v145,rv_vl140);
fv rv_v148=f_splat((float)(bn_beta[t5]),rv_vl140);
fv rv_v149=f_add(rv_v147,rv_v148,rv_vl140);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v149,rv_vl140);
fv rv_v150=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl140);
fv rv_v151=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl140);
mv rv_v152=f_ge(rv_v150,rv_v151,rv_vl140);
fv rv_v153=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl140);
mv rv_v154=f_ge(rv_v150,rv_v153,rv_vl140);
mv rv_v155=m_and(rv_v152,rv_v154,rv_vl140);
fv rv_v156=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl140);
mv rv_v157=f_ge(rv_v150,rv_v156,rv_vl140);
mv rv_v158=m_and(rv_v155,rv_v157,rv_vl140);
iv rv_v159=i_splat((int32_t)(0),rv_vl140);
mv rv_v160=f_ge(rv_v151,rv_v153,rv_vl140);
mv rv_v161=f_ge(rv_v151,rv_v156,rv_vl140);
mv rv_v162=m_and(rv_v160,rv_v161,rv_vl140);
iv rv_v163=i_splat((int32_t)(2),rv_vl140);
mv rv_v164=f_ge(rv_v153,rv_v156,rv_vl140);
iv rv_v165=i_splat((int32_t)(1),rv_vl140);
iv rv_v166=i_splat((int32_t)(3),rv_vl140);
iv rv_v167=i_sel(rv_v166,rv_v165,rv_v164,rv_vl140);
iv rv_v168=i_sel(rv_v167,rv_v163,rv_v162,rv_vl140);
iv rv_v169=i_sel(rv_v168,rv_v159,rv_v158,rv_vl140);
i_store(&PoolIdx[0][t5][t7 - 38][t9 - 38],4,rv_v169,rv_vl140);
fv rv_v170=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl140);
fv rv_v171=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl140);
mv rv_v172=f_ge(rv_v170,rv_v171,rv_vl140);
fv rv_v173=f_sel(rv_v171,rv_v170,rv_v172,rv_vl140);
fv rv_v174=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl140);
fv rv_v175=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl140);
mv rv_v176=f_ge(rv_v174,rv_v175,rv_vl140);
fv rv_v177=f_sel(rv_v175,rv_v174,rv_v176,rv_vl140);
mv rv_v178=f_ge(rv_v173,rv_v177,rv_vl140);
fv rv_v179=f_sel(rv_v177,rv_v173,rv_v178,rv_vl140);
f_store(&P[0][t5][t7 - 38][t9 - 38],4,rv_v179,rv_vl140);
}
t9+=(int)rv_vl140*1;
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
size_t rv_vl180=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v181=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl180);
fv rv_v182=f_splat((float)(bn_mean[t5]),rv_vl180);
fv rv_v183=f_sub(rv_v181,rv_v182,rv_vl180);
fv rv_v184=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl180);
fv rv_v185=f_mul(rv_v183,rv_v184,rv_vl180);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v185,rv_vl180);
fv rv_v186=f_splat((float)(bn_gamma[t5]),rv_vl180);
fv rv_v187=f_mul(rv_v186,rv_v185,rv_vl180);
fv rv_v188=f_splat((float)(bn_beta[t5]),rv_vl180);
fv rv_v189=f_add(rv_v187,rv_v188,rv_vl180);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v189,rv_vl180);
}
t11+=(int)rv_vl180*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl190=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v191=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl190);
fv rv_v192=f_splat((float)(bn_mean[t5]),rv_vl190);
fv rv_v193=f_sub(rv_v191,rv_v192,rv_vl190);
fv rv_v194=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl190);
fv rv_v195=f_mul(rv_v193,rv_v194,rv_vl190);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v195,rv_vl190);
fv rv_v196=f_splat((float)(bn_gamma[t5]),rv_vl190);
fv rv_v197=f_mul(rv_v196,rv_v195,rv_vl190);
fv rv_v198=f_splat((float)(bn_beta[t5]),rv_vl190);
fv rv_v199=f_add(rv_v197,rv_v198,rv_vl190);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v199,rv_vl190);
}
t11+=(int)rv_vl190*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl200=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v201=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl200);
fv rv_v202=f_splat((float)(bn_mean[t5]),rv_vl200);
fv rv_v203=f_sub(rv_v201,rv_v202,rv_vl200);
fv rv_v204=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl200);
fv rv_v205=f_mul(rv_v203,rv_v204,rv_vl200);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v205,rv_vl200);
fv rv_v206=f_splat((float)(bn_gamma[t5]),rv_vl200);
fv rv_v207=f_mul(rv_v206,rv_v205,rv_vl200);
fv rv_v208=f_splat((float)(bn_beta[t5]),rv_vl200);
fv rv_v209=f_add(rv_v207,rv_v208,rv_vl200);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v209,rv_vl200);
fv rv_v210=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl200);
fv rv_v211=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl200);
mv rv_v212=f_ge(rv_v210,rv_v211,rv_vl200);
fv rv_v213=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl200);
mv rv_v214=f_ge(rv_v210,rv_v213,rv_vl200);
mv rv_v215=m_and(rv_v212,rv_v214,rv_vl200);
fv rv_v216=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl200);
mv rv_v217=f_ge(rv_v210,rv_v216,rv_vl200);
mv rv_v218=m_and(rv_v215,rv_v217,rv_vl200);
iv rv_v219=i_splat((int32_t)(0),rv_vl200);
mv rv_v220=f_ge(rv_v211,rv_v213,rv_vl200);
mv rv_v221=f_ge(rv_v211,rv_v216,rv_vl200);
mv rv_v222=m_and(rv_v220,rv_v221,rv_vl200);
iv rv_v223=i_splat((int32_t)(2),rv_vl200);
mv rv_v224=f_ge(rv_v213,rv_v216,rv_vl200);
iv rv_v225=i_splat((int32_t)(1),rv_vl200);
iv rv_v226=i_splat((int32_t)(3),rv_vl200);
iv rv_v227=i_sel(rv_v226,rv_v225,rv_v224,rv_vl200);
iv rv_v228=i_sel(rv_v227,rv_v223,rv_v222,rv_vl200);
iv rv_v229=i_sel(rv_v228,rv_v219,rv_v218,rv_vl200);
i_store(&PoolIdx[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v229,rv_vl200);
fv rv_v230=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl200);
fv rv_v231=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl200);
mv rv_v232=f_ge(rv_v230,rv_v231,rv_vl200);
fv rv_v233=f_sel(rv_v231,rv_v230,rv_v232,rv_vl200);
fv rv_v234=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl200);
fv rv_v235=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl200);
mv rv_v236=f_ge(rv_v234,rv_v235,rv_vl200);
fv rv_v237=f_sel(rv_v235,rv_v234,rv_v236,rv_vl200);
mv rv_v238=f_ge(rv_v233,rv_v237,rv_vl200);
fv rv_v239=f_sel(rv_v237,rv_v233,rv_v238,rv_vl200);
f_store(&P[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v239,rv_vl200);
}
t11+=(int)rv_vl200*1;
}
}
}
}
}
}
}
}
}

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
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 3);t5 += 4){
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
fv rv_v9=f_load(&I[0][0][t7][t9],4,rv_vl5);
fv rv_v10=f_load(&W[0][t7][t9][t5 + 1],256,rv_vl5);
fv rv_v11=f_mul(rv_v9,rv_v10,rv_vl5);
O[0][0][0][t5 + 1]=f_red(rv_v11,O[0][0][0][t5 + 1],rv_vl5);
fv rv_v12=f_load(&I[0][0][t7][t9],4,rv_vl5);
fv rv_v13=f_load(&W[0][t7][t9][t5 + 2],256,rv_vl5);
fv rv_v14=f_mul(rv_v12,rv_v13,rv_vl5);
O[0][0][0][t5 + 2]=f_red(rv_v14,O[0][0][0][t5 + 2],rv_vl5);
fv rv_v15=f_load(&I[0][0][t7][t9],4,rv_vl5);
fv rv_v16=f_load(&W[0][t7][t9][t5 + 3],256,rv_vl5);
fv rv_v17=f_mul(rv_v15,rv_v16,rv_vl5);
O[0][0][0][t5 + 3]=f_red(rv_v17,O[0][0][0][t5 + 3],rv_vl5);
}
t9+=(int)rv_vl5*1;
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(2, (2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(63)){
size_t rv_vl18=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v19=f_load(&I[0][0][t7][t9],4,rv_vl18);
fv rv_v20=f_load(&W[0][t7][t9][t5],256,rv_vl18);
fv rv_v21=f_mul(rv_v19,rv_v20,rv_vl18);
O[0][0][0][t5]=f_red(rv_v21,O[0][0][0][t5],rv_vl18);
}
t9+=(int)rv_vl18*1;
}
}
}
}
}
}
for(t4 = 1;t4 <= 2;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 3);t5 += 4){
for(t7 = 2 * t4;t7 <= min(4, (2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(63)){
size_t rv_vl22=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v23=f_load(&I[0][1][t7 - 2][t9],4,rv_vl22);
fv rv_v24=f_load(&W[1][t7 - 2][t9][t5],256,rv_vl22);
fv rv_v25=f_mul(rv_v23,rv_v24,rv_vl22);
O[0][0][0][t5]=f_red(rv_v25,O[0][0][0][t5],rv_vl22);
fv rv_v26=f_load(&I[0][1][t7 - 2][t9],4,rv_vl22);
fv rv_v27=f_load(&W[1][t7 - 2][t9][t5 + 1],256,rv_vl22);
fv rv_v28=f_mul(rv_v26,rv_v27,rv_vl22);
O[0][0][0][t5 + 1]=f_red(rv_v28,O[0][0][0][t5 + 1],rv_vl22);
fv rv_v29=f_load(&I[0][1][t7 - 2][t9],4,rv_vl22);
fv rv_v30=f_load(&W[1][t7 - 2][t9][t5 + 2],256,rv_vl22);
fv rv_v31=f_mul(rv_v29,rv_v30,rv_vl22);
O[0][0][0][t5 + 2]=f_red(rv_v31,O[0][0][0][t5 + 2],rv_vl22);
fv rv_v32=f_load(&I[0][1][t7 - 2][t9],4,rv_vl22);
fv rv_v33=f_load(&W[1][t7 - 2][t9][t5 + 3],256,rv_vl22);
fv rv_v34=f_mul(rv_v32,rv_v33,rv_vl22);
O[0][0][0][t5 + 3]=f_red(rv_v34,O[0][0][0][t5 + 3],rv_vl22);
}
t9+=(int)rv_vl22*1;
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(4, (2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(63)){
size_t rv_vl35=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v36=f_load(&I[0][1][t7 - 2][t9],4,rv_vl35);
fv rv_v37=f_load(&W[1][t7 - 2][t9][t5],256,rv_vl35);
fv rv_v38=f_mul(rv_v36,rv_v37,rv_vl35);
O[0][0][0][t5]=f_red(rv_v38,O[0][0][0][t5],rv_vl35);
}
t9+=(int)rv_vl35*1;
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl39=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v40=f_splat((float)(0.0f),rv_vl39);
f_store(&bn_sum[t5],4,rv_v40,rv_vl39);
}
t5+=(int)rv_vl39*1;
}
}
for(t4 = 2;t4 <= 3;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 3);t5 += 4){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(63)){
size_t rv_vl41=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v42=f_load(&I[0][2][t7 - 4][t9],4,rv_vl41);
fv rv_v43=f_load(&W[2][t7 - 4][t9][t5],256,rv_vl41);
fv rv_v44=f_mul(rv_v42,rv_v43,rv_vl41);
O[0][0][0][t5]=f_red(rv_v44,O[0][0][0][t5],rv_vl41);
fv rv_v45=f_load(&I[0][2][t7 - 4][t9],4,rv_vl41);
fv rv_v46=f_load(&W[2][t7 - 4][t9][t5 + 1],256,rv_vl41);
fv rv_v47=f_mul(rv_v45,rv_v46,rv_vl41);
O[0][0][0][t5 + 1]=f_red(rv_v47,O[0][0][0][t5 + 1],rv_vl41);
fv rv_v48=f_load(&I[0][2][t7 - 4][t9],4,rv_vl41);
fv rv_v49=f_load(&W[2][t7 - 4][t9][t5 + 2],256,rv_vl41);
fv rv_v50=f_mul(rv_v48,rv_v49,rv_vl41);
O[0][0][0][t5 + 2]=f_red(rv_v50,O[0][0][0][t5 + 2],rv_vl41);
fv rv_v51=f_load(&I[0][2][t7 - 4][t9],4,rv_vl41);
fv rv_v52=f_load(&W[2][t7 - 4][t9][t5 + 3],256,rv_vl41);
fv rv_v53=f_mul(rv_v51,rv_v52,rv_vl41);
O[0][0][0][t5 + 3]=f_red(rv_v53,O[0][0][0][t5 + 3],rv_vl41);
}
t9+=(int)rv_vl41*1;
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(63)){
size_t rv_vl54=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v55=f_load(&I[0][2][t7 - 4][t9],4,rv_vl54);
fv rv_v56=f_load(&W[2][t7 - 4][t9][t5],256,rv_vl54);
fv rv_v57=f_mul(rv_v55,rv_v56,rv_vl54);
O[0][0][0][t5]=f_red(rv_v57,O[0][0][0][t5],rv_vl54);
}
t9+=(int)rv_vl54*1;
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl58=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v59=f_load(&O[0][0][0][t5],4,rv_vl58);
fv rv_v60=f_splat((float)(0.0f),rv_vl58);
mv rv_v61=f_gt(rv_v59,rv_v60,rv_vl58);
fv rv_v62=f_sel(rv_v60,rv_v59,rv_v61,rv_vl58);
f_store(&R[0][0][0][t5],4,rv_v62,rv_vl58);
}
t5+=(int)rv_vl58*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl63=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v64=f_load(&R[0][0][0][t5],4,rv_vl63);
fv rv_v65=f_load(&bn_sum[t5],4,rv_vl63);
fv rv_v66=f_add(rv_v65,rv_v64,rv_vl63);
f_store(&bn_sum[t5],4,rv_v66,rv_vl63);
}
t5+=(int)rv_vl63*1;
}
}
for(t4 = 0;t4 <= 7;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 3);t5 += 4){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5] = bias[t5];
;
for(t9 = 0;t9 <= 2;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
{
t13 = 0;
while(t13<=(63)){
size_t rv_vl67=f_vl((size_t)(((63)-t13)/1+1));
{
fv rv_v68=f_load(&I[0][t9][(t7 - (2 * t9)) + t11][t13],4,rv_vl67);
fv rv_v69=f_load(&W[t9][((-2) * t9) + t11][t13][t5],256,rv_vl67);
fv rv_v70=f_mul(rv_v68,rv_v69,rv_vl67);
O[0][0][t7][t5]=f_red(rv_v70,O[0][0][t7][t5],rv_vl67);
}
t13+=(int)rv_vl67*1;
}
}
}
}
R[0][0][t7][t5] = (O[0][0][t7][t5] > 0.0f) ? (O[0][0][t7][t5]) : (0.0f);
;
bn_sum[t5] += R[0][0][t7][t5];
;
}
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5 + 1] = bias[t5 + 1];
;
for(t9 = 0;t9 <= 2;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
{
t13 = 0;
while(t13<=(63)){
size_t rv_vl71=f_vl((size_t)(((63)-t13)/1+1));
{
fv rv_v72=f_load(&I[0][t9][(t7 - (2 * t9)) + t11][t13],4,rv_vl71);
fv rv_v73=f_load(&W[t9][((-2) * t9) + t11][t13][t5 + 1],256,rv_vl71);
fv rv_v74=f_mul(rv_v72,rv_v73,rv_vl71);
O[0][0][t7][t5 + 1]=f_red(rv_v74,O[0][0][t7][t5 + 1],rv_vl71);
}
t13+=(int)rv_vl71*1;
}
}
}
}
R[0][0][t7][t5 + 1] = (O[0][0][t7][t5 + 1] > 0.0f) ? (O[0][0][t7][t5 + 1]) : (0.0f);
;
bn_sum[t5 + 1] += R[0][0][t7][t5 + 1];
;
}
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5 + 2] = bias[t5 + 2];
;
for(t9 = 0;t9 <= 2;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
{
t13 = 0;
while(t13<=(63)){
size_t rv_vl75=f_vl((size_t)(((63)-t13)/1+1));
{
fv rv_v76=f_load(&I[0][t9][(t7 - (2 * t9)) + t11][t13],4,rv_vl75);
fv rv_v77=f_load(&W[t9][((-2) * t9) + t11][t13][t5 + 2],256,rv_vl75);
fv rv_v78=f_mul(rv_v76,rv_v77,rv_vl75);
O[0][0][t7][t5 + 2]=f_red(rv_v78,O[0][0][t7][t5 + 2],rv_vl75);
}
t13+=(int)rv_vl75*1;
}
}
}
}
R[0][0][t7][t5 + 2] = (O[0][0][t7][t5 + 2] > 0.0f) ? (O[0][0][t7][t5 + 2]) : (0.0f);
;
bn_sum[t5 + 2] += R[0][0][t7][t5 + 2];
;
}
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5 + 3] = bias[t5 + 3];
;
for(t9 = 0;t9 <= 2;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
{
t13 = 0;
while(t13<=(63)){
size_t rv_vl79=f_vl((size_t)(((63)-t13)/1+1));
{
fv rv_v80=f_load(&I[0][t9][(t7 - (2 * t9)) + t11][t13],4,rv_vl79);
fv rv_v81=f_load(&W[t9][((-2) * t9) + t11][t13][t5 + 3],256,rv_vl79);
fv rv_v82=f_mul(rv_v80,rv_v81,rv_vl79);
O[0][0][t7][t5 + 3]=f_red(rv_v82,O[0][0][t7][t5 + 3],rv_vl79);
}
t13+=(int)rv_vl79*1;
}
}
}
}
R[0][0][t7][t5 + 3] = (O[0][0][t7][t5 + 3] > 0.0f) ? (O[0][0][t7][t5 + 3]) : (0.0f);
;
bn_sum[t5 + 3] += R[0][0][t7][t5 + 3];
;
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5] = bias[t5];
;
for(t9 = 0;t9 <= 2;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
{
t13 = 0;
while(t13<=(63)){
size_t rv_vl83=f_vl((size_t)(((63)-t13)/1+1));
{
fv rv_v84=f_load(&I[0][t9][(t7 - (2 * t9)) + t11][t13],4,rv_vl83);
fv rv_v85=f_load(&W[t9][((-2) * t9) + t11][t13][t5],256,rv_vl83);
fv rv_v86=f_mul(rv_v84,rv_v85,rv_vl83);
O[0][0][t7][t5]=f_red(rv_v86,O[0][0][t7][t5],rv_vl83);
}
t13+=(int)rv_vl83*1;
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
}
for(t4 = 0;t4 <= 7;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 3);t5 += 4){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
;
for(t11 = 0;t11 <= 2;t11++){
for(t13 = 2 * t11;t13 <= ((2 * t11) + 2);t13++){
{
t15 = 0;
while(t15<=(63)){
size_t rv_vl87=f_vl((size_t)(((63)-t15)/1+1));
{
fv rv_v88=f_load(&I[0][t7 + t11][(t9 - (2 * t11)) + t13][t15],4,rv_vl87);
fv rv_v89=f_load(&W[t11][((-2) * t11) + t13][t15][t5],256,rv_vl87);
fv rv_v90=f_mul(rv_v88,rv_v89,rv_vl87);
O[0][t7][t9][t5]=f_red(rv_v90,O[0][t7][t9][t5],rv_vl87);
}
t15+=(int)rv_vl87*1;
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
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
;
for(t11 = 0;t11 <= 2;t11++){
for(t13 = 2 * t11;t13 <= ((2 * t11) + 2);t13++){
{
t15 = 0;
while(t15<=(63)){
size_t rv_vl91=f_vl((size_t)(((63)-t15)/1+1));
{
fv rv_v92=f_load(&I[0][t7 + t11][(t9 - (2 * t11)) + t13][t15],4,rv_vl91);
fv rv_v93=f_load(&W[t11][((-2) * t11) + t13][t15][t5 + 1],256,rv_vl91);
fv rv_v94=f_mul(rv_v92,rv_v93,rv_vl91);
O[0][t7][t9][t5 + 1]=f_red(rv_v94,O[0][t7][t9][t5 + 1],rv_vl91);
}
t15+=(int)rv_vl91*1;
}
}
}
}
R[0][t7][t9][t5 + 1] = (O[0][t7][t9][t5 + 1] > 0.0f) ? (O[0][t7][t9][t5 + 1]) : (0.0f);
;
bn_sum[t5 + 1] += R[0][t7][t9][t5 + 1];
;
}
}
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
O[0][t7][t9][t5 + 2] = bias[t5 + 2];
;
for(t11 = 0;t11 <= 2;t11++){
for(t13 = 2 * t11;t13 <= ((2 * t11) + 2);t13++){
{
t15 = 0;
while(t15<=(63)){
size_t rv_vl95=f_vl((size_t)(((63)-t15)/1+1));
{
fv rv_v96=f_load(&I[0][t7 + t11][(t9 - (2 * t11)) + t13][t15],4,rv_vl95);
fv rv_v97=f_load(&W[t11][((-2) * t11) + t13][t15][t5 + 2],256,rv_vl95);
fv rv_v98=f_mul(rv_v96,rv_v97,rv_vl95);
O[0][t7][t9][t5 + 2]=f_red(rv_v98,O[0][t7][t9][t5 + 2],rv_vl95);
}
t15+=(int)rv_vl95*1;
}
}
}
}
R[0][t7][t9][t5 + 2] = (O[0][t7][t9][t5 + 2] > 0.0f) ? (O[0][t7][t9][t5 + 2]) : (0.0f);
;
bn_sum[t5 + 2] += R[0][t7][t9][t5 + 2];
;
}
}
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
O[0][t7][t9][t5 + 3] = bias[t5 + 3];
;
for(t11 = 0;t11 <= 2;t11++){
for(t13 = 2 * t11;t13 <= ((2 * t11) + 2);t13++){
{
t15 = 0;
while(t15<=(63)){
size_t rv_vl99=f_vl((size_t)(((63)-t15)/1+1));
{
fv rv_v100=f_load(&I[0][t7 + t11][(t9 - (2 * t11)) + t13][t15],4,rv_vl99);
fv rv_v101=f_load(&W[t11][((-2) * t11) + t13][t15][t5 + 3],256,rv_vl99);
fv rv_v102=f_mul(rv_v100,rv_v101,rv_vl99);
O[0][t7][t9][t5 + 3]=f_red(rv_v102,O[0][t7][t9][t5 + 3],rv_vl99);
}
t15+=(int)rv_vl99*1;
}
}
}
}
R[0][t7][t9][t5 + 3] = (O[0][t7][t9][t5 + 3] > 0.0f) ? (O[0][t7][t9][t5 + 3]) : (0.0f);
;
bn_sum[t5 + 3] += R[0][t7][t9][t5 + 3];
;
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
;
for(t11 = 0;t11 <= 2;t11++){
for(t13 = 2 * t11;t13 <= ((2 * t11) + 2);t13++){
{
t15 = 0;
while(t15<=(63)){
size_t rv_vl103=f_vl((size_t)(((63)-t15)/1+1));
{
fv rv_v104=f_load(&I[0][t7 + t11][(t9 - (2 * t11)) + t13][t15],4,rv_vl103);
fv rv_v105=f_load(&W[t11][((-2) * t11) + t13][t15][t5],256,rv_vl103);
fv rv_v106=f_mul(rv_v104,rv_v105,rv_vl103);
O[0][t7][t9][t5]=f_red(rv_v106,O[0][t7][t9][t5],rv_vl103);
}
t15+=(int)rv_vl103*1;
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
}
for(t4 = 0;t4 <= 15;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 3);t5 += 4){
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
size_t rv_vl107=f_vl((size_t)(((63)-t17)/1+1));
{
fv rv_v108=f_load(&I[t7][t9 + t13][(t11 - (2 * t13)) + t15][t17],4,rv_vl107);
fv rv_v109=f_load(&W[t13][((-2) * t13) + t15][t17][t5],256,rv_vl107);
fv rv_v110=f_mul(rv_v108,rv_v109,rv_vl107);
O[t7][t9][t11][t5]=f_red(rv_v110,O[t7][t9][t11][t5],rv_vl107);
}
t17+=(int)rv_vl107*1;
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
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
for(t11 = 0;t11 <= 15;t11++){
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
;
for(t13 = 0;t13 <= 2;t13++){
for(t15 = 2 * t13;t15 <= ((2 * t13) + 2);t15++){
{
t17 = 0;
while(t17<=(63)){
size_t rv_vl111=f_vl((size_t)(((63)-t17)/1+1));
{
fv rv_v112=f_load(&I[t7][t9 + t13][(t11 - (2 * t13)) + t15][t17],4,rv_vl111);
fv rv_v113=f_load(&W[t13][((-2) * t13) + t15][t17][t5 + 1],256,rv_vl111);
fv rv_v114=f_mul(rv_v112,rv_v113,rv_vl111);
O[t7][t9][t11][t5 + 1]=f_red(rv_v114,O[t7][t9][t11][t5 + 1],rv_vl111);
}
t17+=(int)rv_vl111*1;
}
}
}
}
R[t7][t9][t11][t5 + 1] = (O[t7][t9][t11][t5 + 1] > 0.0f) ? (O[t7][t9][t11][t5 + 1]) : (0.0f);
;
bn_sum[t5 + 1] += R[t7][t9][t11][t5 + 1];
;
}
}
}
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
for(t11 = 0;t11 <= 15;t11++){
O[t7][t9][t11][t5 + 2] = bias[t5 + 2];
;
for(t13 = 0;t13 <= 2;t13++){
for(t15 = 2 * t13;t15 <= ((2 * t13) + 2);t15++){
{
t17 = 0;
while(t17<=(63)){
size_t rv_vl115=f_vl((size_t)(((63)-t17)/1+1));
{
fv rv_v116=f_load(&I[t7][t9 + t13][(t11 - (2 * t13)) + t15][t17],4,rv_vl115);
fv rv_v117=f_load(&W[t13][((-2) * t13) + t15][t17][t5 + 2],256,rv_vl115);
fv rv_v118=f_mul(rv_v116,rv_v117,rv_vl115);
O[t7][t9][t11][t5 + 2]=f_red(rv_v118,O[t7][t9][t11][t5 + 2],rv_vl115);
}
t17+=(int)rv_vl115*1;
}
}
}
}
R[t7][t9][t11][t5 + 2] = (O[t7][t9][t11][t5 + 2] > 0.0f) ? (O[t7][t9][t11][t5 + 2]) : (0.0f);
;
bn_sum[t5 + 2] += R[t7][t9][t11][t5 + 2];
;
}
}
}
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
for(t11 = 0;t11 <= 15;t11++){
O[t7][t9][t11][t5 + 3] = bias[t5 + 3];
;
for(t13 = 0;t13 <= 2;t13++){
for(t15 = 2 * t13;t15 <= ((2 * t13) + 2);t15++){
{
t17 = 0;
while(t17<=(63)){
size_t rv_vl119=f_vl((size_t)(((63)-t17)/1+1));
{
fv rv_v120=f_load(&I[t7][t9 + t13][(t11 - (2 * t13)) + t15][t17],4,rv_vl119);
fv rv_v121=f_load(&W[t13][((-2) * t13) + t15][t17][t5 + 3],256,rv_vl119);
fv rv_v122=f_mul(rv_v120,rv_v121,rv_vl119);
O[t7][t9][t11][t5 + 3]=f_red(rv_v122,O[t7][t9][t11][t5 + 3],rv_vl119);
}
t17+=(int)rv_vl119*1;
}
}
}
}
R[t7][t9][t11][t5 + 3] = (O[t7][t9][t11][t5 + 3] > 0.0f) ? (O[t7][t9][t11][t5 + 3]) : (0.0f);
;
bn_sum[t5 + 3] += R[t7][t9][t11][t5 + 3];
;
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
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
size_t rv_vl123=f_vl((size_t)(((63)-t17)/1+1));
{
fv rv_v124=f_load(&I[t7][t9 + t13][(t11 - (2 * t13)) + t15][t17],4,rv_vl123);
fv rv_v125=f_load(&W[t13][((-2) * t13) + t15][t17][t5],256,rv_vl123);
fv rv_v126=f_mul(rv_v124,rv_v125,rv_vl123);
O[t7][t9][t11][t5]=f_red(rv_v126,O[t7][t9][t11][t5],rv_vl123);
}
t17+=(int)rv_vl123*1;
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
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl127=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v128=f_load(&bn_sum[t5],4,rv_vl127);
fv rv_v129=f_splat((float)(1.0f / 8192),rv_vl127);
fv rv_v130=f_mul(rv_v128,rv_v129,rv_vl127);
f_store(&bn_mean[t5],4,rv_v130,rv_vl127);
}
t5+=(int)rv_vl127*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl131=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v132=f_splat((float)(1.0f - 0.1f),rv_vl131);
fv rv_v133=f_load(&bn_running_mean[t5],4,rv_vl131);
fv rv_v134=f_mul(rv_v132,rv_v133,rv_vl131);
fv rv_v135=f_splat((float)(0.1f),rv_vl131);
fv rv_v136=f_load(&bn_mean[t5],4,rv_vl131);
fv rv_v137=f_mul(rv_v135,rv_v136,rv_vl131);
fv rv_v138=f_add(rv_v134,rv_v137,rv_vl131);
f_store(&bn_running_mean[t5],4,rv_v138,rv_vl131);
}
t5+=(int)rv_vl131*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
for(t9 = 15;t9 <= 30;t9++){
{
t11 = 15;
while(t11<=(30)){
size_t rv_vl139=f_vl((size_t)(((30)-t11)/1+1));
{
fv rv_v140=f_load(&R[t7 - 31][t9 - 15][t11 - 15][t5],256,rv_vl139);
fv rv_v141=f_splat((float)(bn_mean[t5]),rv_vl139);
fv rv_v142=f_sub(rv_v140,rv_v141,rv_vl139);
fv rv_v143=f_mul(rv_v142,rv_v142,rv_vl139);
bn_sqsum[t5]=f_red(rv_v143,bn_sqsum[t5],rv_vl139);
}
t11+=(int)rv_vl139*1;
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl144=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v145=f_load(&bn_sqsum[t5],4,rv_vl144);
fv rv_v146=f_splat((float)(1.0f / 8192),rv_vl144);
fv rv_v147=f_mul(rv_v145,rv_v146,rv_vl144);
f_store(&bn_var[t5],4,rv_v147,rv_vl144);
}
t5+=(int)rv_vl144*1;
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
size_t rv_vl148=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v149=f_load(&R[0][0][0][t5],4,rv_vl148);
fv rv_v150=f_load(&bn_mean[t5],4,rv_vl148);
fv rv_v151=f_sub(rv_v149,rv_v150,rv_vl148);
fv rv_v152=f_load(&bn_invstd[0][t5],4,rv_vl148);
fv rv_v153=f_mul(rv_v151,rv_v152,rv_vl148);
f_store(&Xnorm[0][0][0][t5],4,rv_v153,rv_vl148);
}
t5+=(int)rv_vl148*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl154=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v155=f_load(&bn_gamma[t5],4,rv_vl154);
fv rv_v156=f_load(&Xnorm[0][0][0][t5],4,rv_vl154);
fv rv_v157=f_mul(rv_v155,rv_v156,rv_vl154);
fv rv_v158=f_load(&bn_beta[t5],4,rv_vl154);
fv rv_v159=f_add(rv_v157,rv_v158,rv_vl154);
f_store(&Y[0][0][0][t5],4,rv_v159,rv_vl154);
}
t5+=(int)rv_vl154*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl160=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v161=f_splat((float)(1.0f - 0.1f),rv_vl160);
fv rv_v162=f_load(&bn_running_var[t5],4,rv_vl160);
fv rv_v163=f_mul(rv_v161,rv_v162,rv_vl160);
fv rv_v164=f_splat((float)(0.1f),rv_vl160);
fv rv_v165=f_load(&bn_var[t5],4,rv_vl160);
fv rv_v166=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl160);
fv rv_v167=f_mul(rv_v165,rv_v166,rv_vl160);
fv rv_v168=f_mul(rv_v164,rv_v167,rv_vl160);
fv rv_v169=f_add(rv_v163,rv_v168,rv_vl160);
f_store(&bn_running_var[t5],4,rv_v169,rv_vl160);
}
t5+=(int)rv_vl160*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl170=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v171=f_load(&R[0][0][t7 - 30][t5],256,rv_vl170);
fv rv_v172=f_splat((float)(bn_mean[t5]),rv_vl170);
fv rv_v173=f_sub(rv_v171,rv_v172,rv_vl170);
fv rv_v174=f_splat((float)(bn_invstd[0][t5]),rv_vl170);
fv rv_v175=f_mul(rv_v173,rv_v174,rv_vl170);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v175,rv_vl170);
fv rv_v176=f_splat((float)(bn_gamma[t5]),rv_vl170);
fv rv_v177=f_mul(rv_v176,rv_v175,rv_vl170);
fv rv_v178=f_splat((float)(bn_beta[t5]),rv_vl170);
fv rv_v179=f_add(rv_v177,rv_v178,rv_vl170);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v179,rv_vl170);
}
t7+=(int)rv_vl170*1;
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
size_t rv_vl180=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v181=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl180);
fv rv_v182=f_splat((float)(bn_mean[t5]),rv_vl180);
fv rv_v183=f_sub(rv_v181,rv_v182,rv_vl180);
fv rv_v184=f_splat((float)(bn_invstd[0][t5]),rv_vl180);
fv rv_v185=f_mul(rv_v183,rv_v184,rv_vl180);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v185,rv_vl180);
fv rv_v186=f_splat((float)(bn_gamma[t5]),rv_vl180);
fv rv_v187=f_mul(rv_v186,rv_v185,rv_vl180);
fv rv_v188=f_splat((float)(bn_beta[t5]),rv_vl180);
fv rv_v189=f_add(rv_v187,rv_v188,rv_vl180);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v189,rv_vl180);
}
t9+=(int)rv_vl180*1;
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
size_t rv_vl190=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v191=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl190);
fv rv_v192=f_splat((float)(bn_mean[t5]),rv_vl190);
fv rv_v193=f_sub(rv_v191,rv_v192,rv_vl190);
fv rv_v194=f_splat((float)(bn_invstd[0][t5]),rv_vl190);
fv rv_v195=f_mul(rv_v193,rv_v194,rv_vl190);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v195,rv_vl190);
fv rv_v196=f_splat((float)(bn_gamma[t5]),rv_vl190);
fv rv_v197=f_mul(rv_v196,rv_v195,rv_vl190);
fv rv_v198=f_splat((float)(bn_beta[t5]),rv_vl190);
fv rv_v199=f_add(rv_v197,rv_v198,rv_vl190);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v199,rv_vl190);
}
t9+=(int)rv_vl190*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl200=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v201=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl200);
fv rv_v202=f_splat((float)(bn_mean[t5]),rv_vl200);
fv rv_v203=f_sub(rv_v201,rv_v202,rv_vl200);
fv rv_v204=f_splat((float)(bn_invstd[0][t5]),rv_vl200);
fv rv_v205=f_mul(rv_v203,rv_v204,rv_vl200);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v205,rv_vl200);
fv rv_v206=f_splat((float)(bn_gamma[t5]),rv_vl200);
fv rv_v207=f_mul(rv_v206,rv_v205,rv_vl200);
fv rv_v208=f_splat((float)(bn_beta[t5]),rv_vl200);
fv rv_v209=f_add(rv_v207,rv_v208,rv_vl200);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v209,rv_vl200);
fv rv_v210=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl200);
fv rv_v211=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl200);
mv rv_v212=f_ge(rv_v210,rv_v211,rv_vl200);
fv rv_v213=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl200);
mv rv_v214=f_ge(rv_v210,rv_v213,rv_vl200);
mv rv_v215=m_and(rv_v212,rv_v214,rv_vl200);
fv rv_v216=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl200);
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
i_store(&PoolIdx[0][t7 - 38][t9 - 38][t5],256,rv_v229,rv_vl200);
fv rv_v230=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl200);
fv rv_v231=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl200);
mv rv_v232=f_ge(rv_v230,rv_v231,rv_vl200);
fv rv_v233=f_sel(rv_v231,rv_v230,rv_v232,rv_vl200);
fv rv_v234=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl200);
fv rv_v235=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl200);
mv rv_v236=f_ge(rv_v234,rv_v235,rv_vl200);
fv rv_v237=f_sel(rv_v235,rv_v234,rv_v236,rv_vl200);
mv rv_v238=f_ge(rv_v233,rv_v237,rv_vl200);
fv rv_v239=f_sel(rv_v237,rv_v233,rv_v238,rv_vl200);
f_store(&P[0][t7 - 38][t9 - 38][t5],256,rv_v239,rv_vl200);
}
t9+=(int)rv_vl200*1;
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
size_t rv_vl240=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v241=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl240);
fv rv_v242=f_splat((float)(bn_mean[t5]),rv_vl240);
fv rv_v243=f_sub(rv_v241,rv_v242,rv_vl240);
fv rv_v244=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl240);
fv rv_v245=f_mul(rv_v243,rv_v244,rv_vl240);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v245,rv_vl240);
fv rv_v246=f_splat((float)(bn_gamma[t5]),rv_vl240);
fv rv_v247=f_mul(rv_v246,rv_v245,rv_vl240);
fv rv_v248=f_splat((float)(bn_beta[t5]),rv_vl240);
fv rv_v249=f_add(rv_v247,rv_v248,rv_vl240);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v249,rv_vl240);
}
t11+=(int)rv_vl240*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl250=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v251=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl250);
fv rv_v252=f_splat((float)(bn_mean[t5]),rv_vl250);
fv rv_v253=f_sub(rv_v251,rv_v252,rv_vl250);
fv rv_v254=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl250);
fv rv_v255=f_mul(rv_v253,rv_v254,rv_vl250);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v255,rv_vl250);
fv rv_v256=f_splat((float)(bn_gamma[t5]),rv_vl250);
fv rv_v257=f_mul(rv_v256,rv_v255,rv_vl250);
fv rv_v258=f_splat((float)(bn_beta[t5]),rv_vl250);
fv rv_v259=f_add(rv_v257,rv_v258,rv_vl250);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v259,rv_vl250);
}
t11+=(int)rv_vl250*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl260=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v261=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl260);
fv rv_v262=f_splat((float)(bn_mean[t5]),rv_vl260);
fv rv_v263=f_sub(rv_v261,rv_v262,rv_vl260);
fv rv_v264=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl260);
fv rv_v265=f_mul(rv_v263,rv_v264,rv_vl260);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v265,rv_vl260);
fv rv_v266=f_splat((float)(bn_gamma[t5]),rv_vl260);
fv rv_v267=f_mul(rv_v266,rv_v265,rv_vl260);
fv rv_v268=f_splat((float)(bn_beta[t5]),rv_vl260);
fv rv_v269=f_add(rv_v267,rv_v268,rv_vl260);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v269,rv_vl260);
fv rv_v270=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl260);
fv rv_v271=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl260);
mv rv_v272=f_ge(rv_v270,rv_v271,rv_vl260);
fv rv_v273=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl260);
mv rv_v274=f_ge(rv_v270,rv_v273,rv_vl260);
mv rv_v275=m_and(rv_v272,rv_v274,rv_vl260);
fv rv_v276=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl260);
mv rv_v277=f_ge(rv_v270,rv_v276,rv_vl260);
mv rv_v278=m_and(rv_v275,rv_v277,rv_vl260);
iv rv_v279=i_splat((int32_t)(0),rv_vl260);
mv rv_v280=f_ge(rv_v271,rv_v273,rv_vl260);
mv rv_v281=f_ge(rv_v271,rv_v276,rv_vl260);
mv rv_v282=m_and(rv_v280,rv_v281,rv_vl260);
iv rv_v283=i_splat((int32_t)(2),rv_vl260);
mv rv_v284=f_ge(rv_v273,rv_v276,rv_vl260);
iv rv_v285=i_splat((int32_t)(1),rv_vl260);
iv rv_v286=i_splat((int32_t)(3),rv_vl260);
iv rv_v287=i_sel(rv_v286,rv_v285,rv_v284,rv_vl260);
iv rv_v288=i_sel(rv_v287,rv_v283,rv_v282,rv_vl260);
iv rv_v289=i_sel(rv_v288,rv_v279,rv_v278,rv_vl260);
i_store(&PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v289,rv_vl260);
fv rv_v290=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl260);
fv rv_v291=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl260);
mv rv_v292=f_ge(rv_v290,rv_v291,rv_vl260);
fv rv_v293=f_sel(rv_v291,rv_v290,rv_v292,rv_vl260);
fv rv_v294=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl260);
fv rv_v295=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl260);
mv rv_v296=f_ge(rv_v294,rv_v295,rv_vl260);
fv rv_v297=f_sel(rv_v295,rv_v294,rv_v296,rv_vl260);
mv rv_v298=f_ge(rv_v293,rv_v297,rv_vl260);
fv rv_v299=f_sel(rv_v297,rv_v293,rv_v298,rv_vl260);
f_store(&P[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v299,rv_vl260);
}
t11+=(int)rv_vl260*1;
}
}
}
}
}
}
}
}
}

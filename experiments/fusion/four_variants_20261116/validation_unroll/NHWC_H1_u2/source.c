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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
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
size_t rv_vl12=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v13=f_load(&I[0][0][t7][t9],4,rv_vl12);
fv rv_v14=f_load(&W[0][t7][t9][t5],256,rv_vl12);
fv rv_v15=f_mul(rv_v13,rv_v14,rv_vl12);
O[0][0][0][t5]=f_red(rv_v15,O[0][0][0][t5],rv_vl12);
}
t9+=(int)rv_vl12*1;
}
}
}
}
}
}
for(t4 = 1;t4 <= 2;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = 2 * t4;t7 <= min(4, (2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(63)){
size_t rv_vl16=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v17=f_load(&I[0][1][t7 - 2][t9],4,rv_vl16);
fv rv_v18=f_load(&W[1][t7 - 2][t9][t5],256,rv_vl16);
fv rv_v19=f_mul(rv_v17,rv_v18,rv_vl16);
O[0][0][0][t5]=f_red(rv_v19,O[0][0][0][t5],rv_vl16);
fv rv_v20=f_load(&I[0][1][t7 - 2][t9],4,rv_vl16);
fv rv_v21=f_load(&W[1][t7 - 2][t9][t5 + 1],256,rv_vl16);
fv rv_v22=f_mul(rv_v20,rv_v21,rv_vl16);
O[0][0][0][t5 + 1]=f_red(rv_v22,O[0][0][0][t5 + 1],rv_vl16);
}
t9+=(int)rv_vl16*1;
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(4, (2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(63)){
size_t rv_vl23=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v24=f_load(&I[0][1][t7 - 2][t9],4,rv_vl23);
fv rv_v25=f_load(&W[1][t7 - 2][t9][t5],256,rv_vl23);
fv rv_v26=f_mul(rv_v24,rv_v25,rv_vl23);
O[0][0][0][t5]=f_red(rv_v26,O[0][0][0][t5],rv_vl23);
}
t9+=(int)rv_vl23*1;
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl27=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v28=f_splat((float)(0.0f),rv_vl27);
f_store(&bn_sum[t5],4,rv_v28,rv_vl27);
}
t5+=(int)rv_vl27*1;
}
}
for(t4 = 2;t4 <= 3;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(63)){
size_t rv_vl29=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v30=f_load(&I[0][2][t7 - 4][t9],4,rv_vl29);
fv rv_v31=f_load(&W[2][t7 - 4][t9][t5],256,rv_vl29);
fv rv_v32=f_mul(rv_v30,rv_v31,rv_vl29);
O[0][0][0][t5]=f_red(rv_v32,O[0][0][0][t5],rv_vl29);
fv rv_v33=f_load(&I[0][2][t7 - 4][t9],4,rv_vl29);
fv rv_v34=f_load(&W[2][t7 - 4][t9][t5 + 1],256,rv_vl29);
fv rv_v35=f_mul(rv_v33,rv_v34,rv_vl29);
O[0][0][0][t5 + 1]=f_red(rv_v35,O[0][0][0][t5 + 1],rv_vl29);
}
t9+=(int)rv_vl29*1;
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(63)){
size_t rv_vl36=f_vl((size_t)(((63)-t9)/1+1));
{
fv rv_v37=f_load(&I[0][2][t7 - 4][t9],4,rv_vl36);
fv rv_v38=f_load(&W[2][t7 - 4][t9][t5],256,rv_vl36);
fv rv_v39=f_mul(rv_v37,rv_v38,rv_vl36);
O[0][0][0][t5]=f_red(rv_v39,O[0][0][0][t5],rv_vl36);
}
t9+=(int)rv_vl36*1;
}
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
fv rv_v41=f_load(&O[0][0][0][t5],4,rv_vl40);
fv rv_v42=f_splat((float)(0.0f),rv_vl40);
mv rv_v43=f_gt(rv_v41,rv_v42,rv_vl40);
fv rv_v44=f_sel(rv_v42,rv_v41,rv_v43,rv_vl40);
f_store(&R[0][0][0][t5],4,rv_v44,rv_vl40);
}
t5+=(int)rv_vl40*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl45=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v46=f_load(&R[0][0][0][t5],4,rv_vl45);
fv rv_v47=f_load(&bn_sum[t5],4,rv_vl45);
fv rv_v48=f_add(rv_v47,rv_v46,rv_vl45);
f_store(&bn_sum[t5],4,rv_v48,rv_vl45);
}
t5+=(int)rv_vl45*1;
}
}
for(t4 = 0;t4 <= 7;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5] = bias[t5];
;
for(t9 = 0;t9 <= 2;t9++){
for(t11 = 2 * t9;t11 <= ((2 * t9) + 2);t11++){
{
t13 = 0;
while(t13<=(63)){
size_t rv_vl49=f_vl((size_t)(((63)-t13)/1+1));
{
fv rv_v50=f_load(&I[0][t9][(t7 - (2 * t9)) + t11][t13],4,rv_vl49);
fv rv_v51=f_load(&W[t9][((-2) * t9) + t11][t13][t5],256,rv_vl49);
fv rv_v52=f_mul(rv_v50,rv_v51,rv_vl49);
O[0][0][t7][t5]=f_red(rv_v52,O[0][0][t7][t5],rv_vl49);
}
t13+=(int)rv_vl49*1;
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
size_t rv_vl53=f_vl((size_t)(((63)-t13)/1+1));
{
fv rv_v54=f_load(&I[0][t9][(t7 - (2 * t9)) + t11][t13],4,rv_vl53);
fv rv_v55=f_load(&W[t9][((-2) * t9) + t11][t13][t5 + 1],256,rv_vl53);
fv rv_v56=f_mul(rv_v54,rv_v55,rv_vl53);
O[0][0][t7][t5 + 1]=f_red(rv_v56,O[0][0][t7][t5 + 1],rv_vl53);
}
t13+=(int)rv_vl53*1;
}
}
}
}
R[0][0][t7][t5 + 1] = (O[0][0][t7][t5 + 1] > 0.0f) ? (O[0][0][t7][t5 + 1]) : (0.0f);
;
bn_sum[t5 + 1] += R[0][0][t7][t5 + 1];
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
size_t rv_vl57=f_vl((size_t)(((63)-t13)/1+1));
{
fv rv_v58=f_load(&I[0][t9][(t7 - (2 * t9)) + t11][t13],4,rv_vl57);
fv rv_v59=f_load(&W[t9][((-2) * t9) + t11][t13][t5],256,rv_vl57);
fv rv_v60=f_mul(rv_v58,rv_v59,rv_vl57);
O[0][0][t7][t5]=f_red(rv_v60,O[0][0][t7][t5],rv_vl57);
}
t13+=(int)rv_vl57*1;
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
;
for(t11 = 0;t11 <= 2;t11++){
for(t13 = 2 * t11;t13 <= ((2 * t11) + 2);t13++){
{
t15 = 0;
while(t15<=(63)){
size_t rv_vl61=f_vl((size_t)(((63)-t15)/1+1));
{
fv rv_v62=f_load(&I[0][t7 + t11][(t9 - (2 * t11)) + t13][t15],4,rv_vl61);
fv rv_v63=f_load(&W[t11][((-2) * t11) + t13][t15][t5],256,rv_vl61);
fv rv_v64=f_mul(rv_v62,rv_v63,rv_vl61);
O[0][t7][t9][t5]=f_red(rv_v64,O[0][t7][t9][t5],rv_vl61);
}
t15+=(int)rv_vl61*1;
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
size_t rv_vl65=f_vl((size_t)(((63)-t15)/1+1));
{
fv rv_v66=f_load(&I[0][t7 + t11][(t9 - (2 * t11)) + t13][t15],4,rv_vl65);
fv rv_v67=f_load(&W[t11][((-2) * t11) + t13][t15][t5 + 1],256,rv_vl65);
fv rv_v68=f_mul(rv_v66,rv_v67,rv_vl65);
O[0][t7][t9][t5 + 1]=f_red(rv_v68,O[0][t7][t9][t5 + 1],rv_vl65);
}
t15+=(int)rv_vl65*1;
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
size_t rv_vl69=f_vl((size_t)(((63)-t15)/1+1));
{
fv rv_v70=f_load(&I[0][t7 + t11][(t9 - (2 * t11)) + t13][t15],4,rv_vl69);
fv rv_v71=f_load(&W[t11][((-2) * t11) + t13][t15][t5],256,rv_vl69);
fv rv_v72=f_mul(rv_v70,rv_v71,rv_vl69);
O[0][t7][t9][t5]=f_red(rv_v72,O[0][t7][t9][t5],rv_vl69);
}
t15+=(int)rv_vl69*1;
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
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
size_t rv_vl73=f_vl((size_t)(((63)-t17)/1+1));
{
fv rv_v74=f_load(&I[t7][t9 + t13][(t11 - (2 * t13)) + t15][t17],4,rv_vl73);
fv rv_v75=f_load(&W[t13][((-2) * t13) + t15][t17][t5],256,rv_vl73);
fv rv_v76=f_mul(rv_v74,rv_v75,rv_vl73);
O[t7][t9][t11][t5]=f_red(rv_v76,O[t7][t9][t11][t5],rv_vl73);
}
t17+=(int)rv_vl73*1;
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
size_t rv_vl77=f_vl((size_t)(((63)-t17)/1+1));
{
fv rv_v78=f_load(&I[t7][t9 + t13][(t11 - (2 * t13)) + t15][t17],4,rv_vl77);
fv rv_v79=f_load(&W[t13][((-2) * t13) + t15][t17][t5 + 1],256,rv_vl77);
fv rv_v80=f_mul(rv_v78,rv_v79,rv_vl77);
O[t7][t9][t11][t5 + 1]=f_red(rv_v80,O[t7][t9][t11][t5 + 1],rv_vl77);
}
t17+=(int)rv_vl77*1;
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
size_t rv_vl81=f_vl((size_t)(((63)-t17)/1+1));
{
fv rv_v82=f_load(&I[t7][t9 + t13][(t11 - (2 * t13)) + t15][t17],4,rv_vl81);
fv rv_v83=f_load(&W[t13][((-2) * t13) + t15][t17][t5],256,rv_vl81);
fv rv_v84=f_mul(rv_v82,rv_v83,rv_vl81);
O[t7][t9][t11][t5]=f_red(rv_v84,O[t7][t9][t11][t5],rv_vl81);
}
t17+=(int)rv_vl81*1;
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
size_t rv_vl85=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v86=f_load(&bn_sum[t5],4,rv_vl85);
fv rv_v87=f_splat((float)(1.0f / 8192),rv_vl85);
fv rv_v88=f_mul(rv_v86,rv_v87,rv_vl85);
f_store(&bn_mean[t5],4,rv_v88,rv_vl85);
}
t5+=(int)rv_vl85*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl89=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v90=f_splat((float)(1.0f - 0.1f),rv_vl89);
fv rv_v91=f_load(&bn_running_mean[t5],4,rv_vl89);
fv rv_v92=f_mul(rv_v90,rv_v91,rv_vl89);
fv rv_v93=f_splat((float)(0.1f),rv_vl89);
fv rv_v94=f_load(&bn_mean[t5],4,rv_vl89);
fv rv_v95=f_mul(rv_v93,rv_v94,rv_vl89);
fv rv_v96=f_add(rv_v92,rv_v95,rv_vl89);
f_store(&bn_running_mean[t5],4,rv_v96,rv_vl89);
}
t5+=(int)rv_vl89*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
for(t9 = 15;t9 <= 30;t9++){
{
t11 = 15;
while(t11<=(30)){
size_t rv_vl97=f_vl((size_t)(((30)-t11)/1+1));
{
fv rv_v98=f_load(&R[t7 - 31][t9 - 15][t11 - 15][t5],256,rv_vl97);
fv rv_v99=f_splat((float)(bn_mean[t5]),rv_vl97);
fv rv_v100=f_sub(rv_v98,rv_v99,rv_vl97);
fv rv_v101=f_mul(rv_v100,rv_v100,rv_vl97);
bn_sqsum[t5]=f_red(rv_v101,bn_sqsum[t5],rv_vl97);
}
t11+=(int)rv_vl97*1;
}
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl102=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v103=f_load(&bn_sqsum[t5],4,rv_vl102);
fv rv_v104=f_splat((float)(1.0f / 8192),rv_vl102);
fv rv_v105=f_mul(rv_v103,rv_v104,rv_vl102);
f_store(&bn_var[t5],4,rv_v105,rv_vl102);
}
t5+=(int)rv_vl102*1;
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
size_t rv_vl106=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v107=f_load(&R[0][0][0][t5],4,rv_vl106);
fv rv_v108=f_load(&bn_mean[t5],4,rv_vl106);
fv rv_v109=f_sub(rv_v107,rv_v108,rv_vl106);
fv rv_v110=f_load(&bn_invstd[0][t5],4,rv_vl106);
fv rv_v111=f_mul(rv_v109,rv_v110,rv_vl106);
f_store(&Xnorm[0][0][0][t5],4,rv_v111,rv_vl106);
}
t5+=(int)rv_vl106*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl112=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v113=f_load(&bn_gamma[t5],4,rv_vl112);
fv rv_v114=f_load(&Xnorm[0][0][0][t5],4,rv_vl112);
fv rv_v115=f_mul(rv_v113,rv_v114,rv_vl112);
fv rv_v116=f_load(&bn_beta[t5],4,rv_vl112);
fv rv_v117=f_add(rv_v115,rv_v116,rv_vl112);
f_store(&Y[0][0][0][t5],4,rv_v117,rv_vl112);
}
t5+=(int)rv_vl112*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl118=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v119=f_splat((float)(1.0f - 0.1f),rv_vl118);
fv rv_v120=f_load(&bn_running_var[t5],4,rv_vl118);
fv rv_v121=f_mul(rv_v119,rv_v120,rv_vl118);
fv rv_v122=f_splat((float)(0.1f),rv_vl118);
fv rv_v123=f_load(&bn_var[t5],4,rv_vl118);
fv rv_v124=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl118);
fv rv_v125=f_mul(rv_v123,rv_v124,rv_vl118);
fv rv_v126=f_mul(rv_v122,rv_v125,rv_vl118);
fv rv_v127=f_add(rv_v121,rv_v126,rv_vl118);
f_store(&bn_running_var[t5],4,rv_v127,rv_vl118);
}
t5+=(int)rv_vl118*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl128=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v129=f_load(&R[0][0][t7 - 30][t5],256,rv_vl128);
fv rv_v130=f_splat((float)(bn_mean[t5]),rv_vl128);
fv rv_v131=f_sub(rv_v129,rv_v130,rv_vl128);
fv rv_v132=f_splat((float)(bn_invstd[0][t5]),rv_vl128);
fv rv_v133=f_mul(rv_v131,rv_v132,rv_vl128);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v133,rv_vl128);
fv rv_v134=f_splat((float)(bn_gamma[t5]),rv_vl128);
fv rv_v135=f_mul(rv_v134,rv_v133,rv_vl128);
fv rv_v136=f_splat((float)(bn_beta[t5]),rv_vl128);
fv rv_v137=f_add(rv_v135,rv_v136,rv_vl128);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v137,rv_vl128);
}
t7+=(int)rv_vl128*1;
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
size_t rv_vl138=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v139=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl138);
fv rv_v140=f_splat((float)(bn_mean[t5]),rv_vl138);
fv rv_v141=f_sub(rv_v139,rv_v140,rv_vl138);
fv rv_v142=f_splat((float)(bn_invstd[0][t5]),rv_vl138);
fv rv_v143=f_mul(rv_v141,rv_v142,rv_vl138);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v143,rv_vl138);
fv rv_v144=f_splat((float)(bn_gamma[t5]),rv_vl138);
fv rv_v145=f_mul(rv_v144,rv_v143,rv_vl138);
fv rv_v146=f_splat((float)(bn_beta[t5]),rv_vl138);
fv rv_v147=f_add(rv_v145,rv_v146,rv_vl138);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v147,rv_vl138);
}
t9+=(int)rv_vl138*1;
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
size_t rv_vl148=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v149=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl148);
fv rv_v150=f_splat((float)(bn_mean[t5]),rv_vl148);
fv rv_v151=f_sub(rv_v149,rv_v150,rv_vl148);
fv rv_v152=f_splat((float)(bn_invstd[0][t5]),rv_vl148);
fv rv_v153=f_mul(rv_v151,rv_v152,rv_vl148);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v153,rv_vl148);
fv rv_v154=f_splat((float)(bn_gamma[t5]),rv_vl148);
fv rv_v155=f_mul(rv_v154,rv_v153,rv_vl148);
fv rv_v156=f_splat((float)(bn_beta[t5]),rv_vl148);
fv rv_v157=f_add(rv_v155,rv_v156,rv_vl148);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v157,rv_vl148);
}
t9+=(int)rv_vl148*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl158=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v159=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl158);
fv rv_v160=f_splat((float)(bn_mean[t5]),rv_vl158);
fv rv_v161=f_sub(rv_v159,rv_v160,rv_vl158);
fv rv_v162=f_splat((float)(bn_invstd[0][t5]),rv_vl158);
fv rv_v163=f_mul(rv_v161,rv_v162,rv_vl158);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v163,rv_vl158);
fv rv_v164=f_splat((float)(bn_gamma[t5]),rv_vl158);
fv rv_v165=f_mul(rv_v164,rv_v163,rv_vl158);
fv rv_v166=f_splat((float)(bn_beta[t5]),rv_vl158);
fv rv_v167=f_add(rv_v165,rv_v166,rv_vl158);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v167,rv_vl158);
fv rv_v168=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl158);
fv rv_v169=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl158);
mv rv_v170=f_ge(rv_v168,rv_v169,rv_vl158);
fv rv_v171=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl158);
mv rv_v172=f_ge(rv_v168,rv_v171,rv_vl158);
mv rv_v173=m_and(rv_v170,rv_v172,rv_vl158);
fv rv_v174=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl158);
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
i_store(&PoolIdx[0][t7 - 38][t9 - 38][t5],256,rv_v187,rv_vl158);
fv rv_v188=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl158);
fv rv_v189=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl158);
mv rv_v190=f_ge(rv_v188,rv_v189,rv_vl158);
fv rv_v191=f_sel(rv_v189,rv_v188,rv_v190,rv_vl158);
fv rv_v192=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl158);
fv rv_v193=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl158);
mv rv_v194=f_ge(rv_v192,rv_v193,rv_vl158);
fv rv_v195=f_sel(rv_v193,rv_v192,rv_v194,rv_vl158);
mv rv_v196=f_ge(rv_v191,rv_v195,rv_vl158);
fv rv_v197=f_sel(rv_v195,rv_v191,rv_v196,rv_vl158);
f_store(&P[0][t7 - 38][t9 - 38][t5],256,rv_v197,rv_vl158);
}
t9+=(int)rv_vl158*1;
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
size_t rv_vl198=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v199=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl198);
fv rv_v200=f_splat((float)(bn_mean[t5]),rv_vl198);
fv rv_v201=f_sub(rv_v199,rv_v200,rv_vl198);
fv rv_v202=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl198);
fv rv_v203=f_mul(rv_v201,rv_v202,rv_vl198);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v203,rv_vl198);
fv rv_v204=f_splat((float)(bn_gamma[t5]),rv_vl198);
fv rv_v205=f_mul(rv_v204,rv_v203,rv_vl198);
fv rv_v206=f_splat((float)(bn_beta[t5]),rv_vl198);
fv rv_v207=f_add(rv_v205,rv_v206,rv_vl198);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v207,rv_vl198);
}
t11+=(int)rv_vl198*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl208=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v209=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl208);
fv rv_v210=f_splat((float)(bn_mean[t5]),rv_vl208);
fv rv_v211=f_sub(rv_v209,rv_v210,rv_vl208);
fv rv_v212=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl208);
fv rv_v213=f_mul(rv_v211,rv_v212,rv_vl208);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v213,rv_vl208);
fv rv_v214=f_splat((float)(bn_gamma[t5]),rv_vl208);
fv rv_v215=f_mul(rv_v214,rv_v213,rv_vl208);
fv rv_v216=f_splat((float)(bn_beta[t5]),rv_vl208);
fv rv_v217=f_add(rv_v215,rv_v216,rv_vl208);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v217,rv_vl208);
}
t11+=(int)rv_vl208*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl218=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v219=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl218);
fv rv_v220=f_splat((float)(bn_mean[t5]),rv_vl218);
fv rv_v221=f_sub(rv_v219,rv_v220,rv_vl218);
fv rv_v222=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl218);
fv rv_v223=f_mul(rv_v221,rv_v222,rv_vl218);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v223,rv_vl218);
fv rv_v224=f_splat((float)(bn_gamma[t5]),rv_vl218);
fv rv_v225=f_mul(rv_v224,rv_v223,rv_vl218);
fv rv_v226=f_splat((float)(bn_beta[t5]),rv_vl218);
fv rv_v227=f_add(rv_v225,rv_v226,rv_vl218);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v227,rv_vl218);
fv rv_v228=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl218);
fv rv_v229=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl218);
mv rv_v230=f_ge(rv_v228,rv_v229,rv_vl218);
fv rv_v231=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl218);
mv rv_v232=f_ge(rv_v228,rv_v231,rv_vl218);
mv rv_v233=m_and(rv_v230,rv_v232,rv_vl218);
fv rv_v234=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl218);
mv rv_v235=f_ge(rv_v228,rv_v234,rv_vl218);
mv rv_v236=m_and(rv_v233,rv_v235,rv_vl218);
iv rv_v237=i_splat((int32_t)(0),rv_vl218);
mv rv_v238=f_ge(rv_v229,rv_v231,rv_vl218);
mv rv_v239=f_ge(rv_v229,rv_v234,rv_vl218);
mv rv_v240=m_and(rv_v238,rv_v239,rv_vl218);
iv rv_v241=i_splat((int32_t)(2),rv_vl218);
mv rv_v242=f_ge(rv_v231,rv_v234,rv_vl218);
iv rv_v243=i_splat((int32_t)(1),rv_vl218);
iv rv_v244=i_splat((int32_t)(3),rv_vl218);
iv rv_v245=i_sel(rv_v244,rv_v243,rv_v242,rv_vl218);
iv rv_v246=i_sel(rv_v245,rv_v241,rv_v240,rv_vl218);
iv rv_v247=i_sel(rv_v246,rv_v237,rv_v236,rv_vl218);
i_store(&PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v247,rv_vl218);
fv rv_v248=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl218);
fv rv_v249=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl218);
mv rv_v250=f_ge(rv_v248,rv_v249,rv_vl218);
fv rv_v251=f_sel(rv_v249,rv_v248,rv_v250,rv_vl218);
fv rv_v252=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl218);
fv rv_v253=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl218);
mv rv_v254=f_ge(rv_v252,rv_v253,rv_vl218);
fv rv_v255=f_sel(rv_v253,rv_v252,rv_v254,rv_vl218);
mv rv_v256=f_ge(rv_v251,rv_v255,rv_vl218);
fv rv_v257=f_sel(rv_v255,rv_v251,rv_v256,rv_vl218);
f_store(&P[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v257,rv_vl218);
}
t11+=(int)rv_vl218*1;
}
}
}
}
}
}
}
}
}

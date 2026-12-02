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
long v_origin;
size_t rv_region3_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region3_vl;z++) vr[0][z]=*(float*)((char*)(&O[t15][t17][t19][v_origin])+z*(4));
for(t21 = 0;t21 <= 63;t21++){
for(size_t z=0;z<rv_region3_vl;z++) vr[1][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region3_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region3_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin]+rv_region3_vl-1);
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region3_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region3_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin]+rv_region3_vl-1);
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[1][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region3_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region3_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin]+rv_region3_vl-1);
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region3_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region3_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin]+rv_region3_vl-1);
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z+1<rv_region3_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region3_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin]+rv_region3_vl-1);
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region3_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region3_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin]+rv_region3_vl-1);
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[0][z]);
}
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17][t19][v_origin])[z]=vr[0][z];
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
for(t2 = 0;t2 <= 7;t2++){
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl4=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v5=f_splat((float)(0.0f),rv_vl4);
f_store(&bn_sqsum[t5],4,rv_v5,rv_vl4);
}
t5+=(int)rv_vl4*1;
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl6=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v7=f_splat((float)(0.0f),rv_vl6);
f_store(&bn_sum[t5],4,rv_v7,rv_vl6);
}
t5+=(int)rv_vl6*1;
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
long v_origin;
size_t rv_region8_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region8_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[0][0]+=vr[1][z];
}
}
}
bn_sum[t5]=vr[0][0];
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl9=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v10=f_load(&bn_sum[t5],4,rv_vl9);
fv rv_v11=f_splat((float)(1.0f / 8192),rv_vl9);
fv rv_v12=f_mul(rv_v10,rv_v11,rv_vl9);
f_store(&bn_mean[t5],4,rv_v12,rv_vl9);
}
t5+=(int)rv_vl9*1;
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl13=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v14=f_splat((float)(1.0f - 0.1f),rv_vl13);
fv rv_v15=f_load(&bn_running_mean[t5],4,rv_vl13);
fv rv_v16=f_mul(rv_v14,rv_v15,rv_vl13);
fv rv_v17=f_splat((float)(0.1f),rv_vl13);
fv rv_v18=f_load(&bn_mean[t5],4,rv_vl13);
fv rv_v19=f_mul(rv_v17,rv_v18,rv_vl13);
fv rv_v20=f_add(rv_v16,rv_v19,rv_vl13);
f_store(&bn_running_mean[t5],4,rv_v20,rv_vl13);
}
t5+=(int)rv_vl13*1;
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
long v_origin;
size_t rv_region21_vl=16;float vr[32][16];
vr[0][0]=bn_sqsum[t5];
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
for(size_t z=0;z<rv_region21_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t5][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[3][z];
}
}
}
bn_sqsum[t5]=vr[0][0];
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl22=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v23=f_load(&bn_sqsum[t5],4,rv_vl22);
fv rv_v24=f_splat((float)(1.0f / 8192),rv_vl22);
fv rv_v25=f_mul(rv_v23,rv_v24,rv_vl22);
f_store(&bn_var[t5],4,rv_v25,rv_vl22);
}
t5+=(int)rv_vl22*1;
}
}
for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl26=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v27=f_load(&R[0][t5][0][0],1024,rv_vl26);
fv rv_v28=f_load(&bn_mean[t5],4,rv_vl26);
fv rv_v29=f_sub(rv_v27,rv_v28,rv_vl26);
fv rv_v30=f_load(&bn_invstd[0][t5],4,rv_vl26);
fv rv_v31=f_mul(rv_v29,rv_v30,rv_vl26);
f_store(&Xnorm[0][t5][0][0],1024,rv_v31,rv_vl26);
}
t5+=(int)rv_vl26*1;
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl32=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v33=f_load(&bn_gamma[t5],4,rv_vl32);
fv rv_v34=f_load(&Xnorm[0][t5][0][0],1024,rv_vl32);
fv rv_v35=f_mul(rv_v33,rv_v34,rv_vl32);
fv rv_v36=f_load(&bn_beta[t5],4,rv_vl32);
fv rv_v37=f_add(rv_v35,rv_v36,rv_vl32);
f_store(&Y[0][t5][0][0],1024,rv_v37,rv_vl32);
}
t5+=(int)rv_vl32*1;
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl38=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v39=f_splat((float)(1.0f - 0.1f),rv_vl38);
fv rv_v40=f_load(&bn_running_var[t5],4,rv_vl38);
fv rv_v41=f_mul(rv_v39,rv_v40,rv_vl38);
fv rv_v42=f_splat((float)(0.1f),rv_vl38);
fv rv_v43=f_load(&bn_var[t5],4,rv_vl38);
fv rv_v44=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl38);
fv rv_v45=f_mul(rv_v43,rv_v44,rv_vl38);
fv rv_v46=f_mul(rv_v42,rv_v45,rv_vl38);
fv rv_v47=f_add(rv_v41,rv_v46,rv_vl38);
f_store(&bn_running_var[t5],4,rv_v47,rv_vl38);
}
t5+=(int)rv_vl38*1;
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
{
t7 = 31;
while(t7<=(45)){
size_t rv_vl48=f_vl((size_t)(((45)-t7)/1+1));
{
fv rv_v49=f_load(&R[0][t5][0][t7 - 30],4,rv_vl48);
fv rv_v50=f_splat((float)(bn_mean[t5]),rv_vl48);
fv rv_v51=f_sub(rv_v49,rv_v50,rv_vl48);
fv rv_v52=f_splat((float)(bn_invstd[0][t5]),rv_vl48);
fv rv_v53=f_mul(rv_v51,rv_v52,rv_vl48);
f_store(&Xnorm[0][t5][0][t7 - 30],4,rv_v53,rv_vl48);
fv rv_v54=f_splat((float)(bn_gamma[t5]),rv_vl48);
fv rv_v55=f_mul(rv_v54,rv_v53,rv_vl48);
fv rv_v56=f_splat((float)(bn_beta[t5]),rv_vl48);
fv rv_v57=f_add(rv_v55,rv_v56,rv_vl48);
f_store(&Y[0][t5][0][t7 - 30],4,rv_v57,rv_vl48);
}
t7+=(int)rv_vl48*1;
}
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 31;t7 <= 45;t7++){
{
t9 = 30;
while(t9<=(45)){
size_t rv_vl58=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v59=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl58);
fv rv_v60=f_splat((float)(bn_mean[t5]),rv_vl58);
fv rv_v61=f_sub(rv_v59,rv_v60,rv_vl58);
fv rv_v62=f_splat((float)(bn_invstd[0][t5]),rv_vl58);
fv rv_v63=f_mul(rv_v61,rv_v62,rv_vl58);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v63,rv_vl58);
fv rv_v64=f_splat((float)(bn_gamma[t5]),rv_vl58);
fv rv_v65=f_mul(rv_v64,rv_v63,rv_vl58);
fv rv_v66=f_splat((float)(bn_beta[t5]),rv_vl58);
fv rv_v67=f_add(rv_v65,rv_v66,rv_vl58);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v67,rv_vl58);
}
t9+=(int)rv_vl58*1;
}
}
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 63;t7 <= 93;t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
for(t9 = 30;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(45)){
size_t rv_vl68=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v69=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl68);
fv rv_v70=f_splat((float)(bn_mean[t5]),rv_vl68);
fv rv_v71=f_sub(rv_v69,rv_v70,rv_vl68);
fv rv_v72=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl68);
fv rv_v73=f_mul(rv_v71,rv_v72,rv_vl68);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v73,rv_vl68);
fv rv_v74=f_splat((float)(bn_gamma[t5]),rv_vl68);
fv rv_v75=f_mul(rv_v74,rv_v73,rv_vl68);
fv rv_v76=f_splat((float)(bn_beta[t5]),rv_vl68);
fv rv_v77=f_add(rv_v75,rv_v76,rv_vl68);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v77,rv_vl68);
}
t11+=(int)rv_vl68*1;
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
size_t rv_vl78=f_vl((size_t)((((4 * t8) + 3)-t15)/1+1));
{
fv rv_v79=f_load(&Y[t9][t11][2 * t13][2 * t15],8,rv_vl78);
fv rv_v80=f_load(&Y[t9][t11][(2 * t13) + 1][2 * t15],8,rv_vl78);
mv rv_v81=f_ge(rv_v79,rv_v80,rv_vl78);
fv rv_v82=f_sel(rv_v80,rv_v79,rv_v81,rv_vl78);
fv rv_v83=f_load(&Y[t9][t11][2 * t13][(2 * t15) + 1],8,rv_vl78);
fv rv_v84=f_load(&Y[t9][t11][(2 * t13) + 1][(2 * t15) + 1],8,rv_vl78);
mv rv_v85=f_ge(rv_v83,rv_v84,rv_vl78);
fv rv_v86=f_sel(rv_v84,rv_v83,rv_v85,rv_vl78);
mv rv_v87=f_ge(rv_v82,rv_v86,rv_vl78);
fv rv_v88=f_sel(rv_v86,rv_v82,rv_v87,rv_vl78);
f_store(&P[t9][t11][t13][t15],4,rv_v88,rv_vl78);
fv rv_v89=f_load(&Y[t9][t11][2 * t13][2 * t15],8,rv_vl78);
fv rv_v90=f_load(&Y[t9][t11][(2 * t13) + 1][2 * t15],8,rv_vl78);
mv rv_v91=f_ge(rv_v89,rv_v90,rv_vl78);
fv rv_v92=f_load(&Y[t9][t11][2 * t13][(2 * t15) + 1],8,rv_vl78);
mv rv_v93=f_ge(rv_v89,rv_v92,rv_vl78);
mv rv_v94=m_and(rv_v91,rv_v93,rv_vl78);
fv rv_v95=f_load(&Y[t9][t11][(2 * t13) + 1][(2 * t15) + 1],8,rv_vl78);
mv rv_v96=f_ge(rv_v89,rv_v95,rv_vl78);
mv rv_v97=m_and(rv_v94,rv_v96,rv_vl78);
iv rv_v98=i_splat((int32_t)(0),rv_vl78);
mv rv_v99=f_ge(rv_v90,rv_v92,rv_vl78);
mv rv_v100=f_ge(rv_v90,rv_v95,rv_vl78);
mv rv_v101=m_and(rv_v99,rv_v100,rv_vl78);
iv rv_v102=i_splat((int32_t)(2),rv_vl78);
mv rv_v103=f_ge(rv_v92,rv_v95,rv_vl78);
iv rv_v104=i_splat((int32_t)(1),rv_vl78);
iv rv_v105=i_splat((int32_t)(3),rv_vl78);
iv rv_v106=i_sel(rv_v105,rv_v104,rv_v103,rv_vl78);
iv rv_v107=i_sel(rv_v106,rv_v102,rv_v101,rv_vl78);
iv rv_v108=i_sel(rv_v107,rv_v98,rv_v97,rv_vl78);
i_store(&PoolIdx[t9][t11][t13][t15],4,rv_v108,rv_vl78);
}
t15+=(int)rv_vl78*1;
}
}
}
}
}
}
}
}

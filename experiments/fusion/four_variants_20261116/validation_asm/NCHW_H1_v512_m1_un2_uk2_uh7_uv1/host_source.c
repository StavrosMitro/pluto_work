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
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = 2 * t4;t7 <= (((2 * t4) + 1) - 1);t7 += 2){
for(t9 = 0;t9 <= (15 - 6);t9 += 7){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl5=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v6=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7][t5][t9][t11],4,rv_v6,rv_vl5);
fv rv_v7=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7][t5 + 1][t9][t11],4,rv_v7,rv_vl5);
fv rv_v8=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7 + 1][t5][t9][t11],4,rv_v8,rv_vl5);
fv rv_v9=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7 + 1][t5 + 1][t9][t11],4,rv_v9,rv_vl5);
fv rv_v10=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7][t5][t9 + 1][t11],4,rv_v10,rv_vl5);
fv rv_v11=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7][t5 + 1][t9 + 1][t11],4,rv_v11,rv_vl5);
fv rv_v12=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7 + 1][t5][t9 + 1][t11],4,rv_v12,rv_vl5);
fv rv_v13=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7 + 1][t5 + 1][t9 + 1][t11],4,rv_v13,rv_vl5);
fv rv_v14=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7][t5][t9 + 2][t11],4,rv_v14,rv_vl5);
fv rv_v15=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7][t5 + 1][t9 + 2][t11],4,rv_v15,rv_vl5);
fv rv_v16=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7 + 1][t5][t9 + 2][t11],4,rv_v16,rv_vl5);
fv rv_v17=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7 + 1][t5 + 1][t9 + 2][t11],4,rv_v17,rv_vl5);
fv rv_v18=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7][t5][t9 + 3][t11],4,rv_v18,rv_vl5);
fv rv_v19=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7][t5 + 1][t9 + 3][t11],4,rv_v19,rv_vl5);
fv rv_v20=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7 + 1][t5][t9 + 3][t11],4,rv_v20,rv_vl5);
fv rv_v21=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7 + 1][t5 + 1][t9 + 3][t11],4,rv_v21,rv_vl5);
fv rv_v22=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7][t5][t9 + 4][t11],4,rv_v22,rv_vl5);
fv rv_v23=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7][t5 + 1][t9 + 4][t11],4,rv_v23,rv_vl5);
fv rv_v24=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7 + 1][t5][t9 + 4][t11],4,rv_v24,rv_vl5);
fv rv_v25=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7 + 1][t5 + 1][t9 + 4][t11],4,rv_v25,rv_vl5);
fv rv_v26=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7][t5][t9 + 5][t11],4,rv_v26,rv_vl5);
fv rv_v27=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7][t5 + 1][t9 + 5][t11],4,rv_v27,rv_vl5);
fv rv_v28=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7 + 1][t5][t9 + 5][t11],4,rv_v28,rv_vl5);
fv rv_v29=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7 + 1][t5 + 1][t9 + 5][t11],4,rv_v29,rv_vl5);
fv rv_v30=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7][t5][t9 + 6][t11],4,rv_v30,rv_vl5);
fv rv_v31=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7][t5 + 1][t9 + 6][t11],4,rv_v31,rv_vl5);
fv rv_v32=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7 + 1][t5][t9 + 6][t11],4,rv_v32,rv_vl5);
fv rv_v33=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7 + 1][t5 + 1][t9 + 6][t11],4,rv_v33,rv_vl5);
}
t11+=(int)rv_vl5*1;
}
}
{
long v_origin;
size_t rv_region34_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region34_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7 + 1][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[7][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[8][z]=*(float*)((char*)(&O[t7][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[9][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[10][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[11][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[12][z]=*(float*)((char*)(&O[t7][t5][t9 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&O[t7][t5][t9 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[17][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[18][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[19][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[20][z]=*(float*)((char*)(&O[t7][t5][t9 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[21][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[22][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[23][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[24][z]=*(float*)((char*)(&O[t7][t5][t9 + 6][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[25][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 6][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[26][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 6][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[27][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9 + 6][v_origin])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[1][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[2][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[5][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[6][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[9][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[10][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[13][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[14][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[14][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[17][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[18][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[20][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[21][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[22][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[23][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[24][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[25][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[25][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[26][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[26][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[27][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[1][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[2][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[5][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[6][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[9][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[10][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[13][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[14][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[14][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[17][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[18][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[20][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[21][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[22][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[23][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[24][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[25][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[25][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[26][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[26][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[27][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[1][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[2][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[5][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[6][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[9][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[10][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[13][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[14][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[18][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[21][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[22][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[24][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[25][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[25][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[26][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[26][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[27][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[1][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[2][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[5][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[6][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[9][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[10][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[13][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[14][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[14][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[17][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[18][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[20][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[21][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[22][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[23][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[24][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[25][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[25][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[26][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[26][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[27][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[1][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[2][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[5][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[6][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[9][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[10][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[13][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[14][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[14][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[17][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[18][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[20][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[21][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[22][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[23][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[24][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[25][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[25][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[26][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[26][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[27][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[1][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[2][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[5][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[6][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[9][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[10][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[13][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[14][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[18][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[21][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[22][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[24][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[25][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[25][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[26][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[26][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[27][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[1][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[2][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[5][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[6][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[9][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[10][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[13][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[14][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[14][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[17][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[18][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[20][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[21][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[22][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[23][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[24][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[25][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[25][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[26][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[26][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[27][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[1][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[2][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[5][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[6][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[9][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[10][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[13][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[14][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[14][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[17][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[18][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[20][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[21][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[22][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[23][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[24][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[25][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[25][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[26][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[26][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[27][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[1][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[2][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[5][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[6][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[9][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[10][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[13][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[14][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[18][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[21][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[22][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[24][z]);
for(size_t z=0;z<rv_region34_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++)vr[25][z]=__builtin_fmaf(vr[28][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[25][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[26][z]=__builtin_fmaf(vr[29][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[26][z]);
for(size_t z=0;z<rv_region34_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[27][z]);
}
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5][t9][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5 + 1][t9][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5][t9 + 1][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5 + 1][t9 + 1][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5][t9 + 1][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5 + 1][t9 + 1][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5][t9 + 2][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5 + 1][t9 + 2][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5][t9 + 2][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5 + 1][t9 + 2][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5][t9 + 3][v_origin])[z]=vr[12][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5 + 1][t9 + 3][v_origin])[z]=vr[13][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5][t9 + 3][v_origin])[z]=vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5 + 1][t9 + 3][v_origin])[z]=vr[15][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5][t9 + 4][v_origin])[z]=vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5 + 1][t9 + 4][v_origin])[z]=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5][t9 + 4][v_origin])[z]=vr[18][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5 + 1][t9 + 4][v_origin])[z]=vr[19][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5][t9 + 5][v_origin])[z]=vr[20][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5 + 1][t9 + 5][v_origin])[z]=vr[21][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5][t9 + 5][v_origin])[z]=vr[22][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5 + 1][t9 + 5][v_origin])[z]=vr[23][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5][t9 + 6][v_origin])[z]=vr[24][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7][t5 + 1][t9 + 6][v_origin])[z]=vr[25][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5][t9 + 6][v_origin])[z]=vr[26][z];
for(size_t z=0;z<rv_region34_vl;z++) (&O[t7 + 1][t5 + 1][t9 + 6][v_origin])[z]=vr[27][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5][t9][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5 + 1][t9][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5][t9 + 1][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5 + 1][t9 + 1][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5][t9 + 1][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5 + 1][t9 + 1][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5][t9 + 2][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5 + 1][t9 + 2][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5][t9 + 2][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5 + 1][t9 + 2][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5][t9 + 3][v_origin])[z]=vr[12][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5 + 1][t9 + 3][v_origin])[z]=vr[13][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[14][z]=vr[14][z]>0.0f?vr[14][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5][t9 + 3][v_origin])[z]=vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[15][z]=vr[15][z]>0.0f?vr[15][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5 + 1][t9 + 3][v_origin])[z]=vr[15][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[16][z]=vr[16][z]>0.0f?vr[16][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5][t9 + 4][v_origin])[z]=vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[17][z]>0.0f?vr[17][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5 + 1][t9 + 4][v_origin])[z]=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[18][z]=vr[18][z]>0.0f?vr[18][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5][t9 + 4][v_origin])[z]=vr[18][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[19][z]=vr[19][z]>0.0f?vr[19][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5 + 1][t9 + 4][v_origin])[z]=vr[19][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[20][z]=vr[20][z]>0.0f?vr[20][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5][t9 + 5][v_origin])[z]=vr[20][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[21][z]=vr[21][z]>0.0f?vr[21][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5 + 1][t9 + 5][v_origin])[z]=vr[21][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[22][z]=vr[22][z]>0.0f?vr[22][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5][t9 + 5][v_origin])[z]=vr[22][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[23][z]=vr[23][z]>0.0f?vr[23][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5 + 1][t9 + 5][v_origin])[z]=vr[23][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[24][z]=vr[24][z]>0.0f?vr[24][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5][t9 + 6][v_origin])[z]=vr[24][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[25][z]=vr[25][z]>0.0f?vr[25][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7][t5 + 1][t9 + 6][v_origin])[z]=vr[25][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[26][z]=vr[26][z]>0.0f?vr[26][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5][t9 + 6][v_origin])[z]=vr[26][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[27][z]=vr[27][z]>0.0f?vr[27][z]:0.0f;
for(size_t z=0;z<rv_region34_vl;z++) (&R[t7 + 1][t5 + 1][t9 + 6][v_origin])[z]=vr[27][z];
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl35=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v36=f_splat((float)(bias[t5]),rv_vl35);
f_store(&O[t7][t5][t9][t11],4,rv_v36,rv_vl35);
fv rv_v37=f_splat((float)(bias[t5 + 1]),rv_vl35);
f_store(&O[t7][t5 + 1][t9][t11],4,rv_v37,rv_vl35);
fv rv_v38=f_splat((float)(bias[t5]),rv_vl35);
f_store(&O[t7 + 1][t5][t9][t11],4,rv_v38,rv_vl35);
fv rv_v39=f_splat((float)(bias[t5 + 1]),rv_vl35);
f_store(&O[t7 + 1][t5 + 1][t9][t11],4,rv_v39,rv_vl35);
}
t11+=(int)rv_vl35*1;
}
}
{
long v_origin;
size_t rv_region40_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region40_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7 + 1][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9][v_origin])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region40_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region40_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region40_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region40_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[3][z]);
}
for(size_t z=0;z<rv_region40_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region40_vl;z++) (&O[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region40_vl;z++) (&O[t7 + 1][t5][t9][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region40_vl;z++) (&O[t7 + 1][t5 + 1][t9][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region40_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region40_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region40_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region40_vl;z++) (&R[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region40_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region40_vl;z++) (&R[t7 + 1][t5][t9][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region40_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region40_vl;z++) (&R[t7 + 1][t5 + 1][t9][v_origin])[z]=vr[3][z];
}
}
{
long v_origin;
size_t rv_region41_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(t9 = 0;t9 <= (15 - 6);t9 += 7){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region41_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region41_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region41_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 1][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 1][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region41_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region41_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 2][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 2][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region41_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region41_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 3][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 3][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region41_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region41_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 4][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 4][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region41_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region41_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 5][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 5][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region41_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region41_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 6][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 6][v_origin])+z*(0));
for(size_t z=0;z<rv_region41_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region41_vl;z++) vr[1][0]+=vr[3][z];
}
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region42_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(t9 = t9;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region42_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region42_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region42_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region42_vl;z++) vr[1][0]+=vr[3][z];
}
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region43_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(t9 = 0;t9 <= (15 - 6);t9 += 7){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region43_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7 + 1][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7 + 1][t5 + 1][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region43_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region43_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 1][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7 + 1][t5 + 1][t9 + 1][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region43_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region43_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 2][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7 + 1][t5 + 1][t9 + 2][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region43_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region43_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 3][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7 + 1][t5 + 1][t9 + 3][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region43_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region43_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 4][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7 + 1][t5 + 1][t9 + 4][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region43_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region43_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 5][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7 + 1][t5 + 1][t9 + 5][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region43_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region43_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 6][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7 + 1][t5 + 1][t9 + 6][v_origin])+z*(0));
for(size_t z=0;z<rv_region43_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region43_vl;z++) vr[1][0]+=vr[3][z];
}
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region44_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(t9 = t9;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region44_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7 + 1][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region44_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7 + 1][t5 + 1][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region44_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region44_vl;z++) vr[1][0]+=vr[3][z];
}
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= (15 - 6);t9 += 7){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl45=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v46=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7][t5][t9][t11],4,rv_v46,rv_vl45);
fv rv_v47=f_splat((float)(bias[t5 + 1]),rv_vl45);
f_store(&O[t7][t5 + 1][t9][t11],4,rv_v47,rv_vl45);
fv rv_v48=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7][t5][t9 + 1][t11],4,rv_v48,rv_vl45);
fv rv_v49=f_splat((float)(bias[t5 + 1]),rv_vl45);
f_store(&O[t7][t5 + 1][t9 + 1][t11],4,rv_v49,rv_vl45);
fv rv_v50=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7][t5][t9 + 2][t11],4,rv_v50,rv_vl45);
fv rv_v51=f_splat((float)(bias[t5 + 1]),rv_vl45);
f_store(&O[t7][t5 + 1][t9 + 2][t11],4,rv_v51,rv_vl45);
fv rv_v52=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7][t5][t9 + 3][t11],4,rv_v52,rv_vl45);
fv rv_v53=f_splat((float)(bias[t5 + 1]),rv_vl45);
f_store(&O[t7][t5 + 1][t9 + 3][t11],4,rv_v53,rv_vl45);
fv rv_v54=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7][t5][t9 + 4][t11],4,rv_v54,rv_vl45);
fv rv_v55=f_splat((float)(bias[t5 + 1]),rv_vl45);
f_store(&O[t7][t5 + 1][t9 + 4][t11],4,rv_v55,rv_vl45);
fv rv_v56=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7][t5][t9 + 5][t11],4,rv_v56,rv_vl45);
fv rv_v57=f_splat((float)(bias[t5 + 1]),rv_vl45);
f_store(&O[t7][t5 + 1][t9 + 5][t11],4,rv_v57,rv_vl45);
fv rv_v58=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7][t5][t9 + 6][t11],4,rv_v58,rv_vl45);
fv rv_v59=f_splat((float)(bias[t5 + 1]),rv_vl45);
f_store(&O[t7][t5 + 1][t9 + 6][t11],4,rv_v59,rv_vl45);
}
t11+=(int)rv_vl45*1;
}
}
{
long v_origin;
size_t rv_region60_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region60_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7][t5][t9 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[7][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[8][z]=*(float*)((char*)(&O[t7][t5][t9 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[9][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[10][z]=*(float*)((char*)(&O[t7][t5][t9 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[11][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[12][z]=*(float*)((char*)(&O[t7][t5][t9 + 6][v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++) vr[13][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 6][v_origin])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[1][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[2][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[5][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[6][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[9][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[10][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[13][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[0][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[3][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[4][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[7][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[8][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[11][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[12][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[1][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[2][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[5][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[6][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[9][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[10][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[13][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[0][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[3][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[4][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[7][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[8][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[11][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[12][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[1][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[2][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[5][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[6][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[9][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[10][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[13][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[0][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[3][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[4][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[7][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[8][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[11][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[12][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[1][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[2][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[5][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[6][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[9][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[10][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[13][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[0][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[3][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[4][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[7][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[8][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[11][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[12][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[1][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[2][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[5][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[6][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[9][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[10][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region60_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region60_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region60_vl;z++)vr[13][z]=__builtin_fmaf(vr[14][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[13][z]);
}
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5][t9 + 1][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5 + 1][t9 + 1][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5][t9 + 2][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5 + 1][t9 + 2][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5][t9 + 3][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5 + 1][t9 + 3][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5][t9 + 4][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5 + 1][t9 + 4][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5][t9 + 5][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5 + 1][t9 + 5][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5][t9 + 6][v_origin])[z]=vr[12][z];
for(size_t z=0;z<rv_region60_vl;z++) (&O[t7][t5 + 1][t9 + 6][v_origin])[z]=vr[13][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5][t9 + 1][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5 + 1][t9 + 1][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5][t9 + 2][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5 + 1][t9 + 2][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5][t9 + 3][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5 + 1][t9 + 3][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5][t9 + 4][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5 + 1][t9 + 4][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5][t9 + 5][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5 + 1][t9 + 5][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5][t9 + 6][v_origin])[z]=vr[12][z];
for(size_t z=0;z<rv_region60_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
for(size_t z=0;z<rv_region60_vl;z++) (&R[t7][t5 + 1][t9 + 6][v_origin])[z]=vr[13][z];
}
{
long v_origin;
size_t rv_region61_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region61_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region61_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region61_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region61_vl;z++) vr[1][0]+=vr[3][z];
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region62_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region62_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 1][v_origin])+z*(0));
for(size_t z=0;z<rv_region62_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 1][v_origin])+z*(0));
for(size_t z=0;z<rv_region62_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region62_vl;z++) vr[1][0]+=vr[3][z];
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region63_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region63_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 2][v_origin])+z*(0));
for(size_t z=0;z<rv_region63_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 2][v_origin])+z*(0));
for(size_t z=0;z<rv_region63_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region63_vl;z++) vr[1][0]+=vr[3][z];
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region64_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region64_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 3][v_origin])+z*(0));
for(size_t z=0;z<rv_region64_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 3][v_origin])+z*(0));
for(size_t z=0;z<rv_region64_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region64_vl;z++) vr[1][0]+=vr[3][z];
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region65_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region65_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 4][v_origin])+z*(0));
for(size_t z=0;z<rv_region65_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 4][v_origin])+z*(0));
for(size_t z=0;z<rv_region65_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[1][0]+=vr[3][z];
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region66_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region66_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 5][v_origin])+z*(0));
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 5][v_origin])+z*(0));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[3][z];
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region67_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region67_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 6][v_origin])+z*(0));
for(size_t z=0;z<rv_region67_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 6][v_origin])+z*(0));
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[1][0]+=vr[3][z];
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl68=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v69=f_splat((float)(bias[t5]),rv_vl68);
f_store(&O[t7][t5][t9][t11],4,rv_v69,rv_vl68);
fv rv_v70=f_splat((float)(bias[t5 + 1]),rv_vl68);
f_store(&O[t7][t5 + 1][t9][t11],4,rv_v70,rv_vl68);
}
t11+=(int)rv_vl68*1;
}
}
{
long v_origin;
size_t rv_region71_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region71_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5 + 1][t9][v_origin])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region71_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region71_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z+1<rv_region71_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region71_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]+rv_region71_vl-1);
for(size_t z=0;z<rv_region71_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region71_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region71_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region71_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]+rv_region71_vl-1);
for(size_t z=0;z<rv_region71_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region71_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region71_vl;z++)vr[0][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region71_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z+1<rv_region71_vl;z++) vr[3][z]=vr[3][z+1];vr[3][rv_region71_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]+rv_region71_vl-1);
for(size_t z=0;z<rv_region71_vl;z++)vr[0][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region71_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region71_vl;z++) vr[3][z]=vr[3][z+1];vr[3][rv_region71_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]+rv_region71_vl-1);
for(size_t z=0;z<rv_region71_vl;z++)vr[0][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region71_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region71_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region71_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z+1<rv_region71_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region71_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]+rv_region71_vl-1);
for(size_t z=0;z<rv_region71_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region71_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region71_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region71_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]+rv_region71_vl-1);
for(size_t z=0;z<rv_region71_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region71_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
}
for(size_t z=0;z<rv_region71_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region71_vl;z++) (&O[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region71_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region71_vl;z++) (&R[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
}
{
long v_origin;
size_t rv_region72_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region72_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region72_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region72_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region72_vl;z++) vr[1][0]+=vr[3][z];
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = 2 * t4;t7 <= (((2 * t4) + 1) - 1);t7 += 2){
for(t9 = 0;t9 <= (15 - 6);t9 += 7){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl73=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v74=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7][t5][t9][t11],4,rv_v74,rv_vl73);
fv rv_v75=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7 + 1][t5][t9][t11],4,rv_v75,rv_vl73);
fv rv_v76=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7][t5][t9 + 1][t11],4,rv_v76,rv_vl73);
fv rv_v77=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7 + 1][t5][t9 + 1][t11],4,rv_v77,rv_vl73);
fv rv_v78=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7][t5][t9 + 2][t11],4,rv_v78,rv_vl73);
fv rv_v79=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7 + 1][t5][t9 + 2][t11],4,rv_v79,rv_vl73);
fv rv_v80=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7][t5][t9 + 3][t11],4,rv_v80,rv_vl73);
fv rv_v81=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7 + 1][t5][t9 + 3][t11],4,rv_v81,rv_vl73);
fv rv_v82=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7][t5][t9 + 4][t11],4,rv_v82,rv_vl73);
fv rv_v83=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7 + 1][t5][t9 + 4][t11],4,rv_v83,rv_vl73);
fv rv_v84=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7][t5][t9 + 5][t11],4,rv_v84,rv_vl73);
fv rv_v85=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7 + 1][t5][t9 + 5][t11],4,rv_v85,rv_vl73);
fv rv_v86=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7][t5][t9 + 6][t11],4,rv_v86,rv_vl73);
fv rv_v87=f_splat((float)(bias[t5]),rv_vl73);
f_store(&O[t7 + 1][t5][t9 + 6][t11],4,rv_v87,rv_vl73);
}
t11+=(int)rv_vl73*1;
}
}
{
long v_origin;
size_t rv_region88_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region88_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7 + 1][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7][t5][t9 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[7][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[8][z]=*(float*)((char*)(&O[t7][t5][t9 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[9][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[10][z]=*(float*)((char*)(&O[t7][t5][t9 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[11][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[12][z]=*(float*)((char*)(&O[t7][t5][t9 + 6][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[13][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 6][v_origin])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region88_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[13][z]);
}
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7 + 1][t5][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7][t5][t9 + 1][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7 + 1][t5][t9 + 1][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7][t5][t9 + 2][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7 + 1][t5][t9 + 2][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7][t5][t9 + 3][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7 + 1][t5][t9 + 3][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7][t5][t9 + 4][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7 + 1][t5][t9 + 4][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7][t5][t9 + 5][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7 + 1][t5][t9 + 5][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7][t5][t9 + 6][v_origin])[z]=vr[12][z];
for(size_t z=0;z<rv_region88_vl;z++) (&O[t7 + 1][t5][t9 + 6][v_origin])[z]=vr[13][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7 + 1][t5][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7][t5][t9 + 1][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7 + 1][t5][t9 + 1][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7][t5][t9 + 2][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7 + 1][t5][t9 + 2][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7][t5][t9 + 3][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7 + 1][t5][t9 + 3][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7][t5][t9 + 4][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7 + 1][t5][t9 + 4][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7][t5][t9 + 5][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7 + 1][t5][t9 + 5][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7][t5][t9 + 6][v_origin])[z]=vr[12][z];
for(size_t z=0;z<rv_region88_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
for(size_t z=0;z<rv_region88_vl;z++) (&R[t7 + 1][t5][t9 + 6][v_origin])[z]=vr[13][z];
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl89=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v90=f_splat((float)(bias[t5]),rv_vl89);
f_store(&O[t7][t5][t9][t11],4,rv_v90,rv_vl89);
fv rv_v91=f_splat((float)(bias[t5]),rv_vl89);
f_store(&O[t7 + 1][t5][t9][t11],4,rv_v91,rv_vl89);
}
t11+=(int)rv_vl89*1;
}
}
{
long v_origin;
size_t rv_region92_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region92_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7 + 1][t5][t9][v_origin])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region92_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region92_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region92_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
}
for(size_t z=0;z<rv_region92_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region92_vl;z++) (&O[t7 + 1][t5][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region92_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region92_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region92_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region92_vl;z++) (&R[t7 + 1][t5][t9][v_origin])[z]=vr[1][z];
}
}
{
long v_origin;
size_t rv_region93_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(t9 = 0;t9 <= (15 - 6);t9 += 7){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region93_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region93_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region93_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 1][v_origin])+z*(0));
for(size_t z=0;z<rv_region93_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region93_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 2][v_origin])+z*(0));
for(size_t z=0;z<rv_region93_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region93_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 3][v_origin])+z*(0));
for(size_t z=0;z<rv_region93_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region93_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 4][v_origin])+z*(0));
for(size_t z=0;z<rv_region93_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region93_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 5][v_origin])+z*(0));
for(size_t z=0;z<rv_region93_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region93_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 6][v_origin])+z*(0));
for(size_t z=0;z<rv_region93_vl;z++) vr[0][0]+=vr[1][z];
}
}
for(t9 = t9;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region93_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region93_vl;z++) vr[0][0]+=vr[1][z];
}
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region94_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(t9 = 0;t9 <= (15 - 6);t9 += 7){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region94_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region94_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region94_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 1][v_origin])+z*(0));
for(size_t z=0;z<rv_region94_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region94_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 2][v_origin])+z*(0));
for(size_t z=0;z<rv_region94_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region94_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 3][v_origin])+z*(0));
for(size_t z=0;z<rv_region94_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region94_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 4][v_origin])+z*(0));
for(size_t z=0;z<rv_region94_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region94_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 5][v_origin])+z*(0));
for(size_t z=0;z<rv_region94_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region94_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 6][v_origin])+z*(0));
for(size_t z=0;z<rv_region94_vl;z++) vr[0][0]+=vr[1][z];
}
}
for(t9 = t9;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region94_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region94_vl;z++) vr[0][0]+=vr[1][z];
}
}
bn_sum[t5]=vr[0][0];
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 6);t9 += 7){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl95=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v96=f_splat((float)(bias[t5]),rv_vl95);
f_store(&O[t7][t5][t9][t11],4,rv_v96,rv_vl95);
fv rv_v97=f_splat((float)(bias[t5]),rv_vl95);
f_store(&O[t7][t5][t9 + 1][t11],4,rv_v97,rv_vl95);
fv rv_v98=f_splat((float)(bias[t5]),rv_vl95);
f_store(&O[t7][t5][t9 + 2][t11],4,rv_v98,rv_vl95);
fv rv_v99=f_splat((float)(bias[t5]),rv_vl95);
f_store(&O[t7][t5][t9 + 3][t11],4,rv_v99,rv_vl95);
fv rv_v100=f_splat((float)(bias[t5]),rv_vl95);
f_store(&O[t7][t5][t9 + 4][t11],4,rv_v100,rv_vl95);
fv rv_v101=f_splat((float)(bias[t5]),rv_vl95);
f_store(&O[t7][t5][t9 + 5][t11],4,rv_v101,rv_vl95);
fv rv_v102=f_splat((float)(bias[t5]),rv_vl95);
f_store(&O[t7][t5][t9 + 6][t11],4,rv_v102,rv_vl95);
}
t11+=(int)rv_vl95*1;
}
}
{
long v_origin;
size_t rv_region103_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region103_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7][t5][t9 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][t9 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5][t9 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7][t5][t9 + 6][v_origin])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[6][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[6][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[6][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[6][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 3) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 4) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][((t9 + 5) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region103_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 6) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region103_vl;z++)vr[6][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[6][z]);
}
for(size_t z=0;z<rv_region103_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region103_vl;z++) (&O[t7][t5][t9 + 1][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region103_vl;z++) (&O[t7][t5][t9 + 2][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region103_vl;z++) (&O[t7][t5][t9 + 3][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region103_vl;z++) (&O[t7][t5][t9 + 4][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region103_vl;z++) (&O[t7][t5][t9 + 5][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region103_vl;z++) (&O[t7][t5][t9 + 6][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region103_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region103_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region103_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region103_vl;z++) (&R[t7][t5][t9 + 1][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region103_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region103_vl;z++) (&R[t7][t5][t9 + 2][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region103_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region103_vl;z++) (&R[t7][t5][t9 + 3][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region103_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region103_vl;z++) (&R[t7][t5][t9 + 4][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region103_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region103_vl;z++) (&R[t7][t5][t9 + 5][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region103_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region103_vl;z++) (&R[t7][t5][t9 + 6][v_origin])[z]=vr[6][z];
}
{
long v_origin;
size_t rv_region104_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region104_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region104_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region105_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region105_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 1][v_origin])+z*(0));
for(size_t z=0;z<rv_region105_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region106_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region106_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 2][v_origin])+z*(0));
for(size_t z=0;z<rv_region106_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region107_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region107_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 3][v_origin])+z*(0));
for(size_t z=0;z<rv_region107_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region108_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region108_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 4][v_origin])+z*(0));
for(size_t z=0;z<rv_region108_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region109_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region109_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 5][v_origin])+z*(0));
for(size_t z=0;z<rv_region109_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region110_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region110_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 6][v_origin])+z*(0));
for(size_t z=0;z<rv_region110_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl111=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v112=f_splat((float)(bias[t5]),rv_vl111);
f_store(&O[t7][t5][t9][t11],4,rv_v112,rv_vl111);
}
t11+=(int)rv_vl111*1;
}
}
{
long v_origin;
size_t rv_region113_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region113_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region113_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region113_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region113_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region113_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region113_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]+rv_region113_vl-1);
for(size_t z=0;z<rv_region113_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region113_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region113_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]+rv_region113_vl-1);
for(size_t z=0;z<rv_region113_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region113_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region113_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region113_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region113_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]+rv_region113_vl-1);
for(size_t z=0;z<rv_region113_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region113_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region113_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]+rv_region113_vl-1);
for(size_t z=0;z<rv_region113_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region113_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z+1<rv_region113_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region113_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]+rv_region113_vl-1);
for(size_t z=0;z<rv_region113_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region113_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region113_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]+rv_region113_vl-1);
for(size_t z=0;z<rv_region113_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
}
for(size_t z=0;z<rv_region113_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region113_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region113_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
}
{
long v_origin;
size_t rv_region114_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region114_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region114_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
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
size_t rv_vl115=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v116=f_load(&bn_sum[t5],4,rv_vl115);
fv rv_v117=f_splat((float)(1.0f / 8192),rv_vl115);
fv rv_v118=f_mul(rv_v116,rv_v117,rv_vl115);
f_store(&bn_mean[t5],4,rv_v118,rv_vl115);
}
t5+=(int)rv_vl115*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl119=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v120=f_splat((float)(1.0f - 0.1f),rv_vl119);
fv rv_v121=f_load(&bn_running_mean[t5],4,rv_vl119);
fv rv_v122=f_mul(rv_v120,rv_v121,rv_vl119);
fv rv_v123=f_splat((float)(0.1f),rv_vl119);
fv rv_v124=f_load(&bn_mean[t5],4,rv_vl119);
fv rv_v125=f_mul(rv_v123,rv_v124,rv_vl119);
fv rv_v126=f_add(rv_v122,rv_v125,rv_vl119);
f_store(&bn_running_mean[t5],4,rv_v126,rv_vl119);
}
t5+=(int)rv_vl119*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 28);t5 += 29){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region127_vl=16;float vr[32][16];
vr[0][0]=bn_sqsum[t5];
vr[1][0]=bn_sqsum[t5 + 1];
vr[2][0]=bn_sqsum[t5 + 2];
vr[3][0]=bn_sqsum[t5 + 3];
vr[4][0]=bn_sqsum[t5 + 4];
vr[5][0]=bn_sqsum[t5 + 5];
vr[6][0]=bn_sqsum[t5 + 6];
vr[7][0]=bn_sqsum[t5 + 7];
vr[8][0]=bn_sqsum[t5 + 8];
vr[9][0]=bn_sqsum[t5 + 9];
vr[10][0]=bn_sqsum[t5 + 10];
vr[11][0]=bn_sqsum[t5 + 11];
vr[12][0]=bn_sqsum[t5 + 12];
vr[13][0]=bn_sqsum[t5 + 13];
vr[14][0]=bn_sqsum[t5 + 14];
vr[15][0]=bn_sqsum[t5 + 15];
vr[16][0]=bn_sqsum[t5 + 16];
vr[17][0]=bn_sqsum[t5 + 17];
vr[18][0]=bn_sqsum[t5 + 18];
vr[19][0]=bn_sqsum[t5 + 19];
vr[20][0]=bn_sqsum[t5 + 20];
vr[21][0]=bn_sqsum[t5 + 21];
vr[22][0]=bn_sqsum[t5 + 22];
vr[23][0]=bn_sqsum[t5 + 23];
vr[24][0]=bn_sqsum[t5 + 24];
vr[25][0]=bn_sqsum[t5 + 25];
vr[26][0]=bn_sqsum[t5 + 26];
vr[27][0]=bn_sqsum[t5 + 27];
vr[28][0]=bn_sqsum[t5 + 28];
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 1][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 1]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 2][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 2]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 3][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 3]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 4][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 4]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 5][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 6][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 6]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 7][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 7]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 8][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 8]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 9][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 9]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 10][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 10]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 11][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 11]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 12][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 12]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 13][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 13]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 14][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 14]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 15][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 15]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 16][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 16]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 17][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 17]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 18][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 18]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 19][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 19]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 20][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 20]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 21][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 21]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 22][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 22]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 23][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 23]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 24][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 24]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 25][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 25]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 26][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 26]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 27][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[26][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 27]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 28][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region127_vl;z++) vr[27][0]+=vr[31][z];
for(size_t z=0;z<rv_region127_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 28]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region127_vl;z++) vr[28][0]+=vr[31][z];
}
}
bn_sqsum[t5]=vr[0][0];
bn_sqsum[t5 + 1]=vr[1][0];
bn_sqsum[t5 + 2]=vr[2][0];
bn_sqsum[t5 + 3]=vr[3][0];
bn_sqsum[t5 + 4]=vr[4][0];
bn_sqsum[t5 + 5]=vr[5][0];
bn_sqsum[t5 + 6]=vr[6][0];
bn_sqsum[t5 + 7]=vr[7][0];
bn_sqsum[t5 + 8]=vr[8][0];
bn_sqsum[t5 + 9]=vr[9][0];
bn_sqsum[t5 + 10]=vr[10][0];
bn_sqsum[t5 + 11]=vr[11][0];
bn_sqsum[t5 + 12]=vr[12][0];
bn_sqsum[t5 + 13]=vr[13][0];
bn_sqsum[t5 + 14]=vr[14][0];
bn_sqsum[t5 + 15]=vr[15][0];
bn_sqsum[t5 + 16]=vr[16][0];
bn_sqsum[t5 + 17]=vr[17][0];
bn_sqsum[t5 + 18]=vr[18][0];
bn_sqsum[t5 + 19]=vr[19][0];
bn_sqsum[t5 + 20]=vr[20][0];
bn_sqsum[t5 + 21]=vr[21][0];
bn_sqsum[t5 + 22]=vr[22][0];
bn_sqsum[t5 + 23]=vr[23][0];
bn_sqsum[t5 + 24]=vr[24][0];
bn_sqsum[t5 + 25]=vr[25][0];
bn_sqsum[t5 + 26]=vr[26][0];
bn_sqsum[t5 + 27]=vr[27][0];
bn_sqsum[t5 + 28]=vr[28][0];
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region128_vl=16;float vr[32][16];
vr[0][0]=bn_sqsum[t5];
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
for(size_t z=0;z<rv_region128_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t5][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region128_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region128_vl;z++) vr[0][0]+=vr[3][z];
}
}
bn_sqsum[t5]=vr[0][0];
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl129=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v130=f_load(&bn_sqsum[t5],4,rv_vl129);
fv rv_v131=f_splat((float)(1.0f / 8192),rv_vl129);
fv rv_v132=f_mul(rv_v130,rv_v131,rv_vl129);
f_store(&bn_var[t5],4,rv_v132,rv_vl129);
}
t5+=(int)rv_vl129*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl133=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v134=f_load(&R[0][t5][0][0],1024,rv_vl133);
fv rv_v135=f_load(&bn_mean[t5],4,rv_vl133);
fv rv_v136=f_sub(rv_v134,rv_v135,rv_vl133);
fv rv_v137=f_load(&bn_invstd[0][t5],4,rv_vl133);
fv rv_v138=f_mul(rv_v136,rv_v137,rv_vl133);
f_store(&Xnorm[0][t5][0][0],1024,rv_v138,rv_vl133);
}
t5+=(int)rv_vl133*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl139=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v140=f_load(&bn_gamma[t5],4,rv_vl139);
fv rv_v141=f_load(&Xnorm[0][t5][0][0],1024,rv_vl139);
fv rv_v142=f_mul(rv_v140,rv_v141,rv_vl139);
fv rv_v143=f_load(&bn_beta[t5],4,rv_vl139);
fv rv_v144=f_add(rv_v142,rv_v143,rv_vl139);
f_store(&Y[0][t5][0][0],1024,rv_v144,rv_vl139);
}
t5+=(int)rv_vl139*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl145=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v146=f_splat((float)(1.0f - 0.1f),rv_vl145);
fv rv_v147=f_load(&bn_running_var[t5],4,rv_vl145);
fv rv_v148=f_mul(rv_v146,rv_v147,rv_vl145);
fv rv_v149=f_splat((float)(0.1f),rv_vl145);
fv rv_v150=f_load(&bn_var[t5],4,rv_vl145);
fv rv_v151=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl145);
fv rv_v152=f_mul(rv_v150,rv_v151,rv_vl145);
fv rv_v153=f_mul(rv_v149,rv_v152,rv_vl145);
fv rv_v154=f_add(rv_v148,rv_v153,rv_vl145);
f_store(&bn_running_var[t5],4,rv_v154,rv_vl145);
}
t5+=(int)rv_vl145*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl155=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v156=f_load(&R[0][t5][0][t7 - 30],4,rv_vl155);
fv rv_v157=f_splat((float)(bn_mean[t5]),rv_vl155);
fv rv_v158=f_sub(rv_v156,rv_v157,rv_vl155);
fv rv_v159=f_splat((float)(bn_invstd[0][t5]),rv_vl155);
fv rv_v160=f_mul(rv_v158,rv_v159,rv_vl155);
f_store(&Xnorm[0][t5][0][t7 - 30],4,rv_v160,rv_vl155);
fv rv_v161=f_splat((float)(bn_gamma[t5]),rv_vl155);
fv rv_v162=f_mul(rv_v161,rv_v160,rv_vl155);
fv rv_v163=f_splat((float)(bn_beta[t5]),rv_vl155);
fv rv_v164=f_add(rv_v162,rv_v163,rv_vl155);
f_store(&Y[0][t5][0][t7 - 30],4,rv_v164,rv_vl155);
}
t7+=(int)rv_vl155*1;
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
size_t rv_vl165=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v166=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl165);
fv rv_v167=f_splat((float)(bn_mean[t5]),rv_vl165);
fv rv_v168=f_sub(rv_v166,rv_v167,rv_vl165);
fv rv_v169=f_splat((float)(bn_invstd[0][t5]),rv_vl165);
fv rv_v170=f_mul(rv_v168,rv_v169,rv_vl165);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v170,rv_vl165);
fv rv_v171=f_splat((float)(bn_gamma[t5]),rv_vl165);
fv rv_v172=f_mul(rv_v171,rv_v170,rv_vl165);
fv rv_v173=f_splat((float)(bn_beta[t5]),rv_vl165);
fv rv_v174=f_add(rv_v172,rv_v173,rv_vl165);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v174,rv_vl165);
}
t9+=(int)rv_vl165*1;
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
size_t rv_vl175=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v176=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl175);
fv rv_v177=f_splat((float)(bn_mean[t5]),rv_vl175);
fv rv_v178=f_sub(rv_v176,rv_v177,rv_vl175);
fv rv_v179=f_splat((float)(bn_invstd[0][t5]),rv_vl175);
fv rv_v180=f_mul(rv_v178,rv_v179,rv_vl175);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v180,rv_vl175);
fv rv_v181=f_splat((float)(bn_gamma[t5]),rv_vl175);
fv rv_v182=f_mul(rv_v181,rv_v180,rv_vl175);
fv rv_v183=f_splat((float)(bn_beta[t5]),rv_vl175);
fv rv_v184=f_add(rv_v182,rv_v183,rv_vl175);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v184,rv_vl175);
}
t9+=(int)rv_vl175*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl185=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v186=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl185);
fv rv_v187=f_splat((float)(bn_mean[t5]),rv_vl185);
fv rv_v188=f_sub(rv_v186,rv_v187,rv_vl185);
fv rv_v189=f_splat((float)(bn_invstd[0][t5]),rv_vl185);
fv rv_v190=f_mul(rv_v188,rv_v189,rv_vl185);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v190,rv_vl185);
fv rv_v191=f_splat((float)(bn_gamma[t5]),rv_vl185);
fv rv_v192=f_mul(rv_v191,rv_v190,rv_vl185);
fv rv_v193=f_splat((float)(bn_beta[t5]),rv_vl185);
fv rv_v194=f_add(rv_v192,rv_v193,rv_vl185);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v194,rv_vl185);
fv rv_v195=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl185);
fv rv_v196=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl185);
mv rv_v197=f_ge(rv_v195,rv_v196,rv_vl185);
fv rv_v198=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl185);
mv rv_v199=f_ge(rv_v195,rv_v198,rv_vl185);
mv rv_v200=m_and(rv_v197,rv_v199,rv_vl185);
fv rv_v201=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl185);
mv rv_v202=f_ge(rv_v195,rv_v201,rv_vl185);
mv rv_v203=m_and(rv_v200,rv_v202,rv_vl185);
iv rv_v204=i_splat((int32_t)(0),rv_vl185);
mv rv_v205=f_ge(rv_v196,rv_v198,rv_vl185);
mv rv_v206=f_ge(rv_v196,rv_v201,rv_vl185);
mv rv_v207=m_and(rv_v205,rv_v206,rv_vl185);
iv rv_v208=i_splat((int32_t)(2),rv_vl185);
mv rv_v209=f_ge(rv_v198,rv_v201,rv_vl185);
iv rv_v210=i_splat((int32_t)(1),rv_vl185);
iv rv_v211=i_splat((int32_t)(3),rv_vl185);
iv rv_v212=i_sel(rv_v211,rv_v210,rv_v209,rv_vl185);
iv rv_v213=i_sel(rv_v212,rv_v208,rv_v207,rv_vl185);
iv rv_v214=i_sel(rv_v213,rv_v204,rv_v203,rv_vl185);
i_store(&PoolIdx[0][t5][t7 - 38][t9 - 38],4,rv_v214,rv_vl185);
fv rv_v215=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl185);
fv rv_v216=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl185);
mv rv_v217=f_ge(rv_v215,rv_v216,rv_vl185);
fv rv_v218=f_sel(rv_v216,rv_v215,rv_v217,rv_vl185);
fv rv_v219=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl185);
fv rv_v220=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl185);
mv rv_v221=f_ge(rv_v219,rv_v220,rv_vl185);
fv rv_v222=f_sel(rv_v220,rv_v219,rv_v221,rv_vl185);
mv rv_v223=f_ge(rv_v218,rv_v222,rv_vl185);
fv rv_v224=f_sel(rv_v222,rv_v218,rv_v223,rv_vl185);
f_store(&P[0][t5][t7 - 38][t9 - 38],4,rv_v224,rv_vl185);
}
t9+=(int)rv_vl185*1;
}
}
}
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
for(t9 = 30;t9 <= 37;t9++){
{
t11 = 30;
while(t11<=(45)){
size_t rv_vl225=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v226=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl225);
fv rv_v227=f_splat((float)(bn_mean[t5]),rv_vl225);
fv rv_v228=f_sub(rv_v226,rv_v227,rv_vl225);
fv rv_v229=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl225);
fv rv_v230=f_mul(rv_v228,rv_v229,rv_vl225);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v230,rv_vl225);
fv rv_v231=f_splat((float)(bn_gamma[t5]),rv_vl225);
fv rv_v232=f_mul(rv_v231,rv_v230,rv_vl225);
fv rv_v233=f_splat((float)(bn_beta[t5]),rv_vl225);
fv rv_v234=f_add(rv_v232,rv_v233,rv_vl225);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v234,rv_vl225);
}
t11+=(int)rv_vl225*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl235=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v236=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl235);
fv rv_v237=f_splat((float)(bn_mean[t5]),rv_vl235);
fv rv_v238=f_sub(rv_v236,rv_v237,rv_vl235);
fv rv_v239=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl235);
fv rv_v240=f_mul(rv_v238,rv_v239,rv_vl235);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v240,rv_vl235);
fv rv_v241=f_splat((float)(bn_gamma[t5]),rv_vl235);
fv rv_v242=f_mul(rv_v241,rv_v240,rv_vl235);
fv rv_v243=f_splat((float)(bn_beta[t5]),rv_vl235);
fv rv_v244=f_add(rv_v242,rv_v243,rv_vl235);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v244,rv_vl235);
}
t11+=(int)rv_vl235*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl245=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v246=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl245);
fv rv_v247=f_splat((float)(bn_mean[t5]),rv_vl245);
fv rv_v248=f_sub(rv_v246,rv_v247,rv_vl245);
fv rv_v249=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl245);
fv rv_v250=f_mul(rv_v248,rv_v249,rv_vl245);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v250,rv_vl245);
fv rv_v251=f_splat((float)(bn_gamma[t5]),rv_vl245);
fv rv_v252=f_mul(rv_v251,rv_v250,rv_vl245);
fv rv_v253=f_splat((float)(bn_beta[t5]),rv_vl245);
fv rv_v254=f_add(rv_v252,rv_v253,rv_vl245);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v254,rv_vl245);
fv rv_v255=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl245);
fv rv_v256=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl245);
mv rv_v257=f_ge(rv_v255,rv_v256,rv_vl245);
fv rv_v258=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl245);
mv rv_v259=f_ge(rv_v255,rv_v258,rv_vl245);
mv rv_v260=m_and(rv_v257,rv_v259,rv_vl245);
fv rv_v261=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl245);
mv rv_v262=f_ge(rv_v255,rv_v261,rv_vl245);
mv rv_v263=m_and(rv_v260,rv_v262,rv_vl245);
iv rv_v264=i_splat((int32_t)(0),rv_vl245);
mv rv_v265=f_ge(rv_v256,rv_v258,rv_vl245);
mv rv_v266=f_ge(rv_v256,rv_v261,rv_vl245);
mv rv_v267=m_and(rv_v265,rv_v266,rv_vl245);
iv rv_v268=i_splat((int32_t)(2),rv_vl245);
mv rv_v269=f_ge(rv_v258,rv_v261,rv_vl245);
iv rv_v270=i_splat((int32_t)(1),rv_vl245);
iv rv_v271=i_splat((int32_t)(3),rv_vl245);
iv rv_v272=i_sel(rv_v271,rv_v270,rv_v269,rv_vl245);
iv rv_v273=i_sel(rv_v272,rv_v268,rv_v267,rv_vl245);
iv rv_v274=i_sel(rv_v273,rv_v264,rv_v263,rv_vl245);
i_store(&PoolIdx[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v274,rv_vl245);
fv rv_v275=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl245);
fv rv_v276=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl245);
mv rv_v277=f_ge(rv_v275,rv_v276,rv_vl245);
fv rv_v278=f_sel(rv_v276,rv_v275,rv_v277,rv_vl245);
fv rv_v279=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl245);
fv rv_v280=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl245);
mv rv_v281=f_ge(rv_v279,rv_v280,rv_vl245);
fv rv_v282=f_sel(rv_v280,rv_v279,rv_v281,rv_vl245);
mv rv_v283=f_ge(rv_v278,rv_v282,rv_vl245);
fv rv_v284=f_sel(rv_v282,rv_v278,rv_v283,rv_vl245);
f_store(&P[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v284,rv_vl245);
}
t11+=(int)rv_vl245*1;
}
}
}
}
}
}
}
}
}

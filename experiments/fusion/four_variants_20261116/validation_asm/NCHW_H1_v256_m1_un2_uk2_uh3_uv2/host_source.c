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
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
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
}
t11+=(int)rv_vl5*1;
}
}
{
long v_origin;
size_t rv_region18_vl=8;float vr[32][8];
v_origin=0;
for(size_t z=0;z<rv_region18_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7 + 1][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[7][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[8][z]=*(float*)((char*)(&O[t7][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[9][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[10][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[11][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[12][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[13][z]=*(float*)((char*)(&O[t7][t5 + 1][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[14][z]=*(float*)((char*)(&O[t7 + 1][t5][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[15][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[16][z]=*(float*)((char*)(&O[t7][t5][t9 + 1][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[17][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 1][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[18][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 1][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[19][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9 + 1][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[20][z]=*(float*)((char*)(&O[t7][t5][t9 + 2][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[21][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 2][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[22][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 2][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[23][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9 + 2][v_origin + 8])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[2][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[4][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[9][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[2][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[4][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[9][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[2][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[4][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[9][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[2][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[4][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[9][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[2][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[4][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[9][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[2][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[4][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[9][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[2][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[4][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[9][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[2][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[4][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[9][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[2][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[4][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[9][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[14][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[14][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[16][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[17][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[17][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[18][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[19][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[20][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[21][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[23][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[14][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[14][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[16][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[17][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[17][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[18][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[19][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[20][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[21][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[23][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[14][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[16][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[17][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[18][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[19][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[21][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[14][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[14][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[16][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[17][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[17][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[18][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[19][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[20][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[21][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[23][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[14][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[14][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[16][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[17][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[17][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[18][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[19][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[20][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[21][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[23][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[14][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[16][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[17][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[18][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[19][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[21][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[14][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[14][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[16][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[17][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[17][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[18][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[19][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[20][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[21][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[23][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[14][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[14][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[16][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[17][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[17][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[18][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[19][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[20][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[21][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[23][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[14][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[16][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[17][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[18][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[19][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region18_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++)vr[21][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region18_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[23][z]);
}
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7 + 1][t5][t9][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7 + 1][t5 + 1][t9][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7][t5][t9 + 1][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7][t5 + 1][t9 + 1][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7 + 1][t5][t9 + 1][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7 + 1][t5 + 1][t9 + 1][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7][t5][t9 + 2][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7][t5 + 1][t9 + 2][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7 + 1][t5][t9 + 2][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7 + 1][t5 + 1][t9 + 2][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7][t5][t9][v_origin + 8])[z]=vr[12][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7][t5 + 1][t9][v_origin + 8])[z]=vr[13][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7 + 1][t5][t9][v_origin + 8])[z]=vr[14][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7 + 1][t5 + 1][t9][v_origin + 8])[z]=vr[15][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7][t5][t9 + 1][v_origin + 8])[z]=vr[16][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7][t5 + 1][t9 + 1][v_origin + 8])[z]=vr[17][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7 + 1][t5][t9 + 1][v_origin + 8])[z]=vr[18][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7 + 1][t5 + 1][t9 + 1][v_origin + 8])[z]=vr[19][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7][t5][t9 + 2][v_origin + 8])[z]=vr[20][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7][t5 + 1][t9 + 2][v_origin + 8])[z]=vr[21][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7 + 1][t5][t9 + 2][v_origin + 8])[z]=vr[22][z];
for(size_t z=0;z<rv_region18_vl;z++) (&O[t7 + 1][t5 + 1][t9 + 2][v_origin + 8])[z]=vr[23][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7 + 1][t5][t9][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7 + 1][t5 + 1][t9][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7][t5][t9 + 1][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7][t5 + 1][t9 + 1][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7 + 1][t5][t9 + 1][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7 + 1][t5 + 1][t9 + 1][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7][t5][t9 + 2][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7][t5 + 1][t9 + 2][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7 + 1][t5][t9 + 2][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7 + 1][t5 + 1][t9 + 2][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7][t5][t9][v_origin + 8])[z]=vr[12][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7][t5 + 1][t9][v_origin + 8])[z]=vr[13][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[14][z]=vr[14][z]>0.0f?vr[14][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7 + 1][t5][t9][v_origin + 8])[z]=vr[14][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[15][z]=vr[15][z]>0.0f?vr[15][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7 + 1][t5 + 1][t9][v_origin + 8])[z]=vr[15][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[16][z]=vr[16][z]>0.0f?vr[16][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7][t5][t9 + 1][v_origin + 8])[z]=vr[16][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[17][z]=vr[17][z]>0.0f?vr[17][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7][t5 + 1][t9 + 1][v_origin + 8])[z]=vr[17][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[18][z]=vr[18][z]>0.0f?vr[18][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7 + 1][t5][t9 + 1][v_origin + 8])[z]=vr[18][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[19][z]=vr[19][z]>0.0f?vr[19][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7 + 1][t5 + 1][t9 + 1][v_origin + 8])[z]=vr[19][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[20][z]=vr[20][z]>0.0f?vr[20][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7][t5][t9 + 2][v_origin + 8])[z]=vr[20][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[21][z]=vr[21][z]>0.0f?vr[21][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7][t5 + 1][t9 + 2][v_origin + 8])[z]=vr[21][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[22][z]=vr[22][z]>0.0f?vr[22][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7 + 1][t5][t9 + 2][v_origin + 8])[z]=vr[22][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[23][z]=vr[23][z]>0.0f?vr[23][z]:0.0f;
for(size_t z=0;z<rv_region18_vl;z++) (&R[t7 + 1][t5 + 1][t9 + 2][v_origin + 8])[z]=vr[23][z];
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl19=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v20=f_splat((float)(bias[t5]),rv_vl19);
f_store(&O[t7][t5][t9][t11],4,rv_v20,rv_vl19);
fv rv_v21=f_splat((float)(bias[t5 + 1]),rv_vl19);
f_store(&O[t7][t5 + 1][t9][t11],4,rv_v21,rv_vl19);
fv rv_v22=f_splat((float)(bias[t5]),rv_vl19);
f_store(&O[t7 + 1][t5][t9][t11],4,rv_v22,rv_vl19);
fv rv_v23=f_splat((float)(bias[t5 + 1]),rv_vl19);
f_store(&O[t7 + 1][t5 + 1][t9][t11],4,rv_v23,rv_vl19);
}
t11+=(int)rv_vl19*1;
}
}
{
long v_origin;
size_t rv_region24_vl=8;float vr[32][8];
v_origin=0;
for(size_t z=0;z<rv_region24_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7 + 1][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5 + 1][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7 + 1][t5][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++) vr[7][z]=*(float*)((char*)(&O[t7 + 1][t5 + 1][t9][v_origin + 8])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[2][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[2][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[2][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[2][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[2][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[2][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[2][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[2][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[2][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[6][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[6][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[6][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[6][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[6][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[6][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[6][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[6][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region24_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region24_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[6][z]=__builtin_fmaf(vr[9][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region24_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[7][z]);
}
for(size_t z=0;z<rv_region24_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region24_vl;z++) (&O[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region24_vl;z++) (&O[t7 + 1][t5][t9][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region24_vl;z++) (&O[t7 + 1][t5 + 1][t9][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region24_vl;z++) (&O[t7][t5][t9][v_origin + 8])[z]=vr[4][z];
for(size_t z=0;z<rv_region24_vl;z++) (&O[t7][t5 + 1][t9][v_origin + 8])[z]=vr[5][z];
for(size_t z=0;z<rv_region24_vl;z++) (&O[t7 + 1][t5][t9][v_origin + 8])[z]=vr[6][z];
for(size_t z=0;z<rv_region24_vl;z++) (&O[t7 + 1][t5 + 1][t9][v_origin + 8])[z]=vr[7][z];
for(size_t z=0;z<rv_region24_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region24_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region24_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region24_vl;z++) (&R[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region24_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region24_vl;z++) (&R[t7 + 1][t5][t9][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region24_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region24_vl;z++) (&R[t7 + 1][t5 + 1][t9][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region24_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region24_vl;z++) (&R[t7][t5][t9][v_origin + 8])[z]=vr[4][z];
for(size_t z=0;z<rv_region24_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region24_vl;z++) (&R[t7][t5 + 1][t9][v_origin + 8])[z]=vr[5][z];
for(size_t z=0;z<rv_region24_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region24_vl;z++) (&R[t7 + 1][t5][t9][v_origin + 8])[z]=vr[6][z];
for(size_t z=0;z<rv_region24_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region24_vl;z++) (&R[t7 + 1][t5 + 1][t9][v_origin + 8])[z]=vr[7][z];
}
}
{
long v_origin;
size_t rv_region25_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region25_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region25_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region25_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region25_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region25_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region25_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region25_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region25_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region25_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region25_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region25_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region25_vl;z++) vr[1][0]+=vr[3][z];
}
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region26_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(t9 = t9;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region26_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region26_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region26_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region26_vl;z++) vr[1][0]+=vr[3][z];
}
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region27_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region27_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7 + 1][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region27_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7 + 1][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region27_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region27_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region27_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region27_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7 + 1][t5 + 1][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region27_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region27_vl;z++) vr[1][0]+=vr[3][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region27_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region27_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7 + 1][t5 + 1][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region27_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region27_vl;z++) vr[1][0]+=vr[3][z];
}
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region28_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(t9 = t9;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region28_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7 + 1][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region28_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7 + 1][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region28_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region28_vl;z++) vr[1][0]+=vr[3][z];
}
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl29=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v30=f_splat((float)(bias[t5]),rv_vl29);
f_store(&O[t7][t5][t9][t11],4,rv_v30,rv_vl29);
fv rv_v31=f_splat((float)(bias[t5 + 1]),rv_vl29);
f_store(&O[t7][t5 + 1][t9][t11],4,rv_v31,rv_vl29);
fv rv_v32=f_splat((float)(bias[t5]),rv_vl29);
f_store(&O[t7][t5][t9 + 1][t11],4,rv_v32,rv_vl29);
fv rv_v33=f_splat((float)(bias[t5 + 1]),rv_vl29);
f_store(&O[t7][t5 + 1][t9 + 1][t11],4,rv_v33,rv_vl29);
fv rv_v34=f_splat((float)(bias[t5]),rv_vl29);
f_store(&O[t7][t5][t9 + 2][t11],4,rv_v34,rv_vl29);
fv rv_v35=f_splat((float)(bias[t5 + 1]),rv_vl29);
f_store(&O[t7][t5 + 1][t9 + 2][t11],4,rv_v35,rv_vl29);
}
t11+=(int)rv_vl29*1;
}
}
{
long v_origin;
size_t rv_region36_vl=8;float vr[32][8];
v_origin=0;
for(size_t z=0;z<rv_region36_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++) vr[7][z]=*(float*)((char*)(&O[t7][t5 + 1][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++) vr[8][z]=*(float*)((char*)(&O[t7][t5][t9 + 1][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++) vr[9][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 1][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++) vr[10][z]=*(float*)((char*)(&O[t7][t5][t9 + 2][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++) vr[11][z]=*(float*)((char*)(&O[t7][t5 + 1][t9 + 2][v_origin + 8])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[1][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[2][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[5][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[0][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[3][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[4][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[1][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[2][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[5][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[0][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[3][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[4][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[1][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[2][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[5][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[0][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[3][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[4][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[1][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[2][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[5][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[0][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[3][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[4][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[1][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[2][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[5][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[6][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[9][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[10][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[7][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[8][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[11][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[6][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[9][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[10][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[7][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[8][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[11][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[6][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[9][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[10][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[7][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[8][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[11][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[6][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[9][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[10][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[7][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[8][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[11][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[6][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region36_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region36_vl;z++)vr[9][z]=__builtin_fmaf(vr[12][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[10][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region36_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[11][z]);
}
for(size_t z=0;z<rv_region36_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region36_vl;z++) (&O[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region36_vl;z++) (&O[t7][t5][t9 + 1][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region36_vl;z++) (&O[t7][t5 + 1][t9 + 1][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region36_vl;z++) (&O[t7][t5][t9 + 2][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region36_vl;z++) (&O[t7][t5 + 1][t9 + 2][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region36_vl;z++) (&O[t7][t5][t9][v_origin + 8])[z]=vr[6][z];
for(size_t z=0;z<rv_region36_vl;z++) (&O[t7][t5 + 1][t9][v_origin + 8])[z]=vr[7][z];
for(size_t z=0;z<rv_region36_vl;z++) (&O[t7][t5][t9 + 1][v_origin + 8])[z]=vr[8][z];
for(size_t z=0;z<rv_region36_vl;z++) (&O[t7][t5 + 1][t9 + 1][v_origin + 8])[z]=vr[9][z];
for(size_t z=0;z<rv_region36_vl;z++) (&O[t7][t5][t9 + 2][v_origin + 8])[z]=vr[10][z];
for(size_t z=0;z<rv_region36_vl;z++) (&O[t7][t5 + 1][t9 + 2][v_origin + 8])[z]=vr[11][z];
for(size_t z=0;z<rv_region36_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region36_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region36_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region36_vl;z++) (&R[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region36_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region36_vl;z++) (&R[t7][t5][t9 + 1][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region36_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region36_vl;z++) (&R[t7][t5 + 1][t9 + 1][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region36_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region36_vl;z++) (&R[t7][t5][t9 + 2][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region36_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region36_vl;z++) (&R[t7][t5 + 1][t9 + 2][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region36_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region36_vl;z++) (&R[t7][t5][t9][v_origin + 8])[z]=vr[6][z];
for(size_t z=0;z<rv_region36_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region36_vl;z++) (&R[t7][t5 + 1][t9][v_origin + 8])[z]=vr[7][z];
for(size_t z=0;z<rv_region36_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region36_vl;z++) (&R[t7][t5][t9 + 1][v_origin + 8])[z]=vr[8][z];
for(size_t z=0;z<rv_region36_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region36_vl;z++) (&R[t7][t5 + 1][t9 + 1][v_origin + 8])[z]=vr[9][z];
for(size_t z=0;z<rv_region36_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
for(size_t z=0;z<rv_region36_vl;z++) (&R[t7][t5][t9 + 2][v_origin + 8])[z]=vr[10][z];
for(size_t z=0;z<rv_region36_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
for(size_t z=0;z<rv_region36_vl;z++) (&R[t7][t5 + 1][t9 + 2][v_origin + 8])[z]=vr[11][z];
}
{
long v_origin;
size_t rv_region37_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region37_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region37_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region37_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region37_vl;z++) vr[1][0]+=vr[3][z];
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region38_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region38_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region38_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region38_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region38_vl;z++) vr[1][0]+=vr[3][z];
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
{
long v_origin;
size_t rv_region39_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region39_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region39_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region39_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region39_vl;z++) vr[1][0]+=vr[3][z];
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl40=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v41=f_splat((float)(bias[t5]),rv_vl40);
f_store(&O[t7][t5][t9][t11],4,rv_v41,rv_vl40);
fv rv_v42=f_splat((float)(bias[t5 + 1]),rv_vl40);
f_store(&O[t7][t5 + 1][t9][t11],4,rv_v42,rv_vl40);
}
t11+=(int)rv_vl40*1;
}
}
{
long v_origin;
size_t rv_region43_vl=8;float vr[32][8];
v_origin=0;
for(size_t z=0;z<rv_region43_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region43_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region43_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region43_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7][t5 + 1][t9][v_origin + 8])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region43_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region43_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region43_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region43_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z+1<rv_region43_vl;z++) vr[4][z]=vr[4][z+1];vr[4][rv_region43_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]+rv_region43_vl-1);
for(size_t z=0;z<rv_region43_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region43_vl;z++) vr[4][z]=vr[4][z+1];vr[4][rv_region43_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]+rv_region43_vl-1);
for(size_t z=0;z<rv_region43_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[0][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region43_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region43_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z+1<rv_region43_vl;z++) vr[5][z]=vr[5][z+1];vr[5][rv_region43_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]+rv_region43_vl-1);
for(size_t z=0;z<rv_region43_vl;z++)vr[0][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region43_vl;z++) vr[5][z]=vr[5][z+1];vr[5][rv_region43_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]+rv_region43_vl-1);
for(size_t z=0;z<rv_region43_vl;z++)vr[0][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region43_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region43_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z+1<rv_region43_vl;z++) vr[4][z]=vr[4][z+1];vr[4][rv_region43_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]+rv_region43_vl-1);
for(size_t z=0;z<rv_region43_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region43_vl;z++) vr[4][z]=vr[4][z+1];vr[4][rv_region43_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]+rv_region43_vl-1);
for(size_t z=0;z<rv_region43_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[1][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region43_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region43_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z+1<rv_region43_vl;z++) vr[5][z]=vr[5][z+1];vr[5][rv_region43_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)]+rv_region43_vl-1);
for(size_t z=0;z<rv_region43_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region43_vl;z++) vr[5][z]=vr[5][z+1];vr[5][rv_region43_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)]+rv_region43_vl-1);
for(size_t z=0;z<rv_region43_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region43_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region43_vl;z++)vr[3][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z+1<rv_region43_vl;z++) vr[4][z]=vr[4][z+1];vr[4][rv_region43_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)]+rv_region43_vl-1);
for(size_t z=0;z<rv_region43_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[3][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region43_vl;z++) vr[4][z]=vr[4][z+1];vr[4][rv_region43_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)]+rv_region43_vl-1);
for(size_t z=0;z<rv_region43_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[3][z]=__builtin_fmaf(vr[4][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z+1<rv_region43_vl;z++) vr[5][z]=vr[5][z+1];vr[5][rv_region43_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)]+rv_region43_vl-1);
for(size_t z=0;z<rv_region43_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region43_vl;z++) vr[5][z]=vr[5][z+1];vr[5][rv_region43_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)]+rv_region43_vl-1);
for(size_t z=0;z<rv_region43_vl;z++)vr[2][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region43_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5 + 1][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[3][z]);
}
for(size_t z=0;z<rv_region43_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region43_vl;z++) (&O[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region43_vl;z++) (&O[t7][t5][t9][v_origin + 8])[z]=vr[2][z];
for(size_t z=0;z<rv_region43_vl;z++) (&O[t7][t5 + 1][t9][v_origin + 8])[z]=vr[3][z];
for(size_t z=0;z<rv_region43_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region43_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region43_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region43_vl;z++) (&R[t7][t5 + 1][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region43_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region43_vl;z++) (&R[t7][t5][t9][v_origin + 8])[z]=vr[2][z];
for(size_t z=0;z<rv_region43_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region43_vl;z++) (&R[t7][t5 + 1][t9][v_origin + 8])[z]=vr[3][z];
}
{
long v_origin;
size_t rv_region44_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region44_vl;z++) vr[2][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region44_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 1][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region44_vl;z++) vr[0][0]+=vr[2][z];
for(size_t z=0;z<rv_region44_vl;z++) vr[1][0]+=vr[3][z];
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
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl45=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v46=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7][t5][t9][t11],4,rv_v46,rv_vl45);
fv rv_v47=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7 + 1][t5][t9][t11],4,rv_v47,rv_vl45);
fv rv_v48=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7][t5][t9 + 1][t11],4,rv_v48,rv_vl45);
fv rv_v49=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7 + 1][t5][t9 + 1][t11],4,rv_v49,rv_vl45);
fv rv_v50=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7][t5][t9 + 2][t11],4,rv_v50,rv_vl45);
fv rv_v51=f_splat((float)(bias[t5]),rv_vl45);
f_store(&O[t7 + 1][t5][t9 + 2][t11],4,rv_v51,rv_vl45);
}
t11+=(int)rv_vl45*1;
}
}
{
long v_origin;
size_t rv_region52_vl=8;float vr[32][8];
v_origin=0;
for(size_t z=0;z<rv_region52_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7 + 1][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++) vr[7][z]=*(float*)((char*)(&O[t7 + 1][t5][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++) vr[8][z]=*(float*)((char*)(&O[t7][t5][t9 + 1][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++) vr[9][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 1][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++) vr[10][z]=*(float*)((char*)(&O[t7][t5][t9 + 2][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++) vr[11][z]=*(float*)((char*)(&O[t7 + 1][t5][t9 + 2][v_origin + 8])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[0][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[1][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[2][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[3][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[4][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[5][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[6][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[7][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[8][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[9][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[10][z]=__builtin_fmaf(vr[12][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region52_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7 + 1][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region52_vl;z++)vr[11][z]=__builtin_fmaf(vr[13][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[11][z]);
}
for(size_t z=0;z<rv_region52_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region52_vl;z++) (&O[t7 + 1][t5][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region52_vl;z++) (&O[t7][t5][t9 + 1][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region52_vl;z++) (&O[t7 + 1][t5][t9 + 1][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region52_vl;z++) (&O[t7][t5][t9 + 2][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region52_vl;z++) (&O[t7 + 1][t5][t9 + 2][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region52_vl;z++) (&O[t7][t5][t9][v_origin + 8])[z]=vr[6][z];
for(size_t z=0;z<rv_region52_vl;z++) (&O[t7 + 1][t5][t9][v_origin + 8])[z]=vr[7][z];
for(size_t z=0;z<rv_region52_vl;z++) (&O[t7][t5][t9 + 1][v_origin + 8])[z]=vr[8][z];
for(size_t z=0;z<rv_region52_vl;z++) (&O[t7 + 1][t5][t9 + 1][v_origin + 8])[z]=vr[9][z];
for(size_t z=0;z<rv_region52_vl;z++) (&O[t7][t5][t9 + 2][v_origin + 8])[z]=vr[10][z];
for(size_t z=0;z<rv_region52_vl;z++) (&O[t7 + 1][t5][t9 + 2][v_origin + 8])[z]=vr[11][z];
for(size_t z=0;z<rv_region52_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region52_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region52_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region52_vl;z++) (&R[t7 + 1][t5][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region52_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region52_vl;z++) (&R[t7][t5][t9 + 1][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region52_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region52_vl;z++) (&R[t7 + 1][t5][t9 + 1][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region52_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region52_vl;z++) (&R[t7][t5][t9 + 2][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region52_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region52_vl;z++) (&R[t7 + 1][t5][t9 + 2][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region52_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region52_vl;z++) (&R[t7][t5][t9][v_origin + 8])[z]=vr[6][z];
for(size_t z=0;z<rv_region52_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region52_vl;z++) (&R[t7 + 1][t5][t9][v_origin + 8])[z]=vr[7][z];
for(size_t z=0;z<rv_region52_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region52_vl;z++) (&R[t7][t5][t9 + 1][v_origin + 8])[z]=vr[8][z];
for(size_t z=0;z<rv_region52_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region52_vl;z++) (&R[t7 + 1][t5][t9 + 1][v_origin + 8])[z]=vr[9][z];
for(size_t z=0;z<rv_region52_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
for(size_t z=0;z<rv_region52_vl;z++) (&R[t7][t5][t9 + 2][v_origin + 8])[z]=vr[10][z];
for(size_t z=0;z<rv_region52_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
for(size_t z=0;z<rv_region52_vl;z++) (&R[t7 + 1][t5][t9 + 2][v_origin + 8])[z]=vr[11][z];
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl53=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v54=f_splat((float)(bias[t5]),rv_vl53);
f_store(&O[t7][t5][t9][t11],4,rv_v54,rv_vl53);
fv rv_v55=f_splat((float)(bias[t5]),rv_vl53);
f_store(&O[t7 + 1][t5][t9][t11],4,rv_v55,rv_vl53);
}
t11+=(int)rv_vl53*1;
}
}
{
long v_origin;
size_t rv_region56_vl=8;float vr[32][8];
v_origin=0;
for(size_t z=0;z<rv_region56_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7 + 1][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7 + 1][t5][t9][v_origin + 8])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region56_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7 + 1][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region56_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[3][z]);
}
for(size_t z=0;z<rv_region56_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region56_vl;z++) (&O[t7 + 1][t5][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region56_vl;z++) (&O[t7][t5][t9][v_origin + 8])[z]=vr[2][z];
for(size_t z=0;z<rv_region56_vl;z++) (&O[t7 + 1][t5][t9][v_origin + 8])[z]=vr[3][z];
for(size_t z=0;z<rv_region56_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region56_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region56_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region56_vl;z++) (&R[t7 + 1][t5][t9][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region56_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region56_vl;z++) (&R[t7][t5][t9][v_origin + 8])[z]=vr[2][z];
for(size_t z=0;z<rv_region56_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region56_vl;z++) (&R[t7 + 1][t5][t9][v_origin + 8])[z]=vr[3][z];
}
}
{
long v_origin;
size_t rv_region57_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region57_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region57_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region57_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region57_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region57_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region57_vl;z++) vr[0][0]+=vr[1][z];
}
}
for(t9 = t9;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region57_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region57_vl;z++) vr[0][0]+=vr[1][z];
}
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region58_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region58_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region58_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region58_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region58_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region58_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region58_vl;z++) vr[0][0]+=vr[1][z];
}
}
for(t9 = t9;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region58_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region58_vl;z++) vr[0][0]+=vr[1][z];
}
}
bn_sum[t5]=vr[0][0];
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl59=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v60=f_splat((float)(bias[t5]),rv_vl59);
f_store(&O[t7][t5][t9][t11],4,rv_v60,rv_vl59);
fv rv_v61=f_splat((float)(bias[t5]),rv_vl59);
f_store(&O[t7][t5][t9 + 1][t11],4,rv_v61,rv_vl59);
fv rv_v62=f_splat((float)(bias[t5]),rv_vl59);
f_store(&O[t7][t5][t9 + 2][t11],4,rv_v62,rv_vl59);
}
t11+=(int)rv_vl59*1;
}
}
{
long v_origin;
size_t rv_region63_vl=8;float vr[32][8];
v_origin=0;
for(size_t z=0;z<rv_region63_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][t9 + 1][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5][t9 + 2][v_origin + 8])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[0][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[2][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[1][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[0][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[2][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[1][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[0][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[2][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[1][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[0][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[2][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[1][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[0][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[2][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[4][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[3][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[5][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[4][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[3][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[5][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[4][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[3][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[5][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[4][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[3][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[5][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t11][((t9 + 1) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[4][z]=__builtin_fmaf(vr[6][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region63_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t11][((t9 + 2) - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z<rv_region63_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[5][z]);
}
for(size_t z=0;z<rv_region63_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region63_vl;z++) (&O[t7][t5][t9 + 1][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region63_vl;z++) (&O[t7][t5][t9 + 2][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region63_vl;z++) (&O[t7][t5][t9][v_origin + 8])[z]=vr[3][z];
for(size_t z=0;z<rv_region63_vl;z++) (&O[t7][t5][t9 + 1][v_origin + 8])[z]=vr[4][z];
for(size_t z=0;z<rv_region63_vl;z++) (&O[t7][t5][t9 + 2][v_origin + 8])[z]=vr[5][z];
for(size_t z=0;z<rv_region63_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region63_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region63_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region63_vl;z++) (&R[t7][t5][t9 + 1][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region63_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region63_vl;z++) (&R[t7][t5][t9 + 2][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region63_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region63_vl;z++) (&R[t7][t5][t9][v_origin + 8])[z]=vr[3][z];
for(size_t z=0;z<rv_region63_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region63_vl;z++) (&R[t7][t5][t9 + 1][v_origin + 8])[z]=vr[4][z];
for(size_t z=0;z<rv_region63_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region63_vl;z++) (&R[t7][t5][t9 + 2][v_origin + 8])[z]=vr[5][z];
}
{
long v_origin;
size_t rv_region64_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region64_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region64_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region65_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region65_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region66_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15)){
size_t rv_vl67=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v68=f_splat((float)(bias[t5]),rv_vl67);
f_store(&O[t7][t5][t9][t11],4,rv_v68,rv_vl67);
}
t11+=(int)rv_vl67*1;
}
}
{
long v_origin;
size_t rv_region69_vl=8;float vr[32][8];
v_origin=0;
for(size_t z=0;z<rv_region69_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5][t9][v_origin + 8])+z*(4));
for(t11 = 0;t11 <= 63;t11++){
for(size_t z=0;z<rv_region69_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region69_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region69_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region69_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + v_origin]+rv_region69_vl-1);
for(size_t z=0;z<rv_region69_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region69_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region69_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + v_origin]+rv_region69_vl-1);
for(size_t z=0;z<rv_region69_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region69_vl;z++)vr[0][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region69_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region69_vl;z++) vr[3][z]=vr[3][z+1];vr[3][rv_region69_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + v_origin]+rv_region69_vl-1);
for(size_t z=0;z<rv_region69_vl;z++)vr[0][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region69_vl;z++) vr[3][z]=vr[3][z+1];vr[3][rv_region69_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + v_origin]+rv_region69_vl-1);
for(size_t z=0;z<rv_region69_vl;z++)vr[0][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region69_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region69_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z+1<rv_region69_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region69_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + v_origin]+rv_region69_vl-1);
for(size_t z=0;z<rv_region69_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region69_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region69_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + v_origin]+rv_region69_vl-1);
for(size_t z=0;z<rv_region69_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region69_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region69_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z+1<rv_region69_vl;z++) vr[3][z]=vr[3][z+1];vr[3][rv_region69_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)) + (v_origin + 8)]+rv_region69_vl-1);
for(size_t z=0;z<rv_region69_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region69_vl;z++) vr[3][z]=vr[3][z+1];vr[3][rv_region69_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 0)][((((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)) + (v_origin + 8)]+rv_region69_vl-1);
for(size_t z=0;z<rv_region69_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 0)][(((-2) * t11) - (2 * ((2 * t11) + 0))) + (((2 * t11) + (2 * ((2 * t11) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region69_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region69_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z+1<rv_region69_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region69_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)) + (v_origin + 8)]+rv_region69_vl-1);
for(size_t z=0;z<rv_region69_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region69_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region69_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 1)][((((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)) + (v_origin + 8)]+rv_region69_vl-1);
for(size_t z=0;z<rv_region69_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 1)][(((-2) * t11) - (2 * ((2 * t11) + 1))) + (((2 * t11) + (2 * ((2 * t11) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region69_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z+1<rv_region69_vl;z++) vr[3][z]=vr[3][z+1];vr[3][rv_region69_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)) + (v_origin + 8)]+rv_region69_vl-1);
for(size_t z=0;z<rv_region69_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region69_vl;z++) vr[3][z]=vr[3][z+1];vr[3][rv_region69_vl-1]=*(&I[t7][t11][(t9 - (2 * t11)) + ((2 * t11) + 2)][((((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)) + (v_origin + 8)]+rv_region69_vl-1);
for(size_t z=0;z<rv_region69_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t5][t11][((-2) * t11) + ((2 * t11) + 2)][(((-2) * t11) - (2 * ((2 * t11) + 2))) + (((2 * t11) + (2 * ((2 * t11) + 2))) + 2)]),vr[1][z]);
}
for(size_t z=0;z<rv_region69_vl;z++) (&O[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region69_vl;z++) (&O[t7][t5][t9][v_origin + 8])[z]=vr[1][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region69_vl;z++) (&R[t7][t5][t9][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region69_vl;z++) (&R[t7][t5][t9][v_origin + 8])[z]=vr[1][z];
}
{
long v_origin;
size_t rv_region70_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region70_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[0][0]+=vr[1][z];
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
size_t rv_vl71=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v72=f_load(&bn_sum[t5],4,rv_vl71);
fv rv_v73=f_splat((float)(1.0f / 8192),rv_vl71);
fv rv_v74=f_mul(rv_v72,rv_v73,rv_vl71);
f_store(&bn_mean[t5],4,rv_v74,rv_vl71);
}
t5+=(int)rv_vl71*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl75=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v76=f_splat((float)(1.0f - 0.1f),rv_vl75);
fv rv_v77=f_load(&bn_running_mean[t5],4,rv_vl75);
fv rv_v78=f_mul(rv_v76,rv_v77,rv_vl75);
fv rv_v79=f_splat((float)(0.1f),rv_vl75);
fv rv_v80=f_load(&bn_mean[t5],4,rv_vl75);
fv rv_v81=f_mul(rv_v79,rv_v80,rv_vl75);
fv rv_v82=f_add(rv_v78,rv_v81,rv_vl75);
f_store(&bn_running_mean[t5],4,rv_v82,rv_vl75);
}
t5+=(int)rv_vl75*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 28);t5 += 29){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region83_vl=8;float vr[32][8];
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
for(v_origin=15;v_origin<(15)+16;v_origin+=8){
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 1][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 1]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 2][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 2]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 3][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 3]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 4][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 4]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 5][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 6][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 6]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 7][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 7]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 8][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 8]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 9][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 9]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 10][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 10]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 11][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 11]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 12][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 12]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 13][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 13]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 14][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 14]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 15][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 15]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 16][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 16]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 17][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 17]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 18][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 18]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 19][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 19]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 20][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 20]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 21][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 21]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 22][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 22]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 23][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 23]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 24][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 24]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 25][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 25]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 26][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 26]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 27][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[26][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 27]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 28][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region83_vl;z++) vr[27][0]+=vr[31][z];
for(size_t z=0;z<rv_region83_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 28]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region83_vl;z++) vr[28][0]+=vr[31][z];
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
size_t rv_region84_vl=8;float vr[32][8];
vr[0][0]=bn_sqsum[t5];
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=8){
for(size_t z=0;z<rv_region84_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t5][t9 - 15][v_origin - 15])+z*(4));
for(size_t z=0;z<rv_region84_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region84_vl;z++) vr[0][0]+=vr[3][z];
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
size_t rv_vl85=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v86=f_load(&bn_sqsum[t5],4,rv_vl85);
fv rv_v87=f_splat((float)(1.0f / 8192),rv_vl85);
fv rv_v88=f_mul(rv_v86,rv_v87,rv_vl85);
f_store(&bn_var[t5],4,rv_v88,rv_vl85);
}
t5+=(int)rv_vl85*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl89=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v90=f_load(&R[0][t5][0][0],1024,rv_vl89);
fv rv_v91=f_load(&bn_mean[t5],4,rv_vl89);
fv rv_v92=f_sub(rv_v90,rv_v91,rv_vl89);
fv rv_v93=f_load(&bn_invstd[0][t5],4,rv_vl89);
fv rv_v94=f_mul(rv_v92,rv_v93,rv_vl89);
f_store(&Xnorm[0][t5][0][0],1024,rv_v94,rv_vl89);
}
t5+=(int)rv_vl89*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl95=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v96=f_load(&bn_gamma[t5],4,rv_vl95);
fv rv_v97=f_load(&Xnorm[0][t5][0][0],1024,rv_vl95);
fv rv_v98=f_mul(rv_v96,rv_v97,rv_vl95);
fv rv_v99=f_load(&bn_beta[t5],4,rv_vl95);
fv rv_v100=f_add(rv_v98,rv_v99,rv_vl95);
f_store(&Y[0][t5][0][0],1024,rv_v100,rv_vl95);
}
t5+=(int)rv_vl95*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl101=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v102=f_splat((float)(1.0f - 0.1f),rv_vl101);
fv rv_v103=f_load(&bn_running_var[t5],4,rv_vl101);
fv rv_v104=f_mul(rv_v102,rv_v103,rv_vl101);
fv rv_v105=f_splat((float)(0.1f),rv_vl101);
fv rv_v106=f_load(&bn_var[t5],4,rv_vl101);
fv rv_v107=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl101);
fv rv_v108=f_mul(rv_v106,rv_v107,rv_vl101);
fv rv_v109=f_mul(rv_v105,rv_v108,rv_vl101);
fv rv_v110=f_add(rv_v104,rv_v109,rv_vl101);
f_store(&bn_running_var[t5],4,rv_v110,rv_vl101);
}
t5+=(int)rv_vl101*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl111=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v112=f_load(&R[0][t5][0][t7 - 30],4,rv_vl111);
fv rv_v113=f_splat((float)(bn_mean[t5]),rv_vl111);
fv rv_v114=f_sub(rv_v112,rv_v113,rv_vl111);
fv rv_v115=f_splat((float)(bn_invstd[0][t5]),rv_vl111);
fv rv_v116=f_mul(rv_v114,rv_v115,rv_vl111);
f_store(&Xnorm[0][t5][0][t7 - 30],4,rv_v116,rv_vl111);
fv rv_v117=f_splat((float)(bn_gamma[t5]),rv_vl111);
fv rv_v118=f_mul(rv_v117,rv_v116,rv_vl111);
fv rv_v119=f_splat((float)(bn_beta[t5]),rv_vl111);
fv rv_v120=f_add(rv_v118,rv_v119,rv_vl111);
f_store(&Y[0][t5][0][t7 - 30],4,rv_v120,rv_vl111);
}
t7+=(int)rv_vl111*1;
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
size_t rv_vl121=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v122=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl121);
fv rv_v123=f_splat((float)(bn_mean[t5]),rv_vl121);
fv rv_v124=f_sub(rv_v122,rv_v123,rv_vl121);
fv rv_v125=f_splat((float)(bn_invstd[0][t5]),rv_vl121);
fv rv_v126=f_mul(rv_v124,rv_v125,rv_vl121);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v126,rv_vl121);
fv rv_v127=f_splat((float)(bn_gamma[t5]),rv_vl121);
fv rv_v128=f_mul(rv_v127,rv_v126,rv_vl121);
fv rv_v129=f_splat((float)(bn_beta[t5]),rv_vl121);
fv rv_v130=f_add(rv_v128,rv_v129,rv_vl121);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v130,rv_vl121);
}
t9+=(int)rv_vl121*1;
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
size_t rv_vl131=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v132=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl131);
fv rv_v133=f_splat((float)(bn_mean[t5]),rv_vl131);
fv rv_v134=f_sub(rv_v132,rv_v133,rv_vl131);
fv rv_v135=f_splat((float)(bn_invstd[0][t5]),rv_vl131);
fv rv_v136=f_mul(rv_v134,rv_v135,rv_vl131);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v136,rv_vl131);
fv rv_v137=f_splat((float)(bn_gamma[t5]),rv_vl131);
fv rv_v138=f_mul(rv_v137,rv_v136,rv_vl131);
fv rv_v139=f_splat((float)(bn_beta[t5]),rv_vl131);
fv rv_v140=f_add(rv_v138,rv_v139,rv_vl131);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v140,rv_vl131);
}
t9+=(int)rv_vl131*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl141=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v142=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl141);
fv rv_v143=f_splat((float)(bn_mean[t5]),rv_vl141);
fv rv_v144=f_sub(rv_v142,rv_v143,rv_vl141);
fv rv_v145=f_splat((float)(bn_invstd[0][t5]),rv_vl141);
fv rv_v146=f_mul(rv_v144,rv_v145,rv_vl141);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v146,rv_vl141);
fv rv_v147=f_splat((float)(bn_gamma[t5]),rv_vl141);
fv rv_v148=f_mul(rv_v147,rv_v146,rv_vl141);
fv rv_v149=f_splat((float)(bn_beta[t5]),rv_vl141);
fv rv_v150=f_add(rv_v148,rv_v149,rv_vl141);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v150,rv_vl141);
fv rv_v151=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl141);
fv rv_v152=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl141);
mv rv_v153=f_ge(rv_v151,rv_v152,rv_vl141);
fv rv_v154=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl141);
mv rv_v155=f_ge(rv_v151,rv_v154,rv_vl141);
mv rv_v156=m_and(rv_v153,rv_v155,rv_vl141);
fv rv_v157=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl141);
mv rv_v158=f_ge(rv_v151,rv_v157,rv_vl141);
mv rv_v159=m_and(rv_v156,rv_v158,rv_vl141);
iv rv_v160=i_splat((int32_t)(0),rv_vl141);
mv rv_v161=f_ge(rv_v152,rv_v154,rv_vl141);
mv rv_v162=f_ge(rv_v152,rv_v157,rv_vl141);
mv rv_v163=m_and(rv_v161,rv_v162,rv_vl141);
iv rv_v164=i_splat((int32_t)(2),rv_vl141);
mv rv_v165=f_ge(rv_v154,rv_v157,rv_vl141);
iv rv_v166=i_splat((int32_t)(1),rv_vl141);
iv rv_v167=i_splat((int32_t)(3),rv_vl141);
iv rv_v168=i_sel(rv_v167,rv_v166,rv_v165,rv_vl141);
iv rv_v169=i_sel(rv_v168,rv_v164,rv_v163,rv_vl141);
iv rv_v170=i_sel(rv_v169,rv_v160,rv_v159,rv_vl141);
i_store(&PoolIdx[0][t5][t7 - 38][t9 - 38],4,rv_v170,rv_vl141);
fv rv_v171=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl141);
fv rv_v172=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl141);
mv rv_v173=f_ge(rv_v171,rv_v172,rv_vl141);
fv rv_v174=f_sel(rv_v172,rv_v171,rv_v173,rv_vl141);
fv rv_v175=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl141);
fv rv_v176=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl141);
mv rv_v177=f_ge(rv_v175,rv_v176,rv_vl141);
fv rv_v178=f_sel(rv_v176,rv_v175,rv_v177,rv_vl141);
mv rv_v179=f_ge(rv_v174,rv_v178,rv_vl141);
fv rv_v180=f_sel(rv_v178,rv_v174,rv_v179,rv_vl141);
f_store(&P[0][t5][t7 - 38][t9 - 38],4,rv_v180,rv_vl141);
}
t9+=(int)rv_vl141*1;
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
size_t rv_vl181=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v182=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl181);
fv rv_v183=f_splat((float)(bn_mean[t5]),rv_vl181);
fv rv_v184=f_sub(rv_v182,rv_v183,rv_vl181);
fv rv_v185=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl181);
fv rv_v186=f_mul(rv_v184,rv_v185,rv_vl181);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v186,rv_vl181);
fv rv_v187=f_splat((float)(bn_gamma[t5]),rv_vl181);
fv rv_v188=f_mul(rv_v187,rv_v186,rv_vl181);
fv rv_v189=f_splat((float)(bn_beta[t5]),rv_vl181);
fv rv_v190=f_add(rv_v188,rv_v189,rv_vl181);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v190,rv_vl181);
}
t11+=(int)rv_vl181*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl191=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v192=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl191);
fv rv_v193=f_splat((float)(bn_mean[t5]),rv_vl191);
fv rv_v194=f_sub(rv_v192,rv_v193,rv_vl191);
fv rv_v195=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl191);
fv rv_v196=f_mul(rv_v194,rv_v195,rv_vl191);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v196,rv_vl191);
fv rv_v197=f_splat((float)(bn_gamma[t5]),rv_vl191);
fv rv_v198=f_mul(rv_v197,rv_v196,rv_vl191);
fv rv_v199=f_splat((float)(bn_beta[t5]),rv_vl191);
fv rv_v200=f_add(rv_v198,rv_v199,rv_vl191);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v200,rv_vl191);
}
t11+=(int)rv_vl191*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl201=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v202=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl201);
fv rv_v203=f_splat((float)(bn_mean[t5]),rv_vl201);
fv rv_v204=f_sub(rv_v202,rv_v203,rv_vl201);
fv rv_v205=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl201);
fv rv_v206=f_mul(rv_v204,rv_v205,rv_vl201);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v206,rv_vl201);
fv rv_v207=f_splat((float)(bn_gamma[t5]),rv_vl201);
fv rv_v208=f_mul(rv_v207,rv_v206,rv_vl201);
fv rv_v209=f_splat((float)(bn_beta[t5]),rv_vl201);
fv rv_v210=f_add(rv_v208,rv_v209,rv_vl201);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v210,rv_vl201);
fv rv_v211=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl201);
fv rv_v212=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl201);
mv rv_v213=f_ge(rv_v211,rv_v212,rv_vl201);
fv rv_v214=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl201);
mv rv_v215=f_ge(rv_v211,rv_v214,rv_vl201);
mv rv_v216=m_and(rv_v213,rv_v215,rv_vl201);
fv rv_v217=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl201);
mv rv_v218=f_ge(rv_v211,rv_v217,rv_vl201);
mv rv_v219=m_and(rv_v216,rv_v218,rv_vl201);
iv rv_v220=i_splat((int32_t)(0),rv_vl201);
mv rv_v221=f_ge(rv_v212,rv_v214,rv_vl201);
mv rv_v222=f_ge(rv_v212,rv_v217,rv_vl201);
mv rv_v223=m_and(rv_v221,rv_v222,rv_vl201);
iv rv_v224=i_splat((int32_t)(2),rv_vl201);
mv rv_v225=f_ge(rv_v214,rv_v217,rv_vl201);
iv rv_v226=i_splat((int32_t)(1),rv_vl201);
iv rv_v227=i_splat((int32_t)(3),rv_vl201);
iv rv_v228=i_sel(rv_v227,rv_v226,rv_v225,rv_vl201);
iv rv_v229=i_sel(rv_v228,rv_v224,rv_v223,rv_vl201);
iv rv_v230=i_sel(rv_v229,rv_v220,rv_v219,rv_vl201);
i_store(&PoolIdx[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v230,rv_vl201);
fv rv_v231=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl201);
fv rv_v232=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl201);
mv rv_v233=f_ge(rv_v231,rv_v232,rv_vl201);
fv rv_v234=f_sel(rv_v232,rv_v231,rv_v233,rv_vl201);
fv rv_v235=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl201);
fv rv_v236=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl201);
mv rv_v237=f_ge(rv_v235,rv_v236,rv_vl201);
fv rv_v238=f_sel(rv_v236,rv_v235,rv_v237,rv_vl201);
mv rv_v239=f_ge(rv_v234,rv_v238,rv_vl201);
fv rv_v240=f_sel(rv_v238,rv_v234,rv_v239,rv_vl201);
f_store(&P[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v240,rv_vl201);
}
t11+=(int)rv_vl201*1;
}
}
}
}
}
}
}
}
}

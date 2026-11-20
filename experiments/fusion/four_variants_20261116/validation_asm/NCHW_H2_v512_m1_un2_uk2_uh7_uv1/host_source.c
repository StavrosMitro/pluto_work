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
{
for(t15 = 8 * t2;t15 <= (((8 * t2) + 7) - 1);t15 += 2){
for(t17 = 0;t17 <= (63 - 1);t17 += 2){
for(t19 = 0;t19 <= (15 - 6);t19 += 7){
long v_origin;
size_t rv_region3_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region3_vl;z++) vr[0][z]=*(float*)((char*)(&O[t15][t17][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][z]=*(float*)((char*)(&O[t15 + 1][t17][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][z]=*(float*)((char*)(&O[t15][t17 + 1][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][z]=*(float*)((char*)(&O[t15 + 1][t17 + 1][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][z]=*(float*)((char*)(&O[t15][t17][t19 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][z]=*(float*)((char*)(&O[t15 + 1][t17][t19 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][z]=*(float*)((char*)(&O[t15][t17 + 1][t19 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][z]=*(float*)((char*)(&O[t15 + 1][t17 + 1][t19 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][z]=*(float*)((char*)(&O[t15][t17][t19 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][z]=*(float*)((char*)(&O[t15 + 1][t17][t19 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][z]=*(float*)((char*)(&O[t15][t17 + 1][t19 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][z]=*(float*)((char*)(&O[t15 + 1][t17 + 1][t19 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][z]=*(float*)((char*)(&O[t15][t17][t19 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][z]=*(float*)((char*)(&O[t15 + 1][t17][t19 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][z]=*(float*)((char*)(&O[t15][t17 + 1][t19 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][z]=*(float*)((char*)(&O[t15 + 1][t17 + 1][t19 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][z]=*(float*)((char*)(&O[t15][t17][t19 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][z]=*(float*)((char*)(&O[t15 + 1][t17][t19 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][z]=*(float*)((char*)(&O[t15][t17 + 1][t19 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][z]=*(float*)((char*)(&O[t15 + 1][t17 + 1][t19 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][z]=*(float*)((char*)(&O[t15][t17][t19 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][z]=*(float*)((char*)(&O[t15 + 1][t17][t19 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][z]=*(float*)((char*)(&O[t15][t17 + 1][t19 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[23][z]=*(float*)((char*)(&O[t15 + 1][t17 + 1][t19 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&O[t15][t17][t19 + 6][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&O[t15 + 1][t17][t19 + 6][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&O[t15][t17 + 1][t19 + 6][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&O[t15 + 1][t17 + 1][t19 + 6][v_origin])+z*(4));
for(t21 = 0;t21 <= 63;t21++){
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[1][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[2][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[5][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[6][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[9][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[10][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[13][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[14][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[14][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[17][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[17][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[18][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[20][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[21][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[22][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[23][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[24][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[25][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[25][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[26][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[26][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[27][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[1][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[2][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[5][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[6][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[9][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[10][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[13][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[14][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[14][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[17][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[17][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[18][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[20][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[21][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[22][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[23][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[24][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[25][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[25][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[26][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[26][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[27][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[1][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[2][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[5][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[6][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[9][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[10][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[13][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[14][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[17][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[18][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[21][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[22][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[24][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[25][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[25][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[26][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[26][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[27][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[1][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[2][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[5][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[6][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[9][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[10][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[13][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[14][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[14][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[17][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[17][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[18][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[20][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[21][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[22][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[23][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[24][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[25][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[25][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[26][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[26][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[27][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[1][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[2][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[5][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[6][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[9][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[10][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[13][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[14][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[14][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[17][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[17][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[18][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[20][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[21][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[22][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[23][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[24][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[25][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[25][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[26][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[26][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[27][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[1][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[2][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[5][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[6][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[9][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[10][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[13][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[14][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[17][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[18][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[21][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[22][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[24][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[25][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[25][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[26][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[26][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[27][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[1][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[2][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[5][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[6][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[9][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[10][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[13][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[14][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[14][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[17][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[17][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[18][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[20][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[21][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[22][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[23][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[24][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[25][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[25][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[26][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[26][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[27][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[1][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[2][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[5][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[6][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[9][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[10][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[13][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[14][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[14][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[17][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[17][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[18][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[20][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[21][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[22][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[23][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[24][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[25][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[25][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[26][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[26][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[27][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[1][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[2][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[3][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[4][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[5][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[6][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[7][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[8][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[9][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[10][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[11][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[12][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[13][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[14][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[15][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[16][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[17][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[18][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[19][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[20][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[21][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[22][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[23][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[24][z]=__builtin_fmaf(vr[28][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[24][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[25][z]=__builtin_fmaf(vr[29][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[25][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[26][z]=__builtin_fmaf(vr[28][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[26][z]);
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++)vr[27][z]=__builtin_fmaf(vr[29][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[27][z]);
}
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17][t19][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17 + 1][t19][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17 + 1][t19][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17][t19 + 1][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17][t19 + 1][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17 + 1][t19 + 1][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17 + 1][t19 + 1][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17][t19 + 2][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17][t19 + 2][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17 + 1][t19 + 2][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17 + 1][t19 + 2][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17][t19 + 3][v_origin])[z]=vr[12][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17][t19 + 3][v_origin])[z]=vr[13][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17 + 1][t19 + 3][v_origin])[z]=vr[14][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17 + 1][t19 + 3][v_origin])[z]=vr[15][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17][t19 + 4][v_origin])[z]=vr[16][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17][t19 + 4][v_origin])[z]=vr[17][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17 + 1][t19 + 4][v_origin])[z]=vr[18][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17 + 1][t19 + 4][v_origin])[z]=vr[19][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17][t19 + 5][v_origin])[z]=vr[20][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17][t19 + 5][v_origin])[z]=vr[21][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17 + 1][t19 + 5][v_origin])[z]=vr[22][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17 + 1][t19 + 5][v_origin])[z]=vr[23][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17][t19 + 6][v_origin])[z]=vr[24][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17][t19 + 6][v_origin])[z]=vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15][t17 + 1][t19 + 6][v_origin])[z]=vr[26][z];
for(size_t z=0;z<rv_region3_vl;z++) (&O[t15 + 1][t17 + 1][t19 + 6][v_origin])[z]=vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17][t19][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17 + 1][t19][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17 + 1][t19][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17][t19 + 1][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17][t19 + 1][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17 + 1][t19 + 1][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17 + 1][t19 + 1][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17][t19 + 2][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17][t19 + 2][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17 + 1][t19 + 2][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17 + 1][t19 + 2][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17][t19 + 3][v_origin])[z]=vr[12][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17][t19 + 3][v_origin])[z]=vr[13][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[14][z]=vr[14][z]>0.0f?vr[14][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17 + 1][t19 + 3][v_origin])[z]=vr[14][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[15][z]=vr[15][z]>0.0f?vr[15][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17 + 1][t19 + 3][v_origin])[z]=vr[15][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[16][z]=vr[16][z]>0.0f?vr[16][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17][t19 + 4][v_origin])[z]=vr[16][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[17][z]=vr[17][z]>0.0f?vr[17][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17][t19 + 4][v_origin])[z]=vr[17][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[18][z]=vr[18][z]>0.0f?vr[18][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17 + 1][t19 + 4][v_origin])[z]=vr[18][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[19][z]=vr[19][z]>0.0f?vr[19][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17 + 1][t19 + 4][v_origin])[z]=vr[19][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[20][z]=vr[20][z]>0.0f?vr[20][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17][t19 + 5][v_origin])[z]=vr[20][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[21][z]=vr[21][z]>0.0f?vr[21][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17][t19 + 5][v_origin])[z]=vr[21][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[22][z]=vr[22][z]>0.0f?vr[22][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17 + 1][t19 + 5][v_origin])[z]=vr[22][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[23][z]=vr[23][z]>0.0f?vr[23][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17 + 1][t19 + 5][v_origin])[z]=vr[23][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[24][z]=vr[24][z]>0.0f?vr[24][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17][t19 + 6][v_origin])[z]=vr[24][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[25][z]=vr[25][z]>0.0f?vr[25][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17][t19 + 6][v_origin])[z]=vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[26][z]=vr[26][z]>0.0f?vr[26][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15][t17 + 1][t19 + 6][v_origin])[z]=vr[26][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[27][z]=vr[27][z]>0.0f?vr[27][z]:0.0f;
for(size_t z=0;z<rv_region3_vl;z++) (&R[t15 + 1][t17 + 1][t19 + 6][v_origin])[z]=vr[27][z];
}
for(t19 = t19;t19 <= 15;t19++){
long v_origin;
size_t rv_region4_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region4_vl;z++) vr[0][z]=*(float*)((char*)(&O[t15][t17][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[1][z]=*(float*)((char*)(&O[t15 + 1][t17][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][z]=*(float*)((char*)(&O[t15][t17 + 1][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[3][z]=*(float*)((char*)(&O[t15 + 1][t17 + 1][t19][v_origin])+z*(4));
for(t21 = 0;t21 <= 63;t21++){
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[0][z]=__builtin_fmaf(vr[4][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[1][z]=__builtin_fmaf(vr[5][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[4][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[2][z]=__builtin_fmaf(vr[4][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region4_vl;z++) vr[5][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++)vr[3][z]=__builtin_fmaf(vr[5][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[3][z]);
}
for(size_t z=0;z<rv_region4_vl;z++) (&O[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region4_vl;z++) (&O[t15 + 1][t17][t19][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region4_vl;z++) (&O[t15][t17 + 1][t19][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region4_vl;z++) (&O[t15 + 1][t17 + 1][t19][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region4_vl;z++) (&R[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region4_vl;z++) (&R[t15 + 1][t17][t19][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region4_vl;z++) (&R[t15][t17 + 1][t19][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region4_vl;z++) (&R[t15 + 1][t17 + 1][t19][v_origin])[z]=vr[3][z];
}
}
for(t17 = t17;t17 <= 63;t17++){
for(t19 = 0;t19 <= (15 - 6);t19 += 7){
long v_origin;
size_t rv_region5_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region5_vl;z++) vr[0][z]=*(float*)((char*)(&O[t15][t17][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[1][z]=*(float*)((char*)(&O[t15 + 1][t17][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[2][z]=*(float*)((char*)(&O[t15][t17][t19 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[3][z]=*(float*)((char*)(&O[t15 + 1][t17][t19 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[4][z]=*(float*)((char*)(&O[t15][t17][t19 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[5][z]=*(float*)((char*)(&O[t15 + 1][t17][t19 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[6][z]=*(float*)((char*)(&O[t15][t17][t19 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[7][z]=*(float*)((char*)(&O[t15 + 1][t17][t19 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[8][z]=*(float*)((char*)(&O[t15][t17][t19 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[9][z]=*(float*)((char*)(&O[t15 + 1][t17][t19 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[10][z]=*(float*)((char*)(&O[t15][t17][t19 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[11][z]=*(float*)((char*)(&O[t15 + 1][t17][t19 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&O[t15][t17][t19 + 6][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&O[t15 + 1][t17][t19 + 6][v_origin])+z*(4));
for(t21 = 0;t21 <= 63;t21++){
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15 + 1][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[13][z]);
}
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15 + 1][t17][t19][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15][t17][t19 + 1][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15 + 1][t17][t19 + 1][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15][t17][t19 + 2][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15 + 1][t17][t19 + 2][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15][t17][t19 + 3][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15 + 1][t17][t19 + 3][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15][t17][t19 + 4][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15 + 1][t17][t19 + 4][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15][t17][t19 + 5][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15 + 1][t17][t19 + 5][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15][t17][t19 + 6][v_origin])[z]=vr[12][z];
for(size_t z=0;z<rv_region5_vl;z++) (&O[t15 + 1][t17][t19 + 6][v_origin])[z]=vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15 + 1][t17][t19][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15][t17][t19 + 1][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15 + 1][t17][t19 + 1][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15][t17][t19 + 2][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15 + 1][t17][t19 + 2][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15][t17][t19 + 3][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15 + 1][t17][t19 + 3][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15][t17][t19 + 4][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15 + 1][t17][t19 + 4][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15][t17][t19 + 5][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15 + 1][t17][t19 + 5][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15][t17][t19 + 6][v_origin])[z]=vr[12][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
for(size_t z=0;z<rv_region5_vl;z++) (&R[t15 + 1][t17][t19 + 6][v_origin])[z]=vr[13][z];
}
for(t19 = t19;t19 <= 15;t19++){
long v_origin;
size_t rv_region6_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region6_vl;z++) vr[0][z]=*(float*)((char*)(&O[t15][t17][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[1][z]=*(float*)((char*)(&O[t15 + 1][t17][t19][v_origin])+z*(4));
for(t21 = 0;t21 <= 63;t21++){
for(size_t z=0;z<rv_region6_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[3][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[3][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[3][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[3][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[3][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[3][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[3][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[3][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region6_vl;z++) vr[3][z]=*(float*)((char*)(&I[t15 + 1][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[1][z]);
}
for(size_t z=0;z<rv_region6_vl;z++) (&O[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region6_vl;z++) (&O[t15 + 1][t17][t19][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region6_vl;z++) (&R[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region6_vl;z++) (&R[t15 + 1][t17][t19][v_origin])[z]=vr[1][z];
}
}
}
for(t15 = t15;t15 <= ((8 * t2) + 7);t15++){
{
for(t17 = 0;t17 <= (63 - 1);t17 += 2){
for(t19 = 0;t19 <= (15 - 6);t19 += 7){
long v_origin;
size_t rv_region7_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region7_vl;z++) vr[0][z]=*(float*)((char*)(&O[t15][t17][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][z]=*(float*)((char*)(&O[t15][t17 + 1][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[2][z]=*(float*)((char*)(&O[t15][t17][t19 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][z]=*(float*)((char*)(&O[t15][t17 + 1][t19 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][z]=*(float*)((char*)(&O[t15][t17][t19 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][z]=*(float*)((char*)(&O[t15][t17 + 1][t19 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[6][z]=*(float*)((char*)(&O[t15][t17][t19 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[7][z]=*(float*)((char*)(&O[t15][t17 + 1][t19 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[8][z]=*(float*)((char*)(&O[t15][t17][t19 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[9][z]=*(float*)((char*)(&O[t15][t17 + 1][t19 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[10][z]=*(float*)((char*)(&O[t15][t17][t19 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[11][z]=*(float*)((char*)(&O[t15][t17 + 1][t19 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&O[t15][t17][t19 + 6][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&O[t15][t17 + 1][t19 + 6][v_origin])+z*(4));
for(t21 = 0;t21 <= 63;t21++){
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[15][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[15][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[14][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[14][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[13][z]);
}
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17 + 1][t19][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17][t19 + 1][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17 + 1][t19 + 1][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17][t19 + 2][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17 + 1][t19 + 2][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17][t19 + 3][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17 + 1][t19 + 3][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17][t19 + 4][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17 + 1][t19 + 4][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17][t19 + 5][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17 + 1][t19 + 5][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17][t19 + 6][v_origin])[z]=vr[12][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t15][t17 + 1][t19 + 6][v_origin])[z]=vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17 + 1][t19][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17][t19 + 1][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17 + 1][t19 + 1][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17][t19 + 2][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17 + 1][t19 + 2][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17][t19 + 3][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17 + 1][t19 + 3][v_origin])[z]=vr[7][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17][t19 + 4][v_origin])[z]=vr[8][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17 + 1][t19 + 4][v_origin])[z]=vr[9][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17][t19 + 5][v_origin])[z]=vr[10][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17 + 1][t19 + 5][v_origin])[z]=vr[11][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17][t19 + 6][v_origin])[z]=vr[12][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t15][t17 + 1][t19 + 6][v_origin])[z]=vr[13][z];
}
for(t19 = t19;t19 <= 15;t19++){
long v_origin;
size_t rv_region8_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region8_vl;z++) vr[0][z]=*(float*)((char*)(&O[t15][t17][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[1][z]=*(float*)((char*)(&O[t15][t17 + 1][t19][v_origin])+z*(4));
for(t21 = 0;t21 <= 63;t21++){
for(size_t z=0;z<rv_region8_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region8_vl;z++) vr[3][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z+1<rv_region8_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region8_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin]+rv_region8_vl-1);
for(size_t z=0;z<rv_region8_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region8_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region8_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region8_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin]+rv_region8_vl-1);
for(size_t z=0;z<rv_region8_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region8_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region8_vl;z++)vr[0][z]=__builtin_fmaf(vr[3][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region8_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z+1<rv_region8_vl;z++) vr[3][z]=vr[3][z+1];vr[3][rv_region8_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin]+rv_region8_vl-1);
for(size_t z=0;z<rv_region8_vl;z++)vr[0][z]=__builtin_fmaf(vr[3][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region8_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region8_vl;z++) vr[3][z]=vr[3][z+1];vr[3][rv_region8_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin]+rv_region8_vl-1);
for(size_t z=0;z<rv_region8_vl;z++)vr[0][z]=__builtin_fmaf(vr[3][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region8_vl;z++)vr[1][z]=__builtin_fmaf(vr[3][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region8_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region8_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z+1<rv_region8_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region8_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin]+rv_region8_vl-1);
for(size_t z=0;z<rv_region8_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region8_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region8_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region8_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin]+rv_region8_vl-1);
for(size_t z=0;z<rv_region8_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region8_vl;z++)vr[1][z]=__builtin_fmaf(vr[2][z],(W[t17 + 1][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[1][z]);
}
for(size_t z=0;z<rv_region8_vl;z++) (&O[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region8_vl;z++) (&O[t15][t17 + 1][t19][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region8_vl;z++) (&R[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region8_vl;z++) (&R[t15][t17 + 1][t19][v_origin])[z]=vr[1][z];
}
}
for(t17 = t17;t17 <= 63;t17++){
{
for(t19 = 0;t19 <= (15 - 6);t19 += 7){
long v_origin;
size_t rv_region9_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region9_vl;z++) vr[0][z]=*(float*)((char*)(&O[t15][t17][t19][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][z]=*(float*)((char*)(&O[t15][t17][t19 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][z]=*(float*)((char*)(&O[t15][t17][t19 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][z]=*(float*)((char*)(&O[t15][t17][t19 + 3][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][z]=*(float*)((char*)(&O[t15][t17][t19 + 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[5][z]=*(float*)((char*)(&O[t15][t17][t19 + 5][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&O[t15][t17][t19 + 6][v_origin])+z*(4));
for(t21 = 0;t21 <= 63;t21++){
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 1) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 2) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 3) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 4) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t15][t21][((t19 + 5) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&I[t15][t21][((t19 + 6) - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[7][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[6][z]);
}
for(size_t z=0;z<rv_region9_vl;z++) (&O[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t15][t17][t19 + 1][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t15][t17][t19 + 2][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t15][t17][t19 + 3][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t15][t17][t19 + 4][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t15][t17][t19 + 5][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t15][t17][t19 + 6][v_origin])[z]=vr[6][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t15][t17][t19 + 1][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t15][t17][t19 + 2][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t15][t17][t19 + 3][v_origin])[z]=vr[3][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t15][t17][t19 + 4][v_origin])[z]=vr[4][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t15][t17][t19 + 5][v_origin])[z]=vr[5][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t15][t17][t19 + 6][v_origin])[z]=vr[6][z];
}
for(t19 = t19;t19 <= 15;t19++){
long v_origin;
size_t rv_region10_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region10_vl;z++) vr[0][z]=*(float*)((char*)(&O[t15][t17][t19][v_origin])+z*(4));
for(t21 = 0;t21 <= 63;t21++){
for(size_t z=0;z<rv_region10_vl;z++) vr[1][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region10_vl;z++) vr[2][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region10_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region10_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)) + v_origin]+rv_region10_vl-1);
for(size_t z=0;z<rv_region10_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region10_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region10_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 0)][((((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)) + v_origin]+rv_region10_vl-1);
for(size_t z=0;z<rv_region10_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 0)][(((-2) * t21) - (2 * ((2 * t21) + 0))) + (((2 * t21) + (2 * ((2 * t21) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region10_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region10_vl;z++) vr[1][z]=*(float*)((char*)(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region10_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region10_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)) + v_origin]+rv_region10_vl-1);
for(size_t z=0;z<rv_region10_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region10_vl;z++) vr[2][z]=vr[2][z+1];vr[2][rv_region10_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 1)][((((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)) + v_origin]+rv_region10_vl-1);
for(size_t z=0;z<rv_region10_vl;z++)vr[0][z]=__builtin_fmaf(vr[2][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 1)][(((-2) * t21) - (2 * ((2 * t21) + 1))) + (((2 * t21) + (2 * ((2 * t21) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region10_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z+1<rv_region10_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region10_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)) + v_origin]+rv_region10_vl-1);
for(size_t z=0;z<rv_region10_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region10_vl;z++) vr[1][z]=vr[1][z+1];vr[1][rv_region10_vl-1]=*(&I[t15][t21][(t19 - (2 * t21)) + ((2 * t21) + 2)][((((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)) + v_origin]+rv_region10_vl-1);
for(size_t z=0;z<rv_region10_vl;z++)vr[0][z]=__builtin_fmaf(vr[1][z],(W[t17][t21][((-2) * t21) + ((2 * t21) + 2)][(((-2) * t21) - (2 * ((2 * t21) + 2))) + (((2 * t21) + (2 * ((2 * t21) + 2))) + 2)]),vr[0][z]);
}
for(size_t z=0;z<rv_region10_vl;z++) (&O[t15][t17][t19][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region10_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region10_vl;z++) (&R[t15][t17][t19][v_origin])[z]=vr[0][z];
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
register int lbv;
register int ubv;
for(t2 = 0;t2 <= 15;t2++){
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl11=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v12=f_splat((float)(0.0f),rv_vl11);
f_store(&bn_sqsum[t5],4,rv_v12,rv_vl11);
}
t5+=(int)rv_vl11*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl13=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v14=f_splat((float)(0.0f),rv_vl13);
f_store(&bn_sum[t5],4,rv_v14,rv_vl13);
}
t5+=(int)rv_vl13*1;
}
}
{
for(t5 = 4 * t2;t5 <= (((4 * t2) + 3) - 3);t5 += 4){
long v_origin;
size_t rv_region15_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
vr[2][0]=bn_sum[t5 + 2];
vr[3][0]=bn_sum[t5 + 3];
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region15_vl;z++) vr[4][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region15_vl;z++) vr[5][z]=*(float*)((char*)(&R[t7][t5 + 1][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[4][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[4][z]=*(float*)((char*)(&R[t7][t5 + 2][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[5][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[5][z]=*(float*)((char*)(&R[t7][t5 + 3][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[4][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[5][z];
}
}
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
bn_sum[t5 + 2]=vr[2][0];
bn_sum[t5 + 3]=vr[3][0];
}
for(t5 = t5;t5 <= ((4 * t2) + 3);t5++){
long v_origin;
size_t rv_region16_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=16){
for(size_t z=0;z<rv_region16_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][t9][v_origin])+z*(0));
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[1][z];
}
}
}
bn_sum[t5]=vr[0][0];
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl17=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v18=f_load(&bn_sum[t5],4,rv_vl17);
fv rv_v19=f_splat((float)(1.0f / 8192),rv_vl17);
fv rv_v20=f_mul(rv_v18,rv_v19,rv_vl17);
f_store(&bn_mean[t5],4,rv_v20,rv_vl17);
}
t5+=(int)rv_vl17*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl21=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v22=f_splat((float)(1.0f - 0.1f),rv_vl21);
fv rv_v23=f_load(&bn_running_mean[t5],4,rv_vl21);
fv rv_v24=f_mul(rv_v22,rv_v23,rv_vl21);
fv rv_v25=f_splat((float)(0.1f),rv_vl21);
fv rv_v26=f_load(&bn_mean[t5],4,rv_vl21);
fv rv_v27=f_mul(rv_v25,rv_v26,rv_vl21);
fv rv_v28=f_add(rv_v24,rv_v27,rv_vl21);
f_store(&bn_running_mean[t5],4,rv_v28,rv_vl21);
}
t5+=(int)rv_vl21*1;
}
}
{
for(t5 = 4 * t2;t5 <= (((4 * t2) + 3) - 3);t5 += 4){
long v_origin;
size_t rv_region29_vl=16;float vr[32][16];
vr[0][0]=bn_sqsum[t5];
vr[1][0]=bn_sqsum[t5 + 1];
vr[2][0]=bn_sqsum[t5 + 2];
vr[3][0]=bn_sqsum[t5 + 3];
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
for(size_t z=0;z<rv_region29_vl;z++) vr[4][z]=*(float*)((char*)(&R[t7 - 31][t5][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region29_vl;z++){float d=vr[4][z]-(bn_mean[t5]);vr[6][z]=d*d;}
for(size_t z=0;z<rv_region29_vl;z++) vr[5][z]=*(float*)((char*)(&R[t7 - 31][t5 + 1][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region29_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region29_vl;z++){float d=vr[5][z]-(bn_mean[t5 + 1]);vr[6][z]=d*d;}
for(size_t z=0;z<rv_region29_vl;z++) vr[4][z]=*(float*)((char*)(&R[t7 - 31][t5 + 2][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region29_vl;z++) vr[1][0]+=vr[6][z];
for(size_t z=0;z<rv_region29_vl;z++){float d=vr[4][z]-(bn_mean[t5 + 2]);vr[6][z]=d*d;}
for(size_t z=0;z<rv_region29_vl;z++) vr[5][z]=*(float*)((char*)(&R[t7 - 31][t5 + 3][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region29_vl;z++) vr[2][0]+=vr[6][z];
for(size_t z=0;z<rv_region29_vl;z++){float d=vr[5][z]-(bn_mean[t5 + 3]);vr[6][z]=d*d;}
for(size_t z=0;z<rv_region29_vl;z++) vr[3][0]+=vr[6][z];
}
}
}
bn_sqsum[t5]=vr[0][0];
bn_sqsum[t5 + 1]=vr[1][0];
bn_sqsum[t5 + 2]=vr[2][0];
bn_sqsum[t5 + 3]=vr[3][0];
}
for(t5 = t5;t5 <= ((4 * t2) + 3);t5++){
long v_origin;
size_t rv_region30_vl=16;float vr[32][16];
vr[0][0]=bn_sqsum[t5];
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
for(size_t z=0;z<rv_region30_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t5][t9 - 15][v_origin - 15])+z*(0));
for(size_t z=0;z<rv_region30_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region30_vl;z++) vr[0][0]+=vr[3][z];
}
}
}
bn_sqsum[t5]=vr[0][0];
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl31=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v32=f_load(&bn_sqsum[t5],4,rv_vl31);
fv rv_v33=f_splat((float)(1.0f / 8192),rv_vl31);
fv rv_v34=f_mul(rv_v32,rv_v33,rv_vl31);
f_store(&bn_var[t5],4,rv_v34,rv_vl31);
}
t5+=(int)rv_vl31*1;
}
}
for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl35=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v36=f_load(&R[0][t5][0][0],1024,rv_vl35);
fv rv_v37=f_load(&bn_mean[t5],4,rv_vl35);
fv rv_v38=f_sub(rv_v36,rv_v37,rv_vl35);
fv rv_v39=f_load(&bn_invstd[0][t5],4,rv_vl35);
fv rv_v40=f_mul(rv_v38,rv_v39,rv_vl35);
f_store(&Xnorm[0][t5][0][0],1024,rv_v40,rv_vl35);
}
t5+=(int)rv_vl35*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl41=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v42=f_load(&bn_gamma[t5],4,rv_vl41);
fv rv_v43=f_load(&Xnorm[0][t5][0][0],1024,rv_vl41);
fv rv_v44=f_mul(rv_v42,rv_v43,rv_vl41);
fv rv_v45=f_load(&bn_beta[t5],4,rv_vl41);
fv rv_v46=f_add(rv_v44,rv_v45,rv_vl41);
f_store(&Y[0][t5][0][0],1024,rv_v46,rv_vl41);
}
t5+=(int)rv_vl41*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl47=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v48=f_splat((float)(1.0f - 0.1f),rv_vl47);
fv rv_v49=f_load(&bn_running_var[t5],4,rv_vl47);
fv rv_v50=f_mul(rv_v48,rv_v49,rv_vl47);
fv rv_v51=f_splat((float)(0.1f),rv_vl47);
fv rv_v52=f_load(&bn_var[t5],4,rv_vl47);
fv rv_v53=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl47);
fv rv_v54=f_mul(rv_v52,rv_v53,rv_vl47);
fv rv_v55=f_mul(rv_v51,rv_v54,rv_vl47);
fv rv_v56=f_add(rv_v50,rv_v55,rv_vl47);
f_store(&bn_running_var[t5],4,rv_v56,rv_vl47);
}
t5+=(int)rv_vl47*1;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
{
t7 = 31;
while(t7<=(45)){
size_t rv_vl57=f_vl((size_t)(((45)-t7)/1+1));
{
fv rv_v58=f_load(&R[0][t5][0][t7 - 30],4,rv_vl57);
fv rv_v59=f_splat((float)(bn_mean[t5]),rv_vl57);
fv rv_v60=f_sub(rv_v58,rv_v59,rv_vl57);
fv rv_v61=f_splat((float)(bn_invstd[0][t5]),rv_vl57);
fv rv_v62=f_mul(rv_v60,rv_v61,rv_vl57);
f_store(&Xnorm[0][t5][0][t7 - 30],4,rv_v62,rv_vl57);
fv rv_v63=f_splat((float)(bn_gamma[t5]),rv_vl57);
fv rv_v64=f_mul(rv_v63,rv_v62,rv_vl57);
fv rv_v65=f_splat((float)(bn_beta[t5]),rv_vl57);
fv rv_v66=f_add(rv_v64,rv_v65,rv_vl57);
f_store(&Y[0][t5][0][t7 - 30],4,rv_v66,rv_vl57);
}
t7+=(int)rv_vl57*1;
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 37;t7++){
{
t9 = 30;
while(t9<=(45)){
size_t rv_vl67=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v68=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl67);
fv rv_v69=f_splat((float)(bn_mean[t5]),rv_vl67);
fv rv_v70=f_sub(rv_v68,rv_v69,rv_vl67);
fv rv_v71=f_splat((float)(bn_invstd[0][t5]),rv_vl67);
fv rv_v72=f_mul(rv_v70,rv_v71,rv_vl67);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v72,rv_vl67);
fv rv_v73=f_splat((float)(bn_gamma[t5]),rv_vl67);
fv rv_v74=f_mul(rv_v73,rv_v72,rv_vl67);
fv rv_v75=f_splat((float)(bn_beta[t5]),rv_vl67);
fv rv_v76=f_add(rv_v74,rv_v75,rv_vl67);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v76,rv_vl67);
}
t9+=(int)rv_vl67*1;
}
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 38;t7 <= 45;t7++){
{
t9 = 30;
while(t9<=(37)){
size_t rv_vl77=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v78=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl77);
fv rv_v79=f_splat((float)(bn_mean[t5]),rv_vl77);
fv rv_v80=f_sub(rv_v78,rv_v79,rv_vl77);
fv rv_v81=f_splat((float)(bn_invstd[0][t5]),rv_vl77);
fv rv_v82=f_mul(rv_v80,rv_v81,rv_vl77);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v82,rv_vl77);
fv rv_v83=f_splat((float)(bn_gamma[t5]),rv_vl77);
fv rv_v84=f_mul(rv_v83,rv_v82,rv_vl77);
fv rv_v85=f_splat((float)(bn_beta[t5]),rv_vl77);
fv rv_v86=f_add(rv_v84,rv_v85,rv_vl77);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v86,rv_vl77);
}
t9+=(int)rv_vl77*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl87=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v88=f_load(&R[0][t5][t7 - 30][t9 - 30],4,rv_vl87);
fv rv_v89=f_splat((float)(bn_mean[t5]),rv_vl87);
fv rv_v90=f_sub(rv_v88,rv_v89,rv_vl87);
fv rv_v91=f_splat((float)(bn_invstd[0][t5]),rv_vl87);
fv rv_v92=f_mul(rv_v90,rv_v91,rv_vl87);
f_store(&Xnorm[0][t5][t7 - 30][t9 - 30],4,rv_v92,rv_vl87);
fv rv_v93=f_splat((float)(bn_gamma[t5]),rv_vl87);
fv rv_v94=f_mul(rv_v93,rv_v92,rv_vl87);
fv rv_v95=f_splat((float)(bn_beta[t5]),rv_vl87);
fv rv_v96=f_add(rv_v94,rv_v95,rv_vl87);
f_store(&Y[0][t5][t7 - 30][t9 - 30],4,rv_v96,rv_vl87);
fv rv_v97=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl87);
fv rv_v98=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl87);
mv rv_v99=f_ge(rv_v97,rv_v98,rv_vl87);
fv rv_v100=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl87);
mv rv_v101=f_ge(rv_v97,rv_v100,rv_vl87);
mv rv_v102=m_and(rv_v99,rv_v101,rv_vl87);
fv rv_v103=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl87);
mv rv_v104=f_ge(rv_v97,rv_v103,rv_vl87);
mv rv_v105=m_and(rv_v102,rv_v104,rv_vl87);
iv rv_v106=i_splat((int32_t)(0),rv_vl87);
mv rv_v107=f_ge(rv_v98,rv_v100,rv_vl87);
mv rv_v108=f_ge(rv_v98,rv_v103,rv_vl87);
mv rv_v109=m_and(rv_v107,rv_v108,rv_vl87);
iv rv_v110=i_splat((int32_t)(2),rv_vl87);
mv rv_v111=f_ge(rv_v100,rv_v103,rv_vl87);
iv rv_v112=i_splat((int32_t)(1),rv_vl87);
iv rv_v113=i_splat((int32_t)(3),rv_vl87);
iv rv_v114=i_sel(rv_v113,rv_v112,rv_v111,rv_vl87);
iv rv_v115=i_sel(rv_v114,rv_v110,rv_v109,rv_vl87);
iv rv_v116=i_sel(rv_v115,rv_v106,rv_v105,rv_vl87);
i_store(&PoolIdx[0][t5][t7 - 38][t9 - 38],4,rv_v116,rv_vl87);
fv rv_v117=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76],8,rv_vl87);
fv rv_v118=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76],8,rv_vl87);
mv rv_v119=f_ge(rv_v117,rv_v118,rv_vl87);
fv rv_v120=f_sel(rv_v118,rv_v117,rv_v119,rv_vl87);
fv rv_v121=f_load(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75],8,rv_vl87);
fv rv_v122=f_load(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75],8,rv_vl87);
mv rv_v123=f_ge(rv_v121,rv_v122,rv_vl87);
fv rv_v124=f_sel(rv_v122,rv_v121,rv_v123,rv_vl87);
mv rv_v125=f_ge(rv_v120,rv_v124,rv_vl87);
fv rv_v126=f_sel(rv_v124,rv_v120,rv_v125,rv_vl87);
f_store(&P[0][t5][t7 - 38][t9 - 38],4,rv_v126,rv_vl87);
}
t9+=(int)rv_vl87*1;
}
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 63;t7 <= 93;t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
for(t9 = 30;t9 <= 37;t9++){
{
t11 = 30;
while(t11<=(45)){
size_t rv_vl127=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v128=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl127);
fv rv_v129=f_splat((float)(bn_mean[t5]),rv_vl127);
fv rv_v130=f_sub(rv_v128,rv_v129,rv_vl127);
fv rv_v131=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl127);
fv rv_v132=f_mul(rv_v130,rv_v131,rv_vl127);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v132,rv_vl127);
fv rv_v133=f_splat((float)(bn_gamma[t5]),rv_vl127);
fv rv_v134=f_mul(rv_v133,rv_v132,rv_vl127);
fv rv_v135=f_splat((float)(bn_beta[t5]),rv_vl127);
fv rv_v136=f_add(rv_v134,rv_v135,rv_vl127);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v136,rv_vl127);
}
t11+=(int)rv_vl127*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl137=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v138=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl137);
fv rv_v139=f_splat((float)(bn_mean[t5]),rv_vl137);
fv rv_v140=f_sub(rv_v138,rv_v139,rv_vl137);
fv rv_v141=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl137);
fv rv_v142=f_mul(rv_v140,rv_v141,rv_vl137);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v142,rv_vl137);
fv rv_v143=f_splat((float)(bn_gamma[t5]),rv_vl137);
fv rv_v144=f_mul(rv_v143,rv_v142,rv_vl137);
fv rv_v145=f_splat((float)(bn_beta[t5]),rv_vl137);
fv rv_v146=f_add(rv_v144,rv_v145,rv_vl137);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v146,rv_vl137);
}
t11+=(int)rv_vl137*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl147=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v148=f_load(&R[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_vl147);
fv rv_v149=f_splat((float)(bn_mean[t5]),rv_vl147);
fv rv_v150=f_sub(rv_v148,rv_v149,rv_vl147);
fv rv_v151=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl147);
fv rv_v152=f_mul(rv_v150,rv_v151,rv_vl147);
f_store(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v152,rv_vl147);
fv rv_v153=f_splat((float)(bn_gamma[t5]),rv_vl147);
fv rv_v154=f_mul(rv_v153,rv_v152,rv_vl147);
fv rv_v155=f_splat((float)(bn_beta[t5]),rv_vl147);
fv rv_v156=f_add(rv_v154,rv_v155,rv_vl147);
f_store(&Y[t7 - 62][t5][t9 - 30][t11 - 30],4,rv_v156,rv_vl147);
fv rv_v157=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl147);
fv rv_v158=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl147);
mv rv_v159=f_ge(rv_v157,rv_v158,rv_vl147);
fv rv_v160=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl147);
mv rv_v161=f_ge(rv_v157,rv_v160,rv_vl147);
mv rv_v162=m_and(rv_v159,rv_v161,rv_vl147);
fv rv_v163=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl147);
mv rv_v164=f_ge(rv_v157,rv_v163,rv_vl147);
mv rv_v165=m_and(rv_v162,rv_v164,rv_vl147);
iv rv_v166=i_splat((int32_t)(0),rv_vl147);
mv rv_v167=f_ge(rv_v158,rv_v160,rv_vl147);
mv rv_v168=f_ge(rv_v158,rv_v163,rv_vl147);
mv rv_v169=m_and(rv_v167,rv_v168,rv_vl147);
iv rv_v170=i_splat((int32_t)(2),rv_vl147);
mv rv_v171=f_ge(rv_v160,rv_v163,rv_vl147);
iv rv_v172=i_splat((int32_t)(1),rv_vl147);
iv rv_v173=i_splat((int32_t)(3),rv_vl147);
iv rv_v174=i_sel(rv_v173,rv_v172,rv_v171,rv_vl147);
iv rv_v175=i_sel(rv_v174,rv_v170,rv_v169,rv_vl147);
iv rv_v176=i_sel(rv_v175,rv_v166,rv_v165,rv_vl147);
i_store(&PoolIdx[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v176,rv_vl147);
fv rv_v177=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76],8,rv_vl147);
fv rv_v178=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76],8,rv_vl147);
mv rv_v179=f_ge(rv_v177,rv_v178,rv_vl147);
fv rv_v180=f_sel(rv_v178,rv_v177,rv_v179,rv_vl147);
fv rv_v181=f_load(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75],8,rv_vl147);
fv rv_v182=f_load(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75],8,rv_vl147);
mv rv_v183=f_ge(rv_v181,rv_v182,rv_vl147);
fv rv_v184=f_sel(rv_v182,rv_v181,rv_v183,rv_vl147);
mv rv_v185=f_ge(rv_v180,rv_v184,rv_vl147);
fv rv_v186=f_sel(rv_v184,rv_v180,rv_v185,rv_vl147);
f_store(&P[t7 - 62][t5][t9 - 38][t11 - 38],4,rv_v186,rv_vl147);
}
t11+=(int)rv_vl147*1;
}
}
}
}
}
}
}
}

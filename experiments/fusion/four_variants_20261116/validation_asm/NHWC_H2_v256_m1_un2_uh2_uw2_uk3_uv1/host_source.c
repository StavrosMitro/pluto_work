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
register int lbv;
register int ubv;
for(t2 = 0;t2 <= 7;t2++){
for(t13 = 4 * t2;t13 <= ((4 * t2) + 3);t13++){
for(t15 = 0;t15 <= 15;t15++){
for(t17 = 0;t17 <= 15;t17++){
{
t19 = 0;
while(t19<=(63)){
size_t rv_vl1=f_vl((size_t)(((63)-t19)/1+1));
{
fv rv_v2=f_load(&bias[t19],4,rv_vl1);
f_store(&O[t13][t15][t17][t19],4,rv_v2,rv_vl1);
}
t19+=(int)rv_vl1*1;
}
}
}
}
}
{
for(t13 = 4 * t2;t13 <= (((4 * t2) + 3) - 1);t13 += 2){
for(t15 = 0;t15 <= (15 - 1);t15 += 2){
for(t17 = 0;t17 <= (15 - 1);t17 += 2){
for(t19 = 0;t19 <= (63 - 2);t19 += 3){
long v_origin;
size_t rv_region3_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13 + 1][t15][t17][t19];
vr[2][0]=O[t13][t15 + 1][t17][t19];
vr[3][0]=O[t13 + 1][t15 + 1][t17][t19];
vr[4][0]=O[t13][t15][t17 + 1][t19];
vr[5][0]=O[t13 + 1][t15][t17 + 1][t19];
vr[6][0]=O[t13][t15 + 1][t17 + 1][t19];
vr[7][0]=O[t13 + 1][t15 + 1][t17 + 1][t19];
vr[8][0]=O[t13][t15][t17][t19 + 1];
vr[9][0]=O[t13 + 1][t15][t17][t19 + 1];
vr[10][0]=O[t13][t15 + 1][t17][t19 + 1];
vr[11][0]=O[t13 + 1][t15 + 1][t17][t19 + 1];
vr[12][0]=O[t13][t15][t17 + 1][t19 + 1];
vr[13][0]=O[t13 + 1][t15][t17 + 1][t19 + 1];
vr[14][0]=O[t13][t15 + 1][t17 + 1][t19 + 1];
vr[15][0]=O[t13 + 1][t15 + 1][t17 + 1][t19 + 1];
vr[16][0]=O[t13][t15][t17][t19 + 2];
vr[17][0]=O[t13 + 1][t15][t17][t19 + 2];
vr[18][0]=O[t13][t15 + 1][t17][t19 + 2];
vr[19][0]=O[t13 + 1][t15 + 1][t17][t19 + 2];
vr[20][0]=O[t13][t15][t17 + 1][t19 + 2];
vr[21][0]=O[t13 + 1][t15][t17 + 1][t19 + 2];
vr[22][0]=O[t13][t15 + 1][t17 + 1][t19 + 2];
vr[23][0]=O[t13 + 1][t15 + 1][t17 + 1][t19 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[24][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[28][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13 + 1][t15][t17][t19]=vr[1][0];
O[t13][t15 + 1][t17][t19]=vr[2][0];
O[t13 + 1][t15 + 1][t17][t19]=vr[3][0];
O[t13][t15][t17 + 1][t19]=vr[4][0];
O[t13 + 1][t15][t17 + 1][t19]=vr[5][0];
O[t13][t15 + 1][t17 + 1][t19]=vr[6][0];
O[t13 + 1][t15 + 1][t17 + 1][t19]=vr[7][0];
O[t13][t15][t17][t19 + 1]=vr[8][0];
O[t13 + 1][t15][t17][t19 + 1]=vr[9][0];
O[t13][t15 + 1][t17][t19 + 1]=vr[10][0];
O[t13 + 1][t15 + 1][t17][t19 + 1]=vr[11][0];
O[t13][t15][t17 + 1][t19 + 1]=vr[12][0];
O[t13 + 1][t15][t17 + 1][t19 + 1]=vr[13][0];
O[t13][t15 + 1][t17 + 1][t19 + 1]=vr[14][0];
O[t13 + 1][t15 + 1][t17 + 1][t19 + 1]=vr[15][0];
O[t13][t15][t17][t19 + 2]=vr[16][0];
O[t13 + 1][t15][t17][t19 + 2]=vr[17][0];
O[t13][t15 + 1][t17][t19 + 2]=vr[18][0];
O[t13 + 1][t15 + 1][t17][t19 + 2]=vr[19][0];
O[t13][t15][t17 + 1][t19 + 2]=vr[20][0];
O[t13 + 1][t15][t17 + 1][t19 + 2]=vr[21][0];
O[t13][t15 + 1][t17 + 1][t19 + 2]=vr[22][0];
O[t13 + 1][t15 + 1][t17 + 1][t19 + 2]=vr[23][0];
rv_region3_vl=1;
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13 + 1][t15][t17][t19]=vr[1][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15 + 1][t17][t19]=vr[2][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t13 + 1][t15 + 1][t17][t19]=vr[3][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t13][t15][t17 + 1][t19]=vr[4][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t13 + 1][t15][t17 + 1][t19]=vr[5][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t13][t15 + 1][t17 + 1][t19]=vr[6][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t13 + 1][t15 + 1][t17 + 1][t19]=vr[7][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t13][t15][t17][t19 + 1]=vr[8][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[t13 + 1][t15][t17][t19 + 1]=vr[9][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[t13][t15 + 1][t17][t19 + 1]=vr[10][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[t13 + 1][t15 + 1][t17][t19 + 1]=vr[11][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
R[t13][t15][t17 + 1][t19 + 1]=vr[12][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
R[t13 + 1][t15][t17 + 1][t19 + 1]=vr[13][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[14][z]=vr[14][z]>0.0f?vr[14][z]:0.0f;
R[t13][t15 + 1][t17 + 1][t19 + 1]=vr[14][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[15][z]=vr[15][z]>0.0f?vr[15][z]:0.0f;
R[t13 + 1][t15 + 1][t17 + 1][t19 + 1]=vr[15][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[16][z]=vr[16][z]>0.0f?vr[16][z]:0.0f;
R[t13][t15][t17][t19 + 2]=vr[16][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[17][z]=vr[17][z]>0.0f?vr[17][z]:0.0f;
R[t13 + 1][t15][t17][t19 + 2]=vr[17][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[18][z]=vr[18][z]>0.0f?vr[18][z]:0.0f;
R[t13][t15 + 1][t17][t19 + 2]=vr[18][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[19][z]=vr[19][z]>0.0f?vr[19][z]:0.0f;
R[t13 + 1][t15 + 1][t17][t19 + 2]=vr[19][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[20][z]=vr[20][z]>0.0f?vr[20][z]:0.0f;
R[t13][t15][t17 + 1][t19 + 2]=vr[20][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[21][z]=vr[21][z]>0.0f?vr[21][z]:0.0f;
R[t13 + 1][t15][t17 + 1][t19 + 2]=vr[21][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[22][z]=vr[22][z]>0.0f?vr[22][z]:0.0f;
R[t13][t15 + 1][t17 + 1][t19 + 2]=vr[22][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[23][z]=vr[23][z]>0.0f?vr[23][z]:0.0f;
R[t13 + 1][t15 + 1][t17 + 1][t19 + 2]=vr[23][0];
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region4_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13 + 1][t15][t17][t19];
vr[2][0]=O[t13][t15 + 1][t17][t19];
vr[3][0]=O[t13 + 1][t15 + 1][t17][t19];
vr[4][0]=O[t13][t15][t17 + 1][t19];
vr[5][0]=O[t13 + 1][t15][t17 + 1][t19];
vr[6][0]=O[t13][t15 + 1][t17 + 1][t19];
vr[7][0]=O[t13 + 1][t15 + 1][t17 + 1][t19];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[10][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region4_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[7][0]+=vr[12][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13 + 1][t15][t17][t19]=vr[1][0];
O[t13][t15 + 1][t17][t19]=vr[2][0];
O[t13 + 1][t15 + 1][t17][t19]=vr[3][0];
O[t13][t15][t17 + 1][t19]=vr[4][0];
O[t13 + 1][t15][t17 + 1][t19]=vr[5][0];
O[t13][t15 + 1][t17 + 1][t19]=vr[6][0];
O[t13 + 1][t15 + 1][t17 + 1][t19]=vr[7][0];
rv_region4_vl=1;
for(size_t z=0;z<rv_region4_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region4_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13 + 1][t15][t17][t19]=vr[1][0];
for(size_t z=0;z<rv_region4_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15 + 1][t17][t19]=vr[2][0];
for(size_t z=0;z<rv_region4_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t13 + 1][t15 + 1][t17][t19]=vr[3][0];
for(size_t z=0;z<rv_region4_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t13][t15][t17 + 1][t19]=vr[4][0];
for(size_t z=0;z<rv_region4_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t13 + 1][t15][t17 + 1][t19]=vr[5][0];
for(size_t z=0;z<rv_region4_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t13][t15 + 1][t17 + 1][t19]=vr[6][0];
for(size_t z=0;z<rv_region4_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t13 + 1][t15 + 1][t17 + 1][t19]=vr[7][0];
}
}
for(t17 = t17;t17 <= 15;t17++){
for(t19 = 0;t19 <= (63 - 2);t19 += 3){
long v_origin;
size_t rv_region5_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13 + 1][t15][t17][t19];
vr[2][0]=O[t13][t15 + 1][t17][t19];
vr[3][0]=O[t13 + 1][t15 + 1][t17][t19];
vr[4][0]=O[t13][t15][t17][t19 + 1];
vr[5][0]=O[t13 + 1][t15][t17][t19 + 1];
vr[6][0]=O[t13][t15 + 1][t17][t19 + 1];
vr[7][0]=O[t13 + 1][t15 + 1][t17][t19 + 1];
vr[8][0]=O[t13][t15][t17][t19 + 2];
vr[9][0]=O[t13 + 1][t15][t17][t19 + 2];
vr[10][0]=O[t13][t15 + 1][t17][t19 + 2];
vr[11][0]=O[t13 + 1][t15 + 1][t17][t19 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[11][0]+=vr[16][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13 + 1][t15][t17][t19]=vr[1][0];
O[t13][t15 + 1][t17][t19]=vr[2][0];
O[t13 + 1][t15 + 1][t17][t19]=vr[3][0];
O[t13][t15][t17][t19 + 1]=vr[4][0];
O[t13 + 1][t15][t17][t19 + 1]=vr[5][0];
O[t13][t15 + 1][t17][t19 + 1]=vr[6][0];
O[t13 + 1][t15 + 1][t17][t19 + 1]=vr[7][0];
O[t13][t15][t17][t19 + 2]=vr[8][0];
O[t13 + 1][t15][t17][t19 + 2]=vr[9][0];
O[t13][t15 + 1][t17][t19 + 2]=vr[10][0];
O[t13 + 1][t15 + 1][t17][t19 + 2]=vr[11][0];
rv_region5_vl=1;
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13 + 1][t15][t17][t19]=vr[1][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15 + 1][t17][t19]=vr[2][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t13 + 1][t15 + 1][t17][t19]=vr[3][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t13][t15][t17][t19 + 1]=vr[4][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t13 + 1][t15][t17][t19 + 1]=vr[5][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t13][t15 + 1][t17][t19 + 1]=vr[6][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t13 + 1][t15 + 1][t17][t19 + 1]=vr[7][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t13][t15][t17][t19 + 2]=vr[8][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[t13 + 1][t15][t17][t19 + 2]=vr[9][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[t13][t15 + 1][t17][t19 + 2]=vr[10][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[t13 + 1][t15 + 1][t17][t19 + 2]=vr[11][0];
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region6_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13 + 1][t15][t17][t19];
vr[2][0]=O[t13][t15 + 1][t17][t19];
vr[3][0]=O[t13 + 1][t15 + 1][t17][t19];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region6_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[3][0]+=vr[8][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13 + 1][t15][t17][t19]=vr[1][0];
O[t13][t15 + 1][t17][t19]=vr[2][0];
O[t13 + 1][t15 + 1][t17][t19]=vr[3][0];
rv_region6_vl=1;
for(size_t z=0;z<rv_region6_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region6_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13 + 1][t15][t17][t19]=vr[1][0];
for(size_t z=0;z<rv_region6_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15 + 1][t17][t19]=vr[2][0];
for(size_t z=0;z<rv_region6_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t13 + 1][t15 + 1][t17][t19]=vr[3][0];
}
}
}
for(t15 = t15;t15 <= 15;t15++){
for(t17 = 0;t17 <= (15 - 1);t17 += 2){
for(t19 = 0;t19 <= (63 - 2);t19 += 3){
long v_origin;
size_t rv_region7_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13 + 1][t15][t17][t19];
vr[2][0]=O[t13][t15][t17 + 1][t19];
vr[3][0]=O[t13 + 1][t15][t17 + 1][t19];
vr[4][0]=O[t13][t15][t17][t19 + 1];
vr[5][0]=O[t13 + 1][t15][t17][t19 + 1];
vr[6][0]=O[t13][t15][t17 + 1][t19 + 1];
vr[7][0]=O[t13 + 1][t15][t17 + 1][t19 + 1];
vr[8][0]=O[t13][t15][t17][t19 + 2];
vr[9][0]=O[t13 + 1][t15][t17][t19 + 2];
vr[10][0]=O[t13][t15][t17 + 1][t19 + 2];
vr[11][0]=O[t13 + 1][t15][t17 + 1][t19 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[11][0]+=vr[16][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13 + 1][t15][t17][t19]=vr[1][0];
O[t13][t15][t17 + 1][t19]=vr[2][0];
O[t13 + 1][t15][t17 + 1][t19]=vr[3][0];
O[t13][t15][t17][t19 + 1]=vr[4][0];
O[t13 + 1][t15][t17][t19 + 1]=vr[5][0];
O[t13][t15][t17 + 1][t19 + 1]=vr[6][0];
O[t13 + 1][t15][t17 + 1][t19 + 1]=vr[7][0];
O[t13][t15][t17][t19 + 2]=vr[8][0];
O[t13 + 1][t15][t17][t19 + 2]=vr[9][0];
O[t13][t15][t17 + 1][t19 + 2]=vr[10][0];
O[t13 + 1][t15][t17 + 1][t19 + 2]=vr[11][0];
rv_region7_vl=1;
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13 + 1][t15][t17][t19]=vr[1][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15][t17 + 1][t19]=vr[2][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t13 + 1][t15][t17 + 1][t19]=vr[3][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t13][t15][t17][t19 + 1]=vr[4][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t13 + 1][t15][t17][t19 + 1]=vr[5][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t13][t15][t17 + 1][t19 + 1]=vr[6][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t13 + 1][t15][t17 + 1][t19 + 1]=vr[7][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t13][t15][t17][t19 + 2]=vr[8][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[t13 + 1][t15][t17][t19 + 2]=vr[9][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[t13][t15][t17 + 1][t19 + 2]=vr[10][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[t13 + 1][t15][t17 + 1][t19 + 2]=vr[11][0];
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region8_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13 + 1][t15][t17][t19];
vr[2][0]=O[t13][t15][t17 + 1][t19];
vr[3][0]=O[t13 + 1][t15][t17 + 1][t19];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region8_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[3][0]+=vr[8][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13 + 1][t15][t17][t19]=vr[1][0];
O[t13][t15][t17 + 1][t19]=vr[2][0];
O[t13 + 1][t15][t17 + 1][t19]=vr[3][0];
rv_region8_vl=1;
for(size_t z=0;z<rv_region8_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region8_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13 + 1][t15][t17][t19]=vr[1][0];
for(size_t z=0;z<rv_region8_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15][t17 + 1][t19]=vr[2][0];
for(size_t z=0;z<rv_region8_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t13 + 1][t15][t17 + 1][t19]=vr[3][0];
}
}
for(t17 = t17;t17 <= 15;t17++){
for(t19 = 0;t19 <= (63 - 2);t19 += 3){
long v_origin;
size_t rv_region9_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13 + 1][t15][t17][t19];
vr[2][0]=O[t13][t15][t17][t19 + 1];
vr[3][0]=O[t13 + 1][t15][t17][t19 + 1];
vr[4][0]=O[t13][t15][t17][t19 + 2];
vr[5][0]=O[t13 + 1][t15][t17][t19 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[5][0]+=vr[10][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13 + 1][t15][t17][t19]=vr[1][0];
O[t13][t15][t17][t19 + 1]=vr[2][0];
O[t13 + 1][t15][t17][t19 + 1]=vr[3][0];
O[t13][t15][t17][t19 + 2]=vr[4][0];
O[t13 + 1][t15][t17][t19 + 2]=vr[5][0];
rv_region9_vl=1;
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13 + 1][t15][t17][t19]=vr[1][0];
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15][t17][t19 + 1]=vr[2][0];
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t13 + 1][t15][t17][t19 + 1]=vr[3][0];
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t13][t15][t17][t19 + 2]=vr[4][0];
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t13 + 1][t15][t17][t19 + 2]=vr[5][0];
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region10_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13 + 1][t15][t17][t19];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region10_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region10_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region10_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region10_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region10_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region10_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region10_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region10_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region10_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13 + 1][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region10_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region10_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[1][0]+=vr[6][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13 + 1][t15][t17][t19]=vr[1][0];
rv_region10_vl=1;
for(size_t z=0;z<rv_region10_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region10_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13 + 1][t15][t17][t19]=vr[1][0];
}
}
}
}
for(t13 = t13;t13 <= ((4 * t2) + 3);t13++){
{
for(t15 = 0;t15 <= (15 - 1);t15 += 2){
for(t17 = 0;t17 <= (15 - 1);t17 += 2){
for(t19 = 0;t19 <= (63 - 2);t19 += 3){
long v_origin;
size_t rv_region11_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13][t15 + 1][t17][t19];
vr[2][0]=O[t13][t15][t17 + 1][t19];
vr[3][0]=O[t13][t15 + 1][t17 + 1][t19];
vr[4][0]=O[t13][t15][t17][t19 + 1];
vr[5][0]=O[t13][t15 + 1][t17][t19 + 1];
vr[6][0]=O[t13][t15][t17 + 1][t19 + 1];
vr[7][0]=O[t13][t15 + 1][t17 + 1][t19 + 1];
vr[8][0]=O[t13][t15][t17][t19 + 2];
vr[9][0]=O[t13][t15 + 1][t17][t19 + 2];
vr[10][0]=O[t13][t15][t17 + 1][t19 + 2];
vr[11][0]=O[t13][t15 + 1][t17 + 1][t19 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[12][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[14][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[11][0]+=vr[16][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13][t15 + 1][t17][t19]=vr[1][0];
O[t13][t15][t17 + 1][t19]=vr[2][0];
O[t13][t15 + 1][t17 + 1][t19]=vr[3][0];
O[t13][t15][t17][t19 + 1]=vr[4][0];
O[t13][t15 + 1][t17][t19 + 1]=vr[5][0];
O[t13][t15][t17 + 1][t19 + 1]=vr[6][0];
O[t13][t15 + 1][t17 + 1][t19 + 1]=vr[7][0];
O[t13][t15][t17][t19 + 2]=vr[8][0];
O[t13][t15 + 1][t17][t19 + 2]=vr[9][0];
O[t13][t15][t17 + 1][t19 + 2]=vr[10][0];
O[t13][t15 + 1][t17 + 1][t19 + 2]=vr[11][0];
rv_region11_vl=1;
for(size_t z=0;z<rv_region11_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13][t15 + 1][t17][t19]=vr[1][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15][t17 + 1][t19]=vr[2][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t13][t15 + 1][t17 + 1][t19]=vr[3][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t13][t15][t17][t19 + 1]=vr[4][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t13][t15 + 1][t17][t19 + 1]=vr[5][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t13][t15][t17 + 1][t19 + 1]=vr[6][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t13][t15 + 1][t17 + 1][t19 + 1]=vr[7][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t13][t15][t17][t19 + 2]=vr[8][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[t13][t15 + 1][t17][t19 + 2]=vr[9][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[t13][t15][t17 + 1][t19 + 2]=vr[10][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[t13][t15 + 1][t17 + 1][t19 + 2]=vr[11][0];
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region12_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13][t15 + 1][t17][t19];
vr[2][0]=O[t13][t15][t17 + 1][t19];
vr[3][0]=O[t13][t15 + 1][t17 + 1][t19];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region12_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[3][0]+=vr[8][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13][t15 + 1][t17][t19]=vr[1][0];
O[t13][t15][t17 + 1][t19]=vr[2][0];
O[t13][t15 + 1][t17 + 1][t19]=vr[3][0];
rv_region12_vl=1;
for(size_t z=0;z<rv_region12_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region12_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13][t15 + 1][t17][t19]=vr[1][0];
for(size_t z=0;z<rv_region12_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15][t17 + 1][t19]=vr[2][0];
for(size_t z=0;z<rv_region12_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t13][t15 + 1][t17 + 1][t19]=vr[3][0];
}
}
for(t17 = t17;t17 <= 15;t17++){
for(t19 = 0;t19 <= (63 - 2);t19 += 3){
long v_origin;
size_t rv_region13_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13][t15 + 1][t17][t19];
vr[2][0]=O[t13][t15][t17][t19 + 1];
vr[3][0]=O[t13][t15 + 1][t17][t19 + 1];
vr[4][0]=O[t13][t15][t17][t19 + 2];
vr[5][0]=O[t13][t15 + 1][t17][t19 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region13_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++) vr[5][0]+=vr[10][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13][t15 + 1][t17][t19]=vr[1][0];
O[t13][t15][t17][t19 + 1]=vr[2][0];
O[t13][t15 + 1][t17][t19 + 1]=vr[3][0];
O[t13][t15][t17][t19 + 2]=vr[4][0];
O[t13][t15 + 1][t17][t19 + 2]=vr[5][0];
rv_region13_vl=1;
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13][t15 + 1][t17][t19]=vr[1][0];
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15][t17][t19 + 1]=vr[2][0];
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t13][t15 + 1][t17][t19 + 1]=vr[3][0];
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t13][t15][t17][t19 + 2]=vr[4][0];
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t13][t15 + 1][t17][t19 + 2]=vr[5][0];
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region14_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13][t15 + 1][t17][t19];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][(t15 + 1) + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region14_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[1][0]+=vr[6][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13][t15 + 1][t17][t19]=vr[1][0];
rv_region14_vl=1;
for(size_t z=0;z<rv_region14_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region14_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13][t15 + 1][t17][t19]=vr[1][0];
}
}
}
for(t15 = t15;t15 <= 15;t15++){
{
for(t17 = 0;t17 <= (15 - 1);t17 += 2){
for(t19 = 0;t19 <= (63 - 2);t19 += 3){
long v_origin;
size_t rv_region15_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13][t15][t17 + 1][t19];
vr[2][0]=O[t13][t15][t17][t19 + 1];
vr[3][0]=O[t13][t15][t17 + 1][t19 + 1];
vr[4][0]=O[t13][t15][t17][t19 + 2];
vr[5][0]=O[t13][t15][t17 + 1][t19 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[6][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[8][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[10][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13][t15][t17 + 1][t19]=vr[1][0];
O[t13][t15][t17][t19 + 1]=vr[2][0];
O[t13][t15][t17 + 1][t19 + 1]=vr[3][0];
O[t13][t15][t17][t19 + 2]=vr[4][0];
O[t13][t15][t17 + 1][t19 + 2]=vr[5][0];
rv_region15_vl=1;
for(size_t z=0;z<rv_region15_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13][t15][t17 + 1][t19]=vr[1][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15][t17][t19 + 1]=vr[2][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t13][t15][t17 + 1][t19 + 1]=vr[3][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t13][t15][t17][t19 + 2]=vr[4][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t13][t15][t17 + 1][t19 + 2]=vr[5][0];
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region16_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13][t15][t17 + 1][t19];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][((t17 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][((t17 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[4][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][((t17 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region16_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[1][0]+=vr[6][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13][t15][t17 + 1][t19]=vr[1][0];
rv_region16_vl=1;
for(size_t z=0;z<rv_region16_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region16_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13][t15][t17 + 1][t19]=vr[1][0];
}
}
for(t17 = t17;t17 <= 15;t17++){
{
for(t19 = 0;t19 <= (63 - 2);t19 += 3){
long v_origin;
size_t rv_region17_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13][t15][t17][t19 + 1];
vr[2][0]=O[t13][t15][t17][t19 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[7][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13][t15][t17][t19 + 1]=vr[1][0];
O[t13][t15][t17][t19 + 2]=vr[2][0];
rv_region17_vl=1;
for(size_t z=0;z<rv_region17_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13][t15][t17][t19 + 1]=vr[1][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15][t17][t19 + 2]=vr[2][0];
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region18_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[5][z];
}
O[t13][t15][t17][t19]=vr[0][0];
rv_region18_vl=1;
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
}
}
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
size_t rv_vl19=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v20=f_splat((float)(0.0f),rv_vl19);
f_store(&bn_sqsum[t5],4,rv_v20,rv_vl19);
}
t5+=(int)rv_vl19*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl21=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v22=f_splat((float)(0.0f),rv_vl21);
f_store(&bn_sum[t5],4,rv_v22,rv_vl21);
}
t5+=(int)rv_vl21*1;
}
}
{
for(t5 = 4 * t2;t5 <= (((4 * t2) + 3) - 3);t5 += 4){
long v_origin;
size_t rv_region23_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
vr[2][0]=bn_sum[t5 + 2];
vr[3][0]=bn_sum[t5 + 3];
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region23_vl;z++) vr[4][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++) vr[5][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++) vr[0][0]+=vr[4][z];
for(size_t z=0;z<rv_region23_vl;z++) vr[4][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++) vr[1][0]+=vr[5][z];
for(size_t z=0;z<rv_region23_vl;z++) vr[5][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5 + 3])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++) vr[2][0]+=vr[4][z];
for(size_t z=0;z<rv_region23_vl;z++) vr[3][0]+=vr[5][z];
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
size_t rv_region24_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region24_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region24_vl;z++) vr[0][0]+=vr[1][z];
}
}
}
bn_sum[t5]=vr[0][0];
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl25=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v26=f_load(&bn_sum[t5],4,rv_vl25);
fv rv_v27=f_splat((float)(1.0f / 8192),rv_vl25);
fv rv_v28=f_mul(rv_v26,rv_v27,rv_vl25);
f_store(&bn_mean[t5],4,rv_v28,rv_vl25);
}
t5+=(int)rv_vl25*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl29=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v30=f_splat((float)(1.0f - 0.1f),rv_vl29);
fv rv_v31=f_load(&bn_running_mean[t5],4,rv_vl29);
fv rv_v32=f_mul(rv_v30,rv_v31,rv_vl29);
fv rv_v33=f_splat((float)(0.1f),rv_vl29);
fv rv_v34=f_load(&bn_mean[t5],4,rv_vl29);
fv rv_v35=f_mul(rv_v33,rv_v34,rv_vl29);
fv rv_v36=f_add(rv_v32,rv_v35,rv_vl29);
f_store(&bn_running_mean[t5],4,rv_v36,rv_vl29);
}
t5+=(int)rv_vl29*1;
}
}
{
for(t5 = 4 * t2;t5 <= (((4 * t2) + 3) - 3);t5 += 4){
long v_origin;
size_t rv_region37_vl=8;float vr[32][8];
vr[0][0]=bn_sqsum[t5];
vr[1][0]=bn_sqsum[t5 + 1];
vr[2][0]=bn_sqsum[t5 + 2];
vr[3][0]=bn_sqsum[t5 + 3];
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=8){
for(size_t z=0;z<rv_region37_vl;z++) vr[4][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5])+z*(256));
for(size_t z=0;z<rv_region37_vl;z++){float d=vr[4][z]-(bn_mean[t5]);vr[6][z]=d*d;}
for(size_t z=0;z<rv_region37_vl;z++) vr[5][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region37_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region37_vl;z++){float d=vr[5][z]-(bn_mean[t5 + 1]);vr[6][z]=d*d;}
for(size_t z=0;z<rv_region37_vl;z++) vr[4][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region37_vl;z++) vr[1][0]+=vr[6][z];
for(size_t z=0;z<rv_region37_vl;z++){float d=vr[4][z]-(bn_mean[t5 + 2]);vr[6][z]=d*d;}
for(size_t z=0;z<rv_region37_vl;z++) vr[5][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 3])+z*(256));
for(size_t z=0;z<rv_region37_vl;z++) vr[2][0]+=vr[6][z];
for(size_t z=0;z<rv_region37_vl;z++){float d=vr[5][z]-(bn_mean[t5 + 3]);vr[6][z]=d*d;}
for(size_t z=0;z<rv_region37_vl;z++) vr[3][0]+=vr[6][z];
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
size_t rv_region38_vl=8;float vr[32][8];
vr[0][0]=bn_sqsum[t5];
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=8){
for(size_t z=0;z<rv_region38_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5])+z*(256));
for(size_t z=0;z<rv_region38_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region38_vl;z++) vr[0][0]+=vr[3][z];
}
}
}
bn_sqsum[t5]=vr[0][0];
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl39=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v40=f_load(&bn_sqsum[t5],4,rv_vl39);
fv rv_v41=f_splat((float)(1.0f / 8192),rv_vl39);
fv rv_v42=f_mul(rv_v40,rv_v41,rv_vl39);
f_store(&bn_var[t5],4,rv_v42,rv_vl39);
}
t5+=(int)rv_vl39*1;
}
}
for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl43=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v44=f_load(&R[0][0][0][t5],4,rv_vl43);
fv rv_v45=f_load(&bn_mean[t5],4,rv_vl43);
fv rv_v46=f_sub(rv_v44,rv_v45,rv_vl43);
fv rv_v47=f_load(&bn_invstd[0][t5],4,rv_vl43);
fv rv_v48=f_mul(rv_v46,rv_v47,rv_vl43);
f_store(&Xnorm[0][0][0][t5],4,rv_v48,rv_vl43);
}
t5+=(int)rv_vl43*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl49=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v50=f_load(&bn_gamma[t5],4,rv_vl49);
fv rv_v51=f_load(&Xnorm[0][0][0][t5],4,rv_vl49);
fv rv_v52=f_mul(rv_v50,rv_v51,rv_vl49);
fv rv_v53=f_load(&bn_beta[t5],4,rv_vl49);
fv rv_v54=f_add(rv_v52,rv_v53,rv_vl49);
f_store(&Y[0][0][0][t5],4,rv_v54,rv_vl49);
}
t5+=(int)rv_vl49*1;
}
}
{
t5 = 4 * t2;
while(t5<=((4 * t2) + 3)){
size_t rv_vl55=f_vl((size_t)((((4 * t2) + 3)-t5)/1+1));
{
fv rv_v56=f_splat((float)(1.0f - 0.1f),rv_vl55);
fv rv_v57=f_load(&bn_running_var[t5],4,rv_vl55);
fv rv_v58=f_mul(rv_v56,rv_v57,rv_vl55);
fv rv_v59=f_splat((float)(0.1f),rv_vl55);
fv rv_v60=f_load(&bn_var[t5],4,rv_vl55);
fv rv_v61=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl55);
fv rv_v62=f_mul(rv_v60,rv_v61,rv_vl55);
fv rv_v63=f_mul(rv_v59,rv_v62,rv_vl55);
fv rv_v64=f_add(rv_v58,rv_v63,rv_vl55);
f_store(&bn_running_var[t5],4,rv_v64,rv_vl55);
}
t5+=(int)rv_vl55*1;
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
{
t7 = 31;
while(t7<=(45)){
size_t rv_vl65=f_vl((size_t)(((45)-t7)/1+1));
{
fv rv_v66=f_load(&R[0][0][t7 - 30][t5],256,rv_vl65);
fv rv_v67=f_splat((float)(bn_mean[t5]),rv_vl65);
fv rv_v68=f_sub(rv_v66,rv_v67,rv_vl65);
fv rv_v69=f_splat((float)(bn_invstd[0][t5]),rv_vl65);
fv rv_v70=f_mul(rv_v68,rv_v69,rv_vl65);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v70,rv_vl65);
fv rv_v71=f_splat((float)(bn_gamma[t5]),rv_vl65);
fv rv_v72=f_mul(rv_v71,rv_v70,rv_vl65);
fv rv_v73=f_splat((float)(bn_beta[t5]),rv_vl65);
fv rv_v74=f_add(rv_v72,rv_v73,rv_vl65);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v74,rv_vl65);
}
t7+=(int)rv_vl65*1;
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 31;t7 <= 37;t7++){
{
t9 = 30;
while(t9<=(45)){
size_t rv_vl75=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v76=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl75);
fv rv_v77=f_splat((float)(bn_mean[t5]),rv_vl75);
fv rv_v78=f_sub(rv_v76,rv_v77,rv_vl75);
fv rv_v79=f_splat((float)(bn_invstd[0][t5]),rv_vl75);
fv rv_v80=f_mul(rv_v78,rv_v79,rv_vl75);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v80,rv_vl75);
fv rv_v81=f_splat((float)(bn_gamma[t5]),rv_vl75);
fv rv_v82=f_mul(rv_v81,rv_v80,rv_vl75);
fv rv_v83=f_splat((float)(bn_beta[t5]),rv_vl75);
fv rv_v84=f_add(rv_v82,rv_v83,rv_vl75);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v84,rv_vl75);
}
t9+=(int)rv_vl75*1;
}
}
}
}
for(t5 = 4 * t2;t5 <= ((4 * t2) + 3);t5++){
for(t7 = 38;t7 <= 45;t7++){
{
t9 = 30;
while(t9<=(37)){
size_t rv_vl85=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v86=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl85);
fv rv_v87=f_splat((float)(bn_mean[t5]),rv_vl85);
fv rv_v88=f_sub(rv_v86,rv_v87,rv_vl85);
fv rv_v89=f_splat((float)(bn_invstd[0][t5]),rv_vl85);
fv rv_v90=f_mul(rv_v88,rv_v89,rv_vl85);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v90,rv_vl85);
fv rv_v91=f_splat((float)(bn_gamma[t5]),rv_vl85);
fv rv_v92=f_mul(rv_v91,rv_v90,rv_vl85);
fv rv_v93=f_splat((float)(bn_beta[t5]),rv_vl85);
fv rv_v94=f_add(rv_v92,rv_v93,rv_vl85);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v94,rv_vl85);
}
t9+=(int)rv_vl85*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl95=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v96=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl95);
fv rv_v97=f_splat((float)(bn_mean[t5]),rv_vl95);
fv rv_v98=f_sub(rv_v96,rv_v97,rv_vl95);
fv rv_v99=f_splat((float)(bn_invstd[0][t5]),rv_vl95);
fv rv_v100=f_mul(rv_v98,rv_v99,rv_vl95);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v100,rv_vl95);
fv rv_v101=f_splat((float)(bn_gamma[t5]),rv_vl95);
fv rv_v102=f_mul(rv_v101,rv_v100,rv_vl95);
fv rv_v103=f_splat((float)(bn_beta[t5]),rv_vl95);
fv rv_v104=f_add(rv_v102,rv_v103,rv_vl95);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v104,rv_vl95);
fv rv_v105=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl95);
fv rv_v106=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl95);
mv rv_v107=f_ge(rv_v105,rv_v106,rv_vl95);
fv rv_v108=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl95);
mv rv_v109=f_ge(rv_v105,rv_v108,rv_vl95);
mv rv_v110=m_and(rv_v107,rv_v109,rv_vl95);
fv rv_v111=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl95);
mv rv_v112=f_ge(rv_v105,rv_v111,rv_vl95);
mv rv_v113=m_and(rv_v110,rv_v112,rv_vl95);
iv rv_v114=i_splat((int32_t)(0),rv_vl95);
mv rv_v115=f_ge(rv_v106,rv_v108,rv_vl95);
mv rv_v116=f_ge(rv_v106,rv_v111,rv_vl95);
mv rv_v117=m_and(rv_v115,rv_v116,rv_vl95);
iv rv_v118=i_splat((int32_t)(2),rv_vl95);
mv rv_v119=f_ge(rv_v108,rv_v111,rv_vl95);
iv rv_v120=i_splat((int32_t)(1),rv_vl95);
iv rv_v121=i_splat((int32_t)(3),rv_vl95);
iv rv_v122=i_sel(rv_v121,rv_v120,rv_v119,rv_vl95);
iv rv_v123=i_sel(rv_v122,rv_v118,rv_v117,rv_vl95);
iv rv_v124=i_sel(rv_v123,rv_v114,rv_v113,rv_vl95);
i_store(&PoolIdx[0][t7 - 38][t9 - 38][t5],256,rv_v124,rv_vl95);
fv rv_v125=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl95);
fv rv_v126=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl95);
mv rv_v127=f_ge(rv_v125,rv_v126,rv_vl95);
fv rv_v128=f_sel(rv_v126,rv_v125,rv_v127,rv_vl95);
fv rv_v129=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl95);
fv rv_v130=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl95);
mv rv_v131=f_ge(rv_v129,rv_v130,rv_vl95);
fv rv_v132=f_sel(rv_v130,rv_v129,rv_v131,rv_vl95);
mv rv_v133=f_ge(rv_v128,rv_v132,rv_vl95);
fv rv_v134=f_sel(rv_v132,rv_v128,rv_v133,rv_vl95);
f_store(&P[0][t7 - 38][t9 - 38][t5],256,rv_v134,rv_vl95);
}
t9+=(int)rv_vl95*1;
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
size_t rv_vl135=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v136=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl135);
fv rv_v137=f_splat((float)(bn_mean[t5]),rv_vl135);
fv rv_v138=f_sub(rv_v136,rv_v137,rv_vl135);
fv rv_v139=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl135);
fv rv_v140=f_mul(rv_v138,rv_v139,rv_vl135);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v140,rv_vl135);
fv rv_v141=f_splat((float)(bn_gamma[t5]),rv_vl135);
fv rv_v142=f_mul(rv_v141,rv_v140,rv_vl135);
fv rv_v143=f_splat((float)(bn_beta[t5]),rv_vl135);
fv rv_v144=f_add(rv_v142,rv_v143,rv_vl135);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v144,rv_vl135);
}
t11+=(int)rv_vl135*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl145=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v146=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl145);
fv rv_v147=f_splat((float)(bn_mean[t5]),rv_vl145);
fv rv_v148=f_sub(rv_v146,rv_v147,rv_vl145);
fv rv_v149=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl145);
fv rv_v150=f_mul(rv_v148,rv_v149,rv_vl145);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v150,rv_vl145);
fv rv_v151=f_splat((float)(bn_gamma[t5]),rv_vl145);
fv rv_v152=f_mul(rv_v151,rv_v150,rv_vl145);
fv rv_v153=f_splat((float)(bn_beta[t5]),rv_vl145);
fv rv_v154=f_add(rv_v152,rv_v153,rv_vl145);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v154,rv_vl145);
}
t11+=(int)rv_vl145*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl155=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v156=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl155);
fv rv_v157=f_splat((float)(bn_mean[t5]),rv_vl155);
fv rv_v158=f_sub(rv_v156,rv_v157,rv_vl155);
fv rv_v159=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl155);
fv rv_v160=f_mul(rv_v158,rv_v159,rv_vl155);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v160,rv_vl155);
fv rv_v161=f_splat((float)(bn_gamma[t5]),rv_vl155);
fv rv_v162=f_mul(rv_v161,rv_v160,rv_vl155);
fv rv_v163=f_splat((float)(bn_beta[t5]),rv_vl155);
fv rv_v164=f_add(rv_v162,rv_v163,rv_vl155);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v164,rv_vl155);
fv rv_v165=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl155);
fv rv_v166=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl155);
mv rv_v167=f_ge(rv_v165,rv_v166,rv_vl155);
fv rv_v168=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl155);
mv rv_v169=f_ge(rv_v165,rv_v168,rv_vl155);
mv rv_v170=m_and(rv_v167,rv_v169,rv_vl155);
fv rv_v171=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl155);
mv rv_v172=f_ge(rv_v165,rv_v171,rv_vl155);
mv rv_v173=m_and(rv_v170,rv_v172,rv_vl155);
iv rv_v174=i_splat((int32_t)(0),rv_vl155);
mv rv_v175=f_ge(rv_v166,rv_v168,rv_vl155);
mv rv_v176=f_ge(rv_v166,rv_v171,rv_vl155);
mv rv_v177=m_and(rv_v175,rv_v176,rv_vl155);
iv rv_v178=i_splat((int32_t)(2),rv_vl155);
mv rv_v179=f_ge(rv_v168,rv_v171,rv_vl155);
iv rv_v180=i_splat((int32_t)(1),rv_vl155);
iv rv_v181=i_splat((int32_t)(3),rv_vl155);
iv rv_v182=i_sel(rv_v181,rv_v180,rv_v179,rv_vl155);
iv rv_v183=i_sel(rv_v182,rv_v178,rv_v177,rv_vl155);
iv rv_v184=i_sel(rv_v183,rv_v174,rv_v173,rv_vl155);
i_store(&PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v184,rv_vl155);
fv rv_v185=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl155);
fv rv_v186=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl155);
mv rv_v187=f_ge(rv_v185,rv_v186,rv_vl155);
fv rv_v188=f_sel(rv_v186,rv_v185,rv_v187,rv_vl155);
fv rv_v189=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl155);
fv rv_v190=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl155);
mv rv_v191=f_ge(rv_v189,rv_v190,rv_vl155);
fv rv_v192=f_sel(rv_v190,rv_v189,rv_v191,rv_vl155);
mv rv_v193=f_ge(rv_v188,rv_v192,rv_vl155);
fv rv_v194=f_sel(rv_v192,rv_v188,rv_v193,rv_vl155);
f_store(&P[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v194,rv_vl155);
}
t11+=(int)rv_vl155*1;
}
}
}
}
}
}
}
}

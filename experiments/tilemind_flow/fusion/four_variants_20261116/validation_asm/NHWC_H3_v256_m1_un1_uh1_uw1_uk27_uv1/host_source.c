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
for(t13 = 4 * t2;t13 <= ((4 * t2) + 3);t13++){
for(t15 = 0;t15 <= 15;t15++){
for(t17 = 0;t17 <= 15;t17++){
{
for(t19 = 0;t19 <= (63 - 26);t19 += 27){
long v_origin;
size_t rv_region3_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
vr[1][0]=O[t13][t15][t17][t19 + 1];
vr[2][0]=O[t13][t15][t17][t19 + 2];
vr[3][0]=O[t13][t15][t17][t19 + 3];
vr[4][0]=O[t13][t15][t17][t19 + 4];
vr[5][0]=O[t13][t15][t17][t19 + 5];
vr[6][0]=O[t13][t15][t17][t19 + 6];
vr[7][0]=O[t13][t15][t17][t19 + 7];
vr[8][0]=O[t13][t15][t17][t19 + 8];
vr[9][0]=O[t13][t15][t17][t19 + 9];
vr[10][0]=O[t13][t15][t17][t19 + 10];
vr[11][0]=O[t13][t15][t17][t19 + 11];
vr[12][0]=O[t13][t15][t17][t19 + 12];
vr[13][0]=O[t13][t15][t17][t19 + 13];
vr[14][0]=O[t13][t15][t17][t19 + 14];
vr[15][0]=O[t13][t15][t17][t19 + 15];
vr[16][0]=O[t13][t15][t17][t19 + 16];
vr[17][0]=O[t13][t15][t17][t19 + 17];
vr[18][0]=O[t13][t15][t17][t19 + 18];
vr[19][0]=O[t13][t15][t17][t19 + 19];
vr[20][0]=O[t13][t15][t17][t19 + 20];
vr[21][0]=O[t13][t15][t17][t19 + 21];
vr[22][0]=O[t13][t15][t17][t19 + 22];
vr[23][0]=O[t13][t15][t17][t19 + 23];
vr[24][0]=O[t13][t15][t17][t19 + 24];
vr[25][0]=O[t13][t15][t17][t19 + 25];
vr[26][0]=O[t13][t15][t17][t19 + 26];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 3])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 4])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 5])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 6])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 7])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 8])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 9])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 10])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 11])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 12])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 13])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 14])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 15])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 16])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 17])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 18])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 20])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 21])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 22])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 23])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 24])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 25])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19 + 26])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 3])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 4])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 5])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 6])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 7])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 8])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 9])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 10])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 11])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 12])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 13])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 14])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 15])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 16])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 17])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 18])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 20])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 21])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 22])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 23])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 24])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 25])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19 + 26])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 3])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 4])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 5])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 6])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 7])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 8])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 9])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 10])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 11])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 12])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 13])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 14])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 15])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 16])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 17])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 18])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 20])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 21])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 22])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 23])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 24])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 25])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19 + 26])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 3])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 4])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 5])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 6])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 7])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 8])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 9])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 10])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 11])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 12])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 13])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 14])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 15])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 16])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 17])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 18])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 20])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 21])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 22])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 23])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 24])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 25])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19 + 26])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 3])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 4])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 5])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 6])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 7])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 8])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 9])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 10])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 11])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 12])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 13])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 14])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 15])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 16])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 17])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 18])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 20])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 21])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 22])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 23])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 24])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 25])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19 + 26])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 3])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 4])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 5])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 6])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 7])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 8])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 9])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 10])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 11])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 12])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 13])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 14])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 15])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 16])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 17])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 18])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 20])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 21])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 22])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 23])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 24])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 25])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19 + 26])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 3])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 4])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 5])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 6])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 7])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 8])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 9])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 10])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 11])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 12])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 13])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 14])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 15])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 16])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 17])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 18])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 20])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 21])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 22])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 23])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 24])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 25])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19 + 26])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 3])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 4])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 5])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 6])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 7])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 8])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 9])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 10])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 11])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 12])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 13])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 14])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 15])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 16])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 17])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 18])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 20])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 21])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 22])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 23])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 24])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 25])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19 + 26])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 1])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 2])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 3])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 4])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 5])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 6])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 7])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 8])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 9])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 10])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 11])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 12])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 13])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 14])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 15])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 16])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 17])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 18])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 19])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 20])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 21])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 22])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 23])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 24])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[29][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 25])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[27][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region3_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19 + 26])+z*(256));
for(size_t z=0;z<rv_region3_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region3_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region3_vl;z++) vr[26][0]+=vr[31][z];
}
O[t13][t15][t17][t19]=vr[0][0];
O[t13][t15][t17][t19 + 1]=vr[1][0];
O[t13][t15][t17][t19 + 2]=vr[2][0];
O[t13][t15][t17][t19 + 3]=vr[3][0];
O[t13][t15][t17][t19 + 4]=vr[4][0];
O[t13][t15][t17][t19 + 5]=vr[5][0];
O[t13][t15][t17][t19 + 6]=vr[6][0];
O[t13][t15][t17][t19 + 7]=vr[7][0];
O[t13][t15][t17][t19 + 8]=vr[8][0];
O[t13][t15][t17][t19 + 9]=vr[9][0];
O[t13][t15][t17][t19 + 10]=vr[10][0];
O[t13][t15][t17][t19 + 11]=vr[11][0];
O[t13][t15][t17][t19 + 12]=vr[12][0];
O[t13][t15][t17][t19 + 13]=vr[13][0];
O[t13][t15][t17][t19 + 14]=vr[14][0];
O[t13][t15][t17][t19 + 15]=vr[15][0];
O[t13][t15][t17][t19 + 16]=vr[16][0];
O[t13][t15][t17][t19 + 17]=vr[17][0];
O[t13][t15][t17][t19 + 18]=vr[18][0];
O[t13][t15][t17][t19 + 19]=vr[19][0];
O[t13][t15][t17][t19 + 20]=vr[20][0];
O[t13][t15][t17][t19 + 21]=vr[21][0];
O[t13][t15][t17][t19 + 22]=vr[22][0];
O[t13][t15][t17][t19 + 23]=vr[23][0];
O[t13][t15][t17][t19 + 24]=vr[24][0];
O[t13][t15][t17][t19 + 25]=vr[25][0];
O[t13][t15][t17][t19 + 26]=vr[26][0];
rv_region3_vl=1;
for(size_t z=0;z<rv_region3_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t13][t15][t17][t19 + 1]=vr[1][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t13][t15][t17][t19 + 2]=vr[2][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t13][t15][t17][t19 + 3]=vr[3][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t13][t15][t17][t19 + 4]=vr[4][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t13][t15][t17][t19 + 5]=vr[5][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t13][t15][t17][t19 + 6]=vr[6][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t13][t15][t17][t19 + 7]=vr[7][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t13][t15][t17][t19 + 8]=vr[8][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[t13][t15][t17][t19 + 9]=vr[9][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[t13][t15][t17][t19 + 10]=vr[10][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[t13][t15][t17][t19 + 11]=vr[11][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
R[t13][t15][t17][t19 + 12]=vr[12][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
R[t13][t15][t17][t19 + 13]=vr[13][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[14][z]=vr[14][z]>0.0f?vr[14][z]:0.0f;
R[t13][t15][t17][t19 + 14]=vr[14][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[15][z]=vr[15][z]>0.0f?vr[15][z]:0.0f;
R[t13][t15][t17][t19 + 15]=vr[15][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[16][z]=vr[16][z]>0.0f?vr[16][z]:0.0f;
R[t13][t15][t17][t19 + 16]=vr[16][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[17][z]=vr[17][z]>0.0f?vr[17][z]:0.0f;
R[t13][t15][t17][t19 + 17]=vr[17][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[18][z]=vr[18][z]>0.0f?vr[18][z]:0.0f;
R[t13][t15][t17][t19 + 18]=vr[18][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[19][z]=vr[19][z]>0.0f?vr[19][z]:0.0f;
R[t13][t15][t17][t19 + 19]=vr[19][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[20][z]=vr[20][z]>0.0f?vr[20][z]:0.0f;
R[t13][t15][t17][t19 + 20]=vr[20][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[21][z]=vr[21][z]>0.0f?vr[21][z]:0.0f;
R[t13][t15][t17][t19 + 21]=vr[21][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[22][z]=vr[22][z]>0.0f?vr[22][z]:0.0f;
R[t13][t15][t17][t19 + 22]=vr[22][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[23][z]=vr[23][z]>0.0f?vr[23][z]:0.0f;
R[t13][t15][t17][t19 + 23]=vr[23][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[24][z]=vr[24][z]>0.0f?vr[24][z]:0.0f;
R[t13][t15][t17][t19 + 24]=vr[24][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[25][z]=vr[25][z]>0.0f?vr[25][z]:0.0f;
R[t13][t15][t17][t19 + 25]=vr[25][0];
for(size_t z=0;z<rv_region3_vl;z++)vr[26][z]=vr[26][z]>0.0f?vr[26][z]:0.0f;
R[t13][t15][t17][t19 + 26]=vr[26][0];
}
for(t19 = t19;t19 <= 63;t19++){
long v_origin;
size_t rv_region4_vl=8;float vr[32][8];
vr[0][0]=O[t13][t15][t17][t19];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 0)][(t17 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 1)][(t17 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region4_vl;z++) vr[1][z]=*(float*)((char*)(&I[t13][t15 + (0 + 2)][(t17 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region4_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t19])+z*(256));
for(size_t z=0;z<rv_region4_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region4_vl;z++) vr[0][0]+=vr[5][z];
}
O[t13][t15][t17][t19]=vr[0][0];
rv_region4_vl=1;
for(size_t z=0;z<rv_region4_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t13][t15][t17][t19]=vr[0][0];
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
size_t rv_vl5=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v6=f_splat((float)(0.0f),rv_vl5);
f_store(&bn_sqsum[t5],4,rv_v6,rv_vl5);
}
t5+=(int)rv_vl5*1;
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl7=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v8=f_splat((float)(0.0f),rv_vl7);
f_store(&bn_sum[t5],4,rv_v8,rv_vl7);
}
t5+=(int)rv_vl7*1;
}
}
{
for(t5 = 8 * t2;t5 <= (((8 * t2) + 7) - 7);t5 += 8){
long v_origin;
size_t rv_region9_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
vr[2][0]=bn_sum[t5 + 2];
vr[3][0]=bn_sum[t5 + 3];
vr[4][0]=bn_sum[t5 + 4];
vr[5][0]=bn_sum[t5 + 5];
vr[6][0]=bn_sum[t5 + 6];
vr[7][0]=bn_sum[t5 + 7];
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][0]+=vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5 + 3])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5 + 4])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][0]+=vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5 + 5])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][0]+=vr[8][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5 + 6])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[5][0]+=vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5 + 7])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++) vr[6][0]+=vr[8][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[7][0]+=vr[9][z];
}
}
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
bn_sum[t5 + 2]=vr[2][0];
bn_sum[t5 + 3]=vr[3][0];
bn_sum[t5 + 4]=vr[4][0];
bn_sum[t5 + 5]=vr[5][0];
bn_sum[t5 + 6]=vr[6][0];
bn_sum[t5 + 7]=vr[7][0];
}
for(t5 = t5;t5 <= ((8 * t2) + 7);t5++){
long v_origin;
size_t rv_region10_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(t7 = 0;t7 <= 31;t7++){
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region10_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region10_vl;z++) vr[0][0]+=vr[1][z];
}
}
}
bn_sum[t5]=vr[0][0];
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl11=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v12=f_load(&bn_sum[t5],4,rv_vl11);
fv rv_v13=f_splat((float)(1.0f / 8192),rv_vl11);
fv rv_v14=f_mul(rv_v12,rv_v13,rv_vl11);
f_store(&bn_mean[t5],4,rv_v14,rv_vl11);
}
t5+=(int)rv_vl11*1;
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl15=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v16=f_splat((float)(1.0f - 0.1f),rv_vl15);
fv rv_v17=f_load(&bn_running_mean[t5],4,rv_vl15);
fv rv_v18=f_mul(rv_v16,rv_v17,rv_vl15);
fv rv_v19=f_splat((float)(0.1f),rv_vl15);
fv rv_v20=f_load(&bn_mean[t5],4,rv_vl15);
fv rv_v21=f_mul(rv_v19,rv_v20,rv_vl15);
fv rv_v22=f_add(rv_v18,rv_v21,rv_vl15);
f_store(&bn_running_mean[t5],4,rv_v22,rv_vl15);
}
t5+=(int)rv_vl15*1;
}
}
{
for(t5 = 8 * t2;t5 <= (((8 * t2) + 7) - 7);t5 += 8){
long v_origin;
size_t rv_region23_vl=8;float vr[32][8];
vr[0][0]=bn_sqsum[t5];
vr[1][0]=bn_sqsum[t5 + 1];
vr[2][0]=bn_sqsum[t5 + 2];
vr[3][0]=bn_sqsum[t5 + 3];
vr[4][0]=bn_sqsum[t5 + 4];
vr[5][0]=bn_sqsum[t5 + 5];
vr[6][0]=bn_sqsum[t5 + 6];
vr[7][0]=bn_sqsum[t5 + 7];
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=8){
for(size_t z=0;z<rv_region23_vl;z++) vr[8][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++){float d=vr[8][z]-(bn_mean[t5]);vr[10][z]=d*d;}
for(size_t z=0;z<rv_region23_vl;z++) vr[9][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region23_vl;z++){float d=vr[9][z]-(bn_mean[t5 + 1]);vr[10][z]=d*d;}
for(size_t z=0;z<rv_region23_vl;z++) vr[8][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region23_vl;z++){float d=vr[8][z]-(bn_mean[t5 + 2]);vr[10][z]=d*d;}
for(size_t z=0;z<rv_region23_vl;z++) vr[9][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 3])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region23_vl;z++){float d=vr[9][z]-(bn_mean[t5 + 3]);vr[10][z]=d*d;}
for(size_t z=0;z<rv_region23_vl;z++) vr[8][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 4])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region23_vl;z++){float d=vr[8][z]-(bn_mean[t5 + 4]);vr[10][z]=d*d;}
for(size_t z=0;z<rv_region23_vl;z++) vr[9][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 5])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region23_vl;z++){float d=vr[9][z]-(bn_mean[t5 + 5]);vr[10][z]=d*d;}
for(size_t z=0;z<rv_region23_vl;z++) vr[8][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 6])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++) vr[5][0]+=vr[10][z];
for(size_t z=0;z<rv_region23_vl;z++){float d=vr[8][z]-(bn_mean[t5 + 6]);vr[10][z]=d*d;}
for(size_t z=0;z<rv_region23_vl;z++) vr[9][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 7])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++) vr[6][0]+=vr[10][z];
for(size_t z=0;z<rv_region23_vl;z++){float d=vr[9][z]-(bn_mean[t5 + 7]);vr[10][z]=d*d;}
for(size_t z=0;z<rv_region23_vl;z++) vr[7][0]+=vr[10][z];
}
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
}
for(t5 = t5;t5 <= ((8 * t2) + 7);t5++){
long v_origin;
size_t rv_region24_vl=8;float vr[32][8];
vr[0][0]=bn_sqsum[t5];
for(t7 = 31;t7 <= 62;t7++){
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=8){
for(size_t z=0;z<rv_region24_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5])+z*(256));
for(size_t z=0;z<rv_region24_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region24_vl;z++) vr[0][0]+=vr[3][z];
}
}
}
bn_sqsum[t5]=vr[0][0];
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl25=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v26=f_load(&bn_sqsum[t5],4,rv_vl25);
fv rv_v27=f_splat((float)(1.0f / 8192),rv_vl25);
fv rv_v28=f_mul(rv_v26,rv_v27,rv_vl25);
f_store(&bn_var[t5],4,rv_v28,rv_vl25);
}
t5+=(int)rv_vl25*1;
}
}
for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl29=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v30=f_load(&R[0][0][0][t5],4,rv_vl29);
fv rv_v31=f_load(&bn_mean[t5],4,rv_vl29);
fv rv_v32=f_sub(rv_v30,rv_v31,rv_vl29);
fv rv_v33=f_load(&bn_invstd[0][t5],4,rv_vl29);
fv rv_v34=f_mul(rv_v32,rv_v33,rv_vl29);
f_store(&Xnorm[0][0][0][t5],4,rv_v34,rv_vl29);
}
t5+=(int)rv_vl29*1;
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl35=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v36=f_load(&bn_gamma[t5],4,rv_vl35);
fv rv_v37=f_load(&Xnorm[0][0][0][t5],4,rv_vl35);
fv rv_v38=f_mul(rv_v36,rv_v37,rv_vl35);
fv rv_v39=f_load(&bn_beta[t5],4,rv_vl35);
fv rv_v40=f_add(rv_v38,rv_v39,rv_vl35);
f_store(&Y[0][0][0][t5],4,rv_v40,rv_vl35);
}
t5+=(int)rv_vl35*1;
}
}
{
t5 = 8 * t2;
while(t5<=((8 * t2) + 7)){
size_t rv_vl41=f_vl((size_t)((((8 * t2) + 7)-t5)/1+1));
{
fv rv_v42=f_splat((float)(1.0f - 0.1f),rv_vl41);
fv rv_v43=f_load(&bn_running_var[t5],4,rv_vl41);
fv rv_v44=f_mul(rv_v42,rv_v43,rv_vl41);
fv rv_v45=f_splat((float)(0.1f),rv_vl41);
fv rv_v46=f_load(&bn_var[t5],4,rv_vl41);
fv rv_v47=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl41);
fv rv_v48=f_mul(rv_v46,rv_v47,rv_vl41);
fv rv_v49=f_mul(rv_v45,rv_v48,rv_vl41);
fv rv_v50=f_add(rv_v44,rv_v49,rv_vl41);
f_store(&bn_running_var[t5],4,rv_v50,rv_vl41);
}
t5+=(int)rv_vl41*1;
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
{
t7 = 31;
while(t7<=(45)){
size_t rv_vl51=f_vl((size_t)(((45)-t7)/1+1));
{
fv rv_v52=f_load(&R[0][0][t7 - 30][t5],256,rv_vl51);
fv rv_v53=f_splat((float)(bn_mean[t5]),rv_vl51);
fv rv_v54=f_sub(rv_v52,rv_v53,rv_vl51);
fv rv_v55=f_splat((float)(bn_invstd[0][t5]),rv_vl51);
fv rv_v56=f_mul(rv_v54,rv_v55,rv_vl51);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v56,rv_vl51);
fv rv_v57=f_splat((float)(bn_gamma[t5]),rv_vl51);
fv rv_v58=f_mul(rv_v57,rv_v56,rv_vl51);
fv rv_v59=f_splat((float)(bn_beta[t5]),rv_vl51);
fv rv_v60=f_add(rv_v58,rv_v59,rv_vl51);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v60,rv_vl51);
}
t7+=(int)rv_vl51*1;
}
}
}
for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++){
for(t7 = 31;t7 <= 45;t7++){
{
t9 = 30;
while(t9<=(45)){
size_t rv_vl61=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v62=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl61);
fv rv_v63=f_splat((float)(bn_mean[t5]),rv_vl61);
fv rv_v64=f_sub(rv_v62,rv_v63,rv_vl61);
fv rv_v65=f_splat((float)(bn_invstd[0][t5]),rv_vl61);
fv rv_v66=f_mul(rv_v64,rv_v65,rv_vl61);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v66,rv_vl61);
fv rv_v67=f_splat((float)(bn_gamma[t5]),rv_vl61);
fv rv_v68=f_mul(rv_v67,rv_v66,rv_vl61);
fv rv_v69=f_splat((float)(bn_beta[t5]),rv_vl61);
fv rv_v70=f_add(rv_v68,rv_v69,rv_vl61);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v70,rv_vl61);
}
t9+=(int)rv_vl61*1;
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
size_t rv_vl71=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v72=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl71);
fv rv_v73=f_splat((float)(bn_mean[t5]),rv_vl71);
fv rv_v74=f_sub(rv_v72,rv_v73,rv_vl71);
fv rv_v75=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl71);
fv rv_v76=f_mul(rv_v74,rv_v75,rv_vl71);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v76,rv_vl71);
fv rv_v77=f_splat((float)(bn_gamma[t5]),rv_vl71);
fv rv_v78=f_mul(rv_v77,rv_v76,rv_vl71);
fv rv_v79=f_splat((float)(bn_beta[t5]),rv_vl71);
fv rv_v80=f_add(rv_v78,rv_v79,rv_vl71);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v80,rv_vl71);
}
t11+=(int)rv_vl71*1;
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
for(t4 = 0;t4 <= 1;t4++){
for(t9 = 0;t9 <= 31;t9++){
for(t11 = 4 * t4;t11 <= ((4 * t4) + 3);t11++){
for(t13 = 0;t13 <= 7;t13++){
{
t15 = 0;
while(t15<=(63)){
size_t rv_vl81=f_vl((size_t)(((63)-t15)/1+1));
{
fv rv_v82=f_load(&Y[t9][2 * t11][2 * t13][t15],4,rv_vl81);
fv rv_v83=f_load(&Y[t9][(2 * t11) + 1][2 * t13][t15],4,rv_vl81);
mv rv_v84=f_ge(rv_v82,rv_v83,rv_vl81);
fv rv_v85=f_sel(rv_v83,rv_v82,rv_v84,rv_vl81);
fv rv_v86=f_load(&Y[t9][2 * t11][(2 * t13) + 1][t15],4,rv_vl81);
fv rv_v87=f_load(&Y[t9][(2 * t11) + 1][(2 * t13) + 1][t15],4,rv_vl81);
mv rv_v88=f_ge(rv_v86,rv_v87,rv_vl81);
fv rv_v89=f_sel(rv_v87,rv_v86,rv_v88,rv_vl81);
mv rv_v90=f_ge(rv_v85,rv_v89,rv_vl81);
fv rv_v91=f_sel(rv_v89,rv_v85,rv_v90,rv_vl81);
f_store(&P[t9][t11][t13][t15],4,rv_v91,rv_vl81);
fv rv_v92=f_load(&Y[t9][2 * t11][2 * t13][t15],4,rv_vl81);
fv rv_v93=f_load(&Y[t9][(2 * t11) + 1][2 * t13][t15],4,rv_vl81);
mv rv_v94=f_ge(rv_v92,rv_v93,rv_vl81);
fv rv_v95=f_load(&Y[t9][2 * t11][(2 * t13) + 1][t15],4,rv_vl81);
mv rv_v96=f_ge(rv_v92,rv_v95,rv_vl81);
mv rv_v97=m_and(rv_v94,rv_v96,rv_vl81);
fv rv_v98=f_load(&Y[t9][(2 * t11) + 1][(2 * t13) + 1][t15],4,rv_vl81);
mv rv_v99=f_ge(rv_v92,rv_v98,rv_vl81);
mv rv_v100=m_and(rv_v97,rv_v99,rv_vl81);
iv rv_v101=i_splat((int32_t)(0),rv_vl81);
mv rv_v102=f_ge(rv_v93,rv_v95,rv_vl81);
mv rv_v103=f_ge(rv_v93,rv_v98,rv_vl81);
mv rv_v104=m_and(rv_v102,rv_v103,rv_vl81);
iv rv_v105=i_splat((int32_t)(2),rv_vl81);
mv rv_v106=f_ge(rv_v95,rv_v98,rv_vl81);
iv rv_v107=i_splat((int32_t)(1),rv_vl81);
iv rv_v108=i_splat((int32_t)(3),rv_vl81);
iv rv_v109=i_sel(rv_v108,rv_v107,rv_v106,rv_vl81);
iv rv_v110=i_sel(rv_v109,rv_v105,rv_v104,rv_vl81);
iv rv_v111=i_sel(rv_v110,rv_v101,rv_v100,rv_vl81);
i_store(&PoolIdx[t9][t11][t13][t15],4,rv_v111,rv_vl81);
}
t15+=(int)rv_vl81*1;
}
}
}
}
}
}
}
}

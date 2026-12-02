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
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(2, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region5_vl=8;float vr[32][8];
vr[0][0]=O[0][0][0][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region5_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0][t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][t7][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][0][0][t5]=vr[0][0];
rv_region5_vl=1;
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][0][t5]=vr[0][0];
}
}
}
for(t4 = 1;t4 <= 2;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(4, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region6_vl=8;float vr[32][8];
vr[0][0]=O[0][0][0][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region6_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][1][t7 - 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][t7 - 2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][0][0][t5]=vr[0][0];
rv_region6_vl=1;
for(size_t z=0;z<rv_region6_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][0][t5]=vr[0][0];
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl7=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v8=f_splat((float)(0.0f),rv_vl7);
f_store(&bn_sum[t5],4,rv_v8,rv_vl7);
}
t5+=(int)rv_vl7*1;
}
}
for(t4 = 2;t4 <= 3;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region9_vl=8;float vr[32][8];
vr[0][0]=O[0][0][0][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region9_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][2][t7 - 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][t7 - 4][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][0][0][t5]=vr[0][0];
rv_region9_vl=1;
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][0][t5]=vr[0][0];
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl10=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v11=f_load(&R[0][0][0][t5],4,rv_vl10);
fv rv_v12=f_load(&bn_sum[t5],4,rv_vl10);
fv rv_v13=f_add(rv_v12,rv_v11,rv_vl10);
f_store(&bn_sum[t5],4,rv_v13,rv_vl10);
}
t5+=(int)rv_vl10*1;
}
}
for(t4 = 0;t4 <= 7;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5] = bias[t5];
{
long v_origin;
size_t rv_region14_vl=8;float vr[32][8];
vr[0][0]=O[0][0][t7][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][0][t7][t5]=vr[0][0];
rv_region14_vl=1;
for(size_t z=0;z<rv_region14_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][t7][t5]=vr[0][0];
}
bn_sum[t5] += R[0][0][t7][t5];
}
}
}
for(t4 = 0;t4 <= 7;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 12);t7 += 13){
for(t9 = 0;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7 + 3][t9][t5] = bias[t5];
O[0][t7 + 4][t9][t5] = bias[t5];
O[0][t7 + 5][t9][t5] = bias[t5];
O[0][t7 + 6][t9][t5] = bias[t5];
O[0][t7 + 7][t9][t5] = bias[t5];
O[0][t7 + 8][t9][t5] = bias[t5];
O[0][t7 + 9][t9][t5] = bias[t5];
O[0][t7 + 10][t9][t5] = bias[t5];
O[0][t7 + 11][t9][t5] = bias[t5];
O[0][t7 + 12][t9][t5] = bias[t5];
{
long v_origin;
size_t rv_region15_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7 + 1][t9][t5];
vr[2][0]=O[0][t7 + 2][t9][t5];
vr[3][0]=O[0][t7 + 3][t9][t5];
vr[4][0]=O[0][t7 + 4][t9][t5];
vr[5][0]=O[0][t7 + 5][t9][t5];
vr[6][0]=O[0][t7 + 6][t9][t5];
vr[7][0]=O[0][t7 + 7][t9][t5];
vr[8][0]=O[0][t7 + 8][t9][t5];
vr[9][0]=O[0][t7 + 9][t9][t5];
vr[10][0]=O[0][t7 + 10][t9][t5];
vr[11][0]=O[0][t7 + 11][t9][t5];
vr[12][0]=O[0][t7 + 12][t9][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 3) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 4) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 5) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 6) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 7) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 8) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 9) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 10) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 11) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 12) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 3) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 4) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 5) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 6) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 7) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 8) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 9) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 10) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 11) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 12) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 3) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 4) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 5) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 6) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 7) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 8) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 9) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 10) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 11) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 12) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 3) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 4) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 5) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 6) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 7) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 8) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 9) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 10) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 11) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 12) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 3) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 4) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 5) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 6) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 7) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 8) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 9) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 10) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 11) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 12) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 3) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 4) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 5) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 6) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 7) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 8) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 9) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 10) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 11) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 12) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 3) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 4) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 5) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 6) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 7) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 8) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 9) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 10) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 11) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 12) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 3) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 4) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 5) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 6) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 7) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 8) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 9) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 10) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 11) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 12) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 3) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 4) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 5) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 6) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 7) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 8) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 9) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 10) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[15][z]=*(float*)((char*)(&I[0][(t7 + 11) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[13][z]=*(float*)((char*)(&I[0][(t7 + 12) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region15_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[12][0]+=vr[17][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7 + 1][t9][t5]=vr[1][0];
O[0][t7 + 2][t9][t5]=vr[2][0];
O[0][t7 + 3][t9][t5]=vr[3][0];
O[0][t7 + 4][t9][t5]=vr[4][0];
O[0][t7 + 5][t9][t5]=vr[5][0];
O[0][t7 + 6][t9][t5]=vr[6][0];
O[0][t7 + 7][t9][t5]=vr[7][0];
O[0][t7 + 8][t9][t5]=vr[8][0];
O[0][t7 + 9][t9][t5]=vr[9][0];
O[0][t7 + 10][t9][t5]=vr[10][0];
O[0][t7 + 11][t9][t5]=vr[11][0];
O[0][t7 + 12][t9][t5]=vr[12][0];
rv_region15_vl=1;
for(size_t z=0;z<rv_region15_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7 + 1][t9][t5]=vr[1][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7 + 2][t9][t5]=vr[2][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[0][t7 + 3][t9][t5]=vr[3][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[0][t7 + 4][t9][t5]=vr[4][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[0][t7 + 5][t9][t5]=vr[5][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[0][t7 + 6][t9][t5]=vr[6][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[0][t7 + 7][t9][t5]=vr[7][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[0][t7 + 8][t9][t5]=vr[8][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[0][t7 + 9][t9][t5]=vr[9][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[0][t7 + 10][t9][t5]=vr[10][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[0][t7 + 11][t9][t5]=vr[11][0];
for(size_t z=0;z<rv_region15_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
R[0][t7 + 12][t9][t5]=vr[12][0];
}
}
{
long v_origin;
size_t rv_region16_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region16_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region17_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7 + 1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region18_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7 + 2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region19_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7 + 3][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region20_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7 + 4][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region21_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7 + 5][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region22_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7 + 6][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region23_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region23_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7 + 7][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region23_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region24_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region24_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7 + 8][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region24_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region25_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region25_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7 + 9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region25_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region26_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region26_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7 + 10][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region26_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region27_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region27_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7 + 11][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region27_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region28_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region28_vl;z++) vr[1][z]=*(float*)((char*)(&R[0][t7 + 12][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region28_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
{
long v_origin;
size_t rv_region29_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region29_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region29_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region29_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region29_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region29_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region29_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region29_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region29_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region29_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region29_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region29_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region29_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region29_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region29_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region29_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region29_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region29_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region29_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region29_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region29_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region29_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region29_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region29_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region29_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region29_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region29_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region29_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region29_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region29_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region29_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region29_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region29_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region29_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region29_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region29_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region29_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][t7][t9][t5]=vr[0][0];
rv_region29_vl=1;
for(size_t z=0;z<rv_region29_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
}
bn_sum[t5] += R[0][t7][t9][t5];
}
}
}
}
}
for(t4 = 0;t4 <= 15;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 1);t7 += 2){
for(t9 = 0;t9 <= (15 - 12);t9 += 13){
for(t11 = 0;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 3][t11][t5] = bias[t5];
O[t7 + 1][t9 + 3][t11][t5] = bias[t5];
O[t7][t9 + 4][t11][t5] = bias[t5];
O[t7 + 1][t9 + 4][t11][t5] = bias[t5];
O[t7][t9 + 5][t11][t5] = bias[t5];
O[t7 + 1][t9 + 5][t11][t5] = bias[t5];
O[t7][t9 + 6][t11][t5] = bias[t5];
O[t7 + 1][t9 + 6][t11][t5] = bias[t5];
O[t7][t9 + 7][t11][t5] = bias[t5];
O[t7 + 1][t9 + 7][t11][t5] = bias[t5];
O[t7][t9 + 8][t11][t5] = bias[t5];
O[t7 + 1][t9 + 8][t11][t5] = bias[t5];
O[t7][t9 + 9][t11][t5] = bias[t5];
O[t7 + 1][t9 + 9][t11][t5] = bias[t5];
O[t7][t9 + 10][t11][t5] = bias[t5];
O[t7 + 1][t9 + 10][t11][t5] = bias[t5];
O[t7][t9 + 11][t11][t5] = bias[t5];
O[t7 + 1][t9 + 11][t11][t5] = bias[t5];
O[t7][t9 + 12][t11][t5] = bias[t5];
O[t7 + 1][t9 + 12][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region30_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7 + 1][t9][t11][t5];
vr[2][0]=O[t7][t9 + 1][t11][t5];
vr[3][0]=O[t7 + 1][t9 + 1][t11][t5];
vr[4][0]=O[t7][t9 + 2][t11][t5];
vr[5][0]=O[t7 + 1][t9 + 2][t11][t5];
vr[6][0]=O[t7][t9 + 3][t11][t5];
vr[7][0]=O[t7 + 1][t9 + 3][t11][t5];
vr[8][0]=O[t7][t9 + 4][t11][t5];
vr[9][0]=O[t7 + 1][t9 + 4][t11][t5];
vr[10][0]=O[t7][t9 + 5][t11][t5];
vr[11][0]=O[t7 + 1][t9 + 5][t11][t5];
vr[12][0]=O[t7][t9 + 6][t11][t5];
vr[13][0]=O[t7 + 1][t9 + 6][t11][t5];
vr[14][0]=O[t7][t9 + 7][t11][t5];
vr[15][0]=O[t7 + 1][t9 + 7][t11][t5];
vr[16][0]=O[t7][t9 + 8][t11][t5];
vr[17][0]=O[t7 + 1][t9 + 8][t11][t5];
vr[18][0]=O[t7][t9 + 9][t11][t5];
vr[19][0]=O[t7 + 1][t9 + 9][t11][t5];
vr[20][0]=O[t7][t9 + 10][t11][t5];
vr[21][0]=O[t7 + 1][t9 + 10][t11][t5];
vr[22][0]=O[t7][t9 + 11][t11][t5];
vr[23][0]=O[t7 + 1][t9 + 11][t11][t5];
vr[24][0]=O[t7][t9 + 12][t11][t5];
vr[25][0]=O[t7 + 1][t9 + 12][t11][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[0][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[1][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[2][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[3][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[4][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[5][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 3) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[6][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[7][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 4) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[8][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[9][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 5) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[10][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[11][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 6) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[12][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[13][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 7) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[14][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[15][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 8) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[16][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[17][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 9) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[18][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[19][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 10) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[20][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[21][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 11) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[22][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[23][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 12) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[24][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[25][0]+=vr[30][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[0][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[1][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[2][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[3][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[4][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[5][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 3) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[6][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[7][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 4) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[8][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[9][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 5) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[10][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[11][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 6) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[12][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[13][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 7) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[14][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[15][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 8) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[16][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[17][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 9) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[18][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[19][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 10) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[20][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[21][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 11) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[22][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[23][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 12) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[24][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[25][0]+=vr[30][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[0][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[1][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[2][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[3][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[4][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[5][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 3) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[6][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[7][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 4) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[8][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[9][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 5) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[10][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[11][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 6) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[12][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[13][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 7) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[14][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[15][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 8) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[16][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[17][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 9) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[18][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[19][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 10) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[20][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[21][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 11) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[22][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[23][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 12) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[24][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[25][0]+=vr[30][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[0][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[1][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[2][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[3][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[4][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[5][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 3) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[6][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[7][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 4) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[8][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[9][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 5) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[10][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[11][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 6) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[12][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[13][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 7) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[14][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[15][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 8) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[16][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[17][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 9) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[18][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[19][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 10) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[20][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[21][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 11) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[22][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[23][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 12) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[24][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[25][0]+=vr[30][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[0][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[1][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[2][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[3][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[4][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[5][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 3) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[6][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[7][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 4) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[8][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[9][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 5) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[10][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[11][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 6) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[12][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[13][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 7) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[14][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[15][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 8) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[16][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[17][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 9) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[18][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[19][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 10) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[20][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[21][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 11) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[22][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[23][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 12) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[24][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[25][0]+=vr[30][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[0][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[1][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[2][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[3][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[4][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[5][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 3) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[6][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[7][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 4) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[8][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[9][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 5) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[10][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[11][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 6) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[12][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[13][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 7) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[14][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[15][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 8) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[16][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[17][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 9) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[18][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[19][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 10) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[20][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[21][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 11) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[22][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[23][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 12) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[24][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[25][0]+=vr[30][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[0][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[1][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[2][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[3][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[4][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[5][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 3) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[6][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[7][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 4) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[8][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[9][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 5) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[10][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[11][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 6) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[12][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[13][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 7) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[14][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[15][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 8) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[16][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[17][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 9) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[18][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[19][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 10) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[20][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[21][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 11) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[22][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[23][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 12) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[24][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[25][0]+=vr[30][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[0][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[1][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[2][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[3][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[4][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[5][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 3) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[6][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[7][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 4) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[8][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[9][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 5) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[10][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[11][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 6) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[12][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[13][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 7) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[14][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[15][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 8) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[16][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[17][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 9) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[18][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[19][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 10) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[20][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[21][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 11) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[22][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[23][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 12) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[24][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[25][0]+=vr[30][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[0][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[1][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[2][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[3][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[4][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[5][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 3) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[6][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[7][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 4) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[8][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[9][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 5) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[10][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[11][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 6) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[12][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[13][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 7) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[14][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[15][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 8) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[16][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[17][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 9) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[18][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[19][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 10) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[20][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[21][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 11) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[22][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[23][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[28][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 12) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region30_vl;z++) vr[29][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region30_vl;z++) vr[24][0]+=vr[30][z];
for(size_t z=0;z<rv_region30_vl;z++)vr[30][z]=vr[28][z]*vr[29][z];
for(size_t z=0;z<rv_region30_vl;z++) vr[25][0]+=vr[30][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7 + 1][t9][t11][t5]=vr[1][0];
O[t7][t9 + 1][t11][t5]=vr[2][0];
O[t7 + 1][t9 + 1][t11][t5]=vr[3][0];
O[t7][t9 + 2][t11][t5]=vr[4][0];
O[t7 + 1][t9 + 2][t11][t5]=vr[5][0];
O[t7][t9 + 3][t11][t5]=vr[6][0];
O[t7 + 1][t9 + 3][t11][t5]=vr[7][0];
O[t7][t9 + 4][t11][t5]=vr[8][0];
O[t7 + 1][t9 + 4][t11][t5]=vr[9][0];
O[t7][t9 + 5][t11][t5]=vr[10][0];
O[t7 + 1][t9 + 5][t11][t5]=vr[11][0];
O[t7][t9 + 6][t11][t5]=vr[12][0];
O[t7 + 1][t9 + 6][t11][t5]=vr[13][0];
O[t7][t9 + 7][t11][t5]=vr[14][0];
O[t7 + 1][t9 + 7][t11][t5]=vr[15][0];
O[t7][t9 + 8][t11][t5]=vr[16][0];
O[t7 + 1][t9 + 8][t11][t5]=vr[17][0];
O[t7][t9 + 9][t11][t5]=vr[18][0];
O[t7 + 1][t9 + 9][t11][t5]=vr[19][0];
O[t7][t9 + 10][t11][t5]=vr[20][0];
O[t7 + 1][t9 + 10][t11][t5]=vr[21][0];
O[t7][t9 + 11][t11][t5]=vr[22][0];
O[t7 + 1][t9 + 11][t11][t5]=vr[23][0];
O[t7][t9 + 12][t11][t5]=vr[24][0];
O[t7 + 1][t9 + 12][t11][t5]=vr[25][0];
rv_region30_vl=1;
for(size_t z=0;z<rv_region30_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7 + 1][t9][t11][t5]=vr[1][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[2][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7 + 1][t9 + 1][t11][t5]=vr[3][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[4][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7 + 1][t9 + 2][t11][t5]=vr[5][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t7][t9 + 3][t11][t5]=vr[6][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t7 + 1][t9 + 3][t11][t5]=vr[7][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t7][t9 + 4][t11][t5]=vr[8][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[t7 + 1][t9 + 4][t11][t5]=vr[9][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[t7][t9 + 5][t11][t5]=vr[10][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[t7 + 1][t9 + 5][t11][t5]=vr[11][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
R[t7][t9 + 6][t11][t5]=vr[12][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
R[t7 + 1][t9 + 6][t11][t5]=vr[13][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[14][z]=vr[14][z]>0.0f?vr[14][z]:0.0f;
R[t7][t9 + 7][t11][t5]=vr[14][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[15][z]=vr[15][z]>0.0f?vr[15][z]:0.0f;
R[t7 + 1][t9 + 7][t11][t5]=vr[15][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[16][z]=vr[16][z]>0.0f?vr[16][z]:0.0f;
R[t7][t9 + 8][t11][t5]=vr[16][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[17][z]=vr[17][z]>0.0f?vr[17][z]:0.0f;
R[t7 + 1][t9 + 8][t11][t5]=vr[17][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[18][z]=vr[18][z]>0.0f?vr[18][z]:0.0f;
R[t7][t9 + 9][t11][t5]=vr[18][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[19][z]=vr[19][z]>0.0f?vr[19][z]:0.0f;
R[t7 + 1][t9 + 9][t11][t5]=vr[19][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[20][z]=vr[20][z]>0.0f?vr[20][z]:0.0f;
R[t7][t9 + 10][t11][t5]=vr[20][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[21][z]=vr[21][z]>0.0f?vr[21][z]:0.0f;
R[t7 + 1][t9 + 10][t11][t5]=vr[21][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[22][z]=vr[22][z]>0.0f?vr[22][z]:0.0f;
R[t7][t9 + 11][t11][t5]=vr[22][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[23][z]=vr[23][z]>0.0f?vr[23][z]:0.0f;
R[t7 + 1][t9 + 11][t11][t5]=vr[23][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[24][z]=vr[24][z]>0.0f?vr[24][z]:0.0f;
R[t7][t9 + 12][t11][t5]=vr[24][0];
for(size_t z=0;z<rv_region30_vl;z++)vr[25][z]=vr[25][z]>0.0f?vr[25][z]:0.0f;
R[t7 + 1][t9 + 12][t11][t5]=vr[25][0];
}
}
}
for(t9 = t9;t9 <= 15;t9++){
for(t11 = 0;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region31_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7 + 1][t9][t11][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region31_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region31_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region31_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region31_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region31_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region31_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region31_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region31_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region31_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region31_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region31_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region31_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region31_vl;z++) vr[1][0]+=vr[6][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7 + 1][t9][t11][t5]=vr[1][0];
rv_region31_vl=1;
for(size_t z=0;z<rv_region31_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region31_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7 + 1][t9][t11][t5]=vr[1][0];
}
}
}
{
long v_origin;
size_t rv_region32_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(t9 = 0;t9 <= (15 - 12);t9 += 13){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 3][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 4][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 5][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 6][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 7][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 8][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 10][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 11][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 12][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
}
for(t9 = t9;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region32_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region32_vl;z++) vr[0][0]+=vr[1][z];
}
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region33_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(t9 = 0;t9 <= (15 - 12);t9 += 13){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9 + 1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9 + 2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9 + 3][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9 + 4][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9 + 5][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9 + 6][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9 + 7][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9 + 8][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9 + 9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9 + 10][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9 + 11][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9 + 12][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
}
for(t9 = t9;t9 <= 15;t9++){
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region33_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 + 1][t9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region33_vl;z++) vr[0][0]+=vr[1][z];
}
}
bn_sum[t5]=vr[0][0];
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 12);t9 += 13){
for(t11 = 0;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 3][t11][t5] = bias[t5];
O[t7][t9 + 4][t11][t5] = bias[t5];
O[t7][t9 + 5][t11][t5] = bias[t5];
O[t7][t9 + 6][t11][t5] = bias[t5];
O[t7][t9 + 7][t11][t5] = bias[t5];
O[t7][t9 + 8][t11][t5] = bias[t5];
O[t7][t9 + 9][t11][t5] = bias[t5];
O[t7][t9 + 10][t11][t5] = bias[t5];
O[t7][t9 + 11][t11][t5] = bias[t5];
O[t7][t9 + 12][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region34_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9 + 1][t11][t5];
vr[2][0]=O[t7][t9 + 2][t11][t5];
vr[3][0]=O[t7][t9 + 3][t11][t5];
vr[4][0]=O[t7][t9 + 4][t11][t5];
vr[5][0]=O[t7][t9 + 5][t11][t5];
vr[6][0]=O[t7][t9 + 6][t11][t5];
vr[7][0]=O[t7][t9 + 7][t11][t5];
vr[8][0]=O[t7][t9 + 8][t11][t5];
vr[9][0]=O[t7][t9 + 9][t11][t5];
vr[10][0]=O[t7][t9 + 10][t11][t5];
vr[11][0]=O[t7][t9 + 11][t11][t5];
vr[12][0]=O[t7][t9 + 12][t11][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[12][0]+=vr[17][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[0][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[1][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 3) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[2][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 4) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[3][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 5) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[4][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 6) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[5][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 7) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[6][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 8) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[7][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 9) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[8][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 10) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[9][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[15][z]=*(float*)((char*)(&I[t7][(t9 + 11) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[16][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[10][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[15][z]*vr[16][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[13][z]=*(float*)((char*)(&I[t7][(t9 + 12) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region34_vl;z++) vr[14][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++) vr[11][0]+=vr[17][z];
for(size_t z=0;z<rv_region34_vl;z++)vr[17][z]=vr[13][z]*vr[14][z];
for(size_t z=0;z<rv_region34_vl;z++) vr[12][0]+=vr[17][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9 + 1][t11][t5]=vr[1][0];
O[t7][t9 + 2][t11][t5]=vr[2][0];
O[t7][t9 + 3][t11][t5]=vr[3][0];
O[t7][t9 + 4][t11][t5]=vr[4][0];
O[t7][t9 + 5][t11][t5]=vr[5][0];
O[t7][t9 + 6][t11][t5]=vr[6][0];
O[t7][t9 + 7][t11][t5]=vr[7][0];
O[t7][t9 + 8][t11][t5]=vr[8][0];
O[t7][t9 + 9][t11][t5]=vr[9][0];
O[t7][t9 + 10][t11][t5]=vr[10][0];
O[t7][t9 + 11][t11][t5]=vr[11][0];
O[t7][t9 + 12][t11][t5]=vr[12][0];
rv_region34_vl=1;
for(size_t z=0;z<rv_region34_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region34_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[1][0];
for(size_t z=0;z<rv_region34_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[2][0];
for(size_t z=0;z<rv_region34_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7][t9 + 3][t11][t5]=vr[3][0];
for(size_t z=0;z<rv_region34_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9 + 4][t11][t5]=vr[4][0];
for(size_t z=0;z<rv_region34_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7][t9 + 5][t11][t5]=vr[5][0];
for(size_t z=0;z<rv_region34_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t7][t9 + 6][t11][t5]=vr[6][0];
for(size_t z=0;z<rv_region34_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t7][t9 + 7][t11][t5]=vr[7][0];
for(size_t z=0;z<rv_region34_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t7][t9 + 8][t11][t5]=vr[8][0];
for(size_t z=0;z<rv_region34_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[t7][t9 + 9][t11][t5]=vr[9][0];
for(size_t z=0;z<rv_region34_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[t7][t9 + 10][t11][t5]=vr[10][0];
for(size_t z=0;z<rv_region34_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[t7][t9 + 11][t11][t5]=vr[11][0];
for(size_t z=0;z<rv_region34_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
R[t7][t9 + 12][t11][t5]=vr[12][0];
}
}
{
long v_origin;
size_t rv_region35_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region35_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region35_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region36_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region36_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region36_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region37_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region37_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region37_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region38_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region38_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 3][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region38_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region39_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region39_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 4][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region39_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region40_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region40_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 5][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region40_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region41_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region41_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 6][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region41_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region42_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region42_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 7][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region42_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region43_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region43_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 8][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region43_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region44_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region44_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 9][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region44_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region45_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region45_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 10][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region45_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region46_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region46_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 11][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region46_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
{
long v_origin;
size_t rv_region47_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(v_origin=0;v_origin<(0)+16;v_origin+=8){
for(size_t z=0;z<rv_region47_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t9 + 12][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[0][0]+=vr[1][z];
}
bn_sum[t5]=vr[0][0];
}
}
for(t9 = t9;t9 <= 15;t9++){
for(t11 = 0;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region48_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[5][z];
}
O[t7][t9][t11][t5]=vr[0][0];
rv_region48_vl=1;
for(size_t z=0;z<rv_region48_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
}
bn_sum[t5] += R[t7][t9][t11][t5];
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
size_t rv_vl49=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v50=f_load(&bn_sum[t5],4,rv_vl49);
fv rv_v51=f_splat((float)(1.0f / 8192),rv_vl49);
fv rv_v52=f_mul(rv_v50,rv_v51,rv_vl49);
f_store(&bn_mean[t5],4,rv_v52,rv_vl49);
}
t5+=(int)rv_vl49*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl53=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v54=f_splat((float)(1.0f - 0.1f),rv_vl53);
fv rv_v55=f_load(&bn_running_mean[t5],4,rv_vl53);
fv rv_v56=f_mul(rv_v54,rv_v55,rv_vl53);
fv rv_v57=f_splat((float)(0.1f),rv_vl53);
fv rv_v58=f_load(&bn_mean[t5],4,rv_vl53);
fv rv_v59=f_mul(rv_v57,rv_v58,rv_vl53);
fv rv_v60=f_add(rv_v56,rv_v59,rv_vl53);
f_store(&bn_running_mean[t5],4,rv_v60,rv_vl53);
}
t5+=(int)rv_vl53*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 28);t5 += 29){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region61_vl=8;float vr[32][8];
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
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 1]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 2]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 3])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 3]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 4])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 4]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 5])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 6])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 6]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 7])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 7]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 8])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 8]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 9])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 9]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 10])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 10]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 11])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 11]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 12])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 12]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 13])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 13]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 14])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 14]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 15])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 15]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 16])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 16]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 17])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 17]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 18])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 18]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 19])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 19]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 20])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 20]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 21])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 21]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 22])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 22]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 23])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 23]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 24])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 24]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 25])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 25]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 26])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 26]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 27])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[26][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 27]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 28])+z*(256));
for(size_t z=0;z<rv_region61_vl;z++) vr[27][0]+=vr[31][z];
for(size_t z=0;z<rv_region61_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 28]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region61_vl;z++) vr[28][0]+=vr[31][z];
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
size_t rv_region62_vl=8;float vr[32][8];
vr[0][0]=bn_sqsum[t5];
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=8){
for(size_t z=0;z<rv_region62_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5])+z*(256));
for(size_t z=0;z<rv_region62_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region62_vl;z++) vr[0][0]+=vr[3][z];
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
size_t rv_vl63=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v64=f_load(&bn_sqsum[t5],4,rv_vl63);
fv rv_v65=f_splat((float)(1.0f / 8192),rv_vl63);
fv rv_v66=f_mul(rv_v64,rv_v65,rv_vl63);
f_store(&bn_var[t5],4,rv_v66,rv_vl63);
}
t5+=(int)rv_vl63*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl67=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v68=f_load(&R[0][0][0][t5],4,rv_vl67);
fv rv_v69=f_load(&bn_mean[t5],4,rv_vl67);
fv rv_v70=f_sub(rv_v68,rv_v69,rv_vl67);
fv rv_v71=f_load(&bn_invstd[0][t5],4,rv_vl67);
fv rv_v72=f_mul(rv_v70,rv_v71,rv_vl67);
f_store(&Xnorm[0][0][0][t5],4,rv_v72,rv_vl67);
}
t5+=(int)rv_vl67*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl73=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v74=f_load(&bn_gamma[t5],4,rv_vl73);
fv rv_v75=f_load(&Xnorm[0][0][0][t5],4,rv_vl73);
fv rv_v76=f_mul(rv_v74,rv_v75,rv_vl73);
fv rv_v77=f_load(&bn_beta[t5],4,rv_vl73);
fv rv_v78=f_add(rv_v76,rv_v77,rv_vl73);
f_store(&Y[0][0][0][t5],4,rv_v78,rv_vl73);
}
t5+=(int)rv_vl73*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl79=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v80=f_splat((float)(1.0f - 0.1f),rv_vl79);
fv rv_v81=f_load(&bn_running_var[t5],4,rv_vl79);
fv rv_v82=f_mul(rv_v80,rv_v81,rv_vl79);
fv rv_v83=f_splat((float)(0.1f),rv_vl79);
fv rv_v84=f_load(&bn_var[t5],4,rv_vl79);
fv rv_v85=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl79);
fv rv_v86=f_mul(rv_v84,rv_v85,rv_vl79);
fv rv_v87=f_mul(rv_v83,rv_v86,rv_vl79);
fv rv_v88=f_add(rv_v82,rv_v87,rv_vl79);
f_store(&bn_running_var[t5],4,rv_v88,rv_vl79);
}
t5+=(int)rv_vl79*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl89=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v90=f_load(&R[0][0][t7 - 30][t5],256,rv_vl89);
fv rv_v91=f_splat((float)(bn_mean[t5]),rv_vl89);
fv rv_v92=f_sub(rv_v90,rv_v91,rv_vl89);
fv rv_v93=f_splat((float)(bn_invstd[0][t5]),rv_vl89);
fv rv_v94=f_mul(rv_v92,rv_v93,rv_vl89);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v94,rv_vl89);
fv rv_v95=f_splat((float)(bn_gamma[t5]),rv_vl89);
fv rv_v96=f_mul(rv_v95,rv_v94,rv_vl89);
fv rv_v97=f_splat((float)(bn_beta[t5]),rv_vl89);
fv rv_v98=f_add(rv_v96,rv_v97,rv_vl89);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v98,rv_vl89);
}
t7+=(int)rv_vl89*1;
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
size_t rv_vl99=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v100=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl99);
fv rv_v101=f_splat((float)(bn_mean[t5]),rv_vl99);
fv rv_v102=f_sub(rv_v100,rv_v101,rv_vl99);
fv rv_v103=f_splat((float)(bn_invstd[0][t5]),rv_vl99);
fv rv_v104=f_mul(rv_v102,rv_v103,rv_vl99);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v104,rv_vl99);
fv rv_v105=f_splat((float)(bn_gamma[t5]),rv_vl99);
fv rv_v106=f_mul(rv_v105,rv_v104,rv_vl99);
fv rv_v107=f_splat((float)(bn_beta[t5]),rv_vl99);
fv rv_v108=f_add(rv_v106,rv_v107,rv_vl99);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v108,rv_vl99);
}
t9+=(int)rv_vl99*1;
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
size_t rv_vl109=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v110=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl109);
fv rv_v111=f_splat((float)(bn_mean[t5]),rv_vl109);
fv rv_v112=f_sub(rv_v110,rv_v111,rv_vl109);
fv rv_v113=f_splat((float)(bn_invstd[0][t5]),rv_vl109);
fv rv_v114=f_mul(rv_v112,rv_v113,rv_vl109);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v114,rv_vl109);
fv rv_v115=f_splat((float)(bn_gamma[t5]),rv_vl109);
fv rv_v116=f_mul(rv_v115,rv_v114,rv_vl109);
fv rv_v117=f_splat((float)(bn_beta[t5]),rv_vl109);
fv rv_v118=f_add(rv_v116,rv_v117,rv_vl109);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v118,rv_vl109);
}
t9+=(int)rv_vl109*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl119=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v120=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl119);
fv rv_v121=f_splat((float)(bn_mean[t5]),rv_vl119);
fv rv_v122=f_sub(rv_v120,rv_v121,rv_vl119);
fv rv_v123=f_splat((float)(bn_invstd[0][t5]),rv_vl119);
fv rv_v124=f_mul(rv_v122,rv_v123,rv_vl119);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v124,rv_vl119);
fv rv_v125=f_splat((float)(bn_gamma[t5]),rv_vl119);
fv rv_v126=f_mul(rv_v125,rv_v124,rv_vl119);
fv rv_v127=f_splat((float)(bn_beta[t5]),rv_vl119);
fv rv_v128=f_add(rv_v126,rv_v127,rv_vl119);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v128,rv_vl119);
fv rv_v129=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl119);
fv rv_v130=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl119);
mv rv_v131=f_ge(rv_v129,rv_v130,rv_vl119);
fv rv_v132=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl119);
mv rv_v133=f_ge(rv_v129,rv_v132,rv_vl119);
mv rv_v134=m_and(rv_v131,rv_v133,rv_vl119);
fv rv_v135=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl119);
mv rv_v136=f_ge(rv_v129,rv_v135,rv_vl119);
mv rv_v137=m_and(rv_v134,rv_v136,rv_vl119);
iv rv_v138=i_splat((int32_t)(0),rv_vl119);
mv rv_v139=f_ge(rv_v130,rv_v132,rv_vl119);
mv rv_v140=f_ge(rv_v130,rv_v135,rv_vl119);
mv rv_v141=m_and(rv_v139,rv_v140,rv_vl119);
iv rv_v142=i_splat((int32_t)(2),rv_vl119);
mv rv_v143=f_ge(rv_v132,rv_v135,rv_vl119);
iv rv_v144=i_splat((int32_t)(1),rv_vl119);
iv rv_v145=i_splat((int32_t)(3),rv_vl119);
iv rv_v146=i_sel(rv_v145,rv_v144,rv_v143,rv_vl119);
iv rv_v147=i_sel(rv_v146,rv_v142,rv_v141,rv_vl119);
iv rv_v148=i_sel(rv_v147,rv_v138,rv_v137,rv_vl119);
i_store(&PoolIdx[0][t7 - 38][t9 - 38][t5],256,rv_v148,rv_vl119);
fv rv_v149=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl119);
fv rv_v150=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl119);
mv rv_v151=f_ge(rv_v149,rv_v150,rv_vl119);
fv rv_v152=f_sel(rv_v150,rv_v149,rv_v151,rv_vl119);
fv rv_v153=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl119);
fv rv_v154=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl119);
mv rv_v155=f_ge(rv_v153,rv_v154,rv_vl119);
fv rv_v156=f_sel(rv_v154,rv_v153,rv_v155,rv_vl119);
mv rv_v157=f_ge(rv_v152,rv_v156,rv_vl119);
fv rv_v158=f_sel(rv_v156,rv_v152,rv_v157,rv_vl119);
f_store(&P[0][t7 - 38][t9 - 38][t5],256,rv_v158,rv_vl119);
}
t9+=(int)rv_vl119*1;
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
size_t rv_vl159=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v160=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl159);
fv rv_v161=f_splat((float)(bn_mean[t5]),rv_vl159);
fv rv_v162=f_sub(rv_v160,rv_v161,rv_vl159);
fv rv_v163=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl159);
fv rv_v164=f_mul(rv_v162,rv_v163,rv_vl159);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v164,rv_vl159);
fv rv_v165=f_splat((float)(bn_gamma[t5]),rv_vl159);
fv rv_v166=f_mul(rv_v165,rv_v164,rv_vl159);
fv rv_v167=f_splat((float)(bn_beta[t5]),rv_vl159);
fv rv_v168=f_add(rv_v166,rv_v167,rv_vl159);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v168,rv_vl159);
}
t11+=(int)rv_vl159*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl169=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v170=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl169);
fv rv_v171=f_splat((float)(bn_mean[t5]),rv_vl169);
fv rv_v172=f_sub(rv_v170,rv_v171,rv_vl169);
fv rv_v173=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl169);
fv rv_v174=f_mul(rv_v172,rv_v173,rv_vl169);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v174,rv_vl169);
fv rv_v175=f_splat((float)(bn_gamma[t5]),rv_vl169);
fv rv_v176=f_mul(rv_v175,rv_v174,rv_vl169);
fv rv_v177=f_splat((float)(bn_beta[t5]),rv_vl169);
fv rv_v178=f_add(rv_v176,rv_v177,rv_vl169);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v178,rv_vl169);
}
t11+=(int)rv_vl169*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl179=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v180=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl179);
fv rv_v181=f_splat((float)(bn_mean[t5]),rv_vl179);
fv rv_v182=f_sub(rv_v180,rv_v181,rv_vl179);
fv rv_v183=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl179);
fv rv_v184=f_mul(rv_v182,rv_v183,rv_vl179);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v184,rv_vl179);
fv rv_v185=f_splat((float)(bn_gamma[t5]),rv_vl179);
fv rv_v186=f_mul(rv_v185,rv_v184,rv_vl179);
fv rv_v187=f_splat((float)(bn_beta[t5]),rv_vl179);
fv rv_v188=f_add(rv_v186,rv_v187,rv_vl179);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v188,rv_vl179);
fv rv_v189=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl179);
fv rv_v190=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl179);
mv rv_v191=f_ge(rv_v189,rv_v190,rv_vl179);
fv rv_v192=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl179);
mv rv_v193=f_ge(rv_v189,rv_v192,rv_vl179);
mv rv_v194=m_and(rv_v191,rv_v193,rv_vl179);
fv rv_v195=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl179);
mv rv_v196=f_ge(rv_v189,rv_v195,rv_vl179);
mv rv_v197=m_and(rv_v194,rv_v196,rv_vl179);
iv rv_v198=i_splat((int32_t)(0),rv_vl179);
mv rv_v199=f_ge(rv_v190,rv_v192,rv_vl179);
mv rv_v200=f_ge(rv_v190,rv_v195,rv_vl179);
mv rv_v201=m_and(rv_v199,rv_v200,rv_vl179);
iv rv_v202=i_splat((int32_t)(2),rv_vl179);
mv rv_v203=f_ge(rv_v192,rv_v195,rv_vl179);
iv rv_v204=i_splat((int32_t)(1),rv_vl179);
iv rv_v205=i_splat((int32_t)(3),rv_vl179);
iv rv_v206=i_sel(rv_v205,rv_v204,rv_v203,rv_vl179);
iv rv_v207=i_sel(rv_v206,rv_v202,rv_v201,rv_vl179);
iv rv_v208=i_sel(rv_v207,rv_v198,rv_v197,rv_vl179);
i_store(&PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v208,rv_vl179);
fv rv_v209=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl179);
fv rv_v210=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl179);
mv rv_v211=f_ge(rv_v209,rv_v210,rv_vl179);
fv rv_v212=f_sel(rv_v210,rv_v209,rv_v211,rv_vl179);
fv rv_v213=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl179);
fv rv_v214=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl179);
mv rv_v215=f_ge(rv_v213,rv_v214,rv_vl179);
fv rv_v216=f_sel(rv_v214,rv_v213,rv_v215,rv_vl179);
mv rv_v217=f_ge(rv_v212,rv_v216,rv_vl179);
fv rv_v218=f_sel(rv_v216,rv_v212,rv_v217,rv_vl179);
f_store(&P[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v218,rv_vl179);
}
t11+=(int)rv_vl179*1;
}
}
}
}
}
}
}
}
}

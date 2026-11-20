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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = 2 * t4;t7 <= min(2, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region5_vl=8;float vr[32][8];
vr[0][0]=O[0][0][0][t5];
vr[1][0]=O[0][0][0][t5 + 1];
vr[2][0]=O[0][0][0][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region5_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0][t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[4][z]=*(float*)((char*)(&W[0][t7][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0][t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[6][z]=*(float*)((char*)(&W[0][t7][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0][t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[4][z]=*(float*)((char*)(&W[0][t7][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[2][0]+=vr[7][z];
}
O[0][0][0][t5]=vr[0][0];
O[0][0][0][t5 + 1]=vr[1][0];
O[0][0][0][t5 + 2]=vr[2][0];
rv_region5_vl=1;
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][0][t5]=vr[0][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][0][0][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][0][0][t5 + 2]=vr[2][0];
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(2, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region6_vl=8;float vr[32][8];
vr[0][0]=O[0][0][0][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region6_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0][t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][t7][v_origin][t5])+z*(256));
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
}
for(t4 = 1;t4 <= 2;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = 2 * t4;t7 <= min(4, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region7_vl=8;float vr[32][8];
vr[0][0]=O[0][0][0][t5];
vr[1][0]=O[0][0][0][t5 + 1];
vr[2][0]=O[0][0][0][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region7_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][1][t7 - 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][z]=*(float*)((char*)(&W[1][t7 - 2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][1][t7 - 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[6][z]=*(float*)((char*)(&W[1][t7 - 2][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][1][t7 - 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][z]=*(float*)((char*)(&W[1][t7 - 2][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[2][0]+=vr[7][z];
}
O[0][0][0][t5]=vr[0][0];
O[0][0][0][t5 + 1]=vr[1][0];
O[0][0][0][t5 + 2]=vr[2][0];
rv_region7_vl=1;
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][0][t5]=vr[0][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][0][0][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][0][0][t5 + 2]=vr[2][0];
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(4, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region8_vl=8;float vr[32][8];
vr[0][0]=O[0][0][0][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region8_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][1][t7 - 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][t7 - 2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region8_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region8_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][0][0][t5]=vr[0][0];
rv_region8_vl=1;
for(size_t z=0;z<rv_region8_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][0][t5]=vr[0][0];
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl9=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v10=f_splat((float)(0.0f),rv_vl9);
f_store(&bn_sum[t5],4,rv_v10,rv_vl9);
}
t5+=(int)rv_vl9*1;
}
}
for(t4 = 2;t4 <= 3;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region11_vl=8;float vr[32][8];
vr[0][0]=O[0][0][0][t5];
vr[1][0]=O[0][0][0][t5 + 1];
vr[2][0]=O[0][0][0][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region11_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][2][t7 - 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[4][z]=*(float*)((char*)(&W[2][t7 - 4][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][2][t7 - 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[6][z]=*(float*)((char*)(&W[2][t7 - 4][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][2][t7 - 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[4][z]=*(float*)((char*)(&W[2][t7 - 4][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[2][0]+=vr[7][z];
}
O[0][0][0][t5]=vr[0][0];
O[0][0][0][t5 + 1]=vr[1][0];
O[0][0][0][t5 + 2]=vr[2][0];
rv_region11_vl=1;
for(size_t z=0;z<rv_region11_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][0][t5]=vr[0][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][0][0][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][0][0][t5 + 2]=vr[2][0];
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region12_vl=8;float vr[32][8];
vr[0][0]=O[0][0][0][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region12_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][2][t7 - 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region12_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][t7 - 4][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region12_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region12_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][0][0][t5]=vr[0][0];
rv_region12_vl=1;
for(size_t z=0;z<rv_region12_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][0][t5]=vr[0][0];
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl13=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v14=f_load(&R[0][0][0][t5],4,rv_vl13);
fv rv_v15=f_load(&bn_sum[t5],4,rv_vl13);
fv rv_v16=f_add(rv_v15,rv_v14,rv_vl13);
f_store(&bn_sum[t5],4,rv_v16,rv_vl13);
}
t5+=(int)rv_vl13*1;
}
}
for(t4 = 0;t4 <= 7;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 2);t7 += 3){
O[0][0][t7][t5] = bias[t5];
O[0][0][t7][t5 + 1] = bias[t5 + 1];
O[0][0][t7][t5 + 2] = bias[t5 + 2];
O[0][0][t7 + 1][t5] = bias[t5];
O[0][0][t7 + 1][t5 + 1] = bias[t5 + 1];
O[0][0][t7 + 1][t5 + 2] = bias[t5 + 2];
O[0][0][t7 + 2][t5] = bias[t5];
O[0][0][t7 + 2][t5 + 1] = bias[t5 + 1];
O[0][0][t7 + 2][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region17_vl=8;float vr[32][8];
vr[0][0]=O[0][0][t7][t5];
vr[1][0]=O[0][0][t7][t5 + 1];
vr[2][0]=O[0][0][t7][t5 + 2];
vr[3][0]=O[0][0][t7 + 1][t5];
vr[4][0]=O[0][0][t7 + 1][t5 + 1];
vr[5][0]=O[0][0][t7 + 1][t5 + 2];
vr[6][0]=O[0][0][t7 + 2][t5];
vr[7][0]=O[0][0][t7 + 2][t5 + 1];
vr[8][0]=O[0][0][t7 + 2][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[8][0]+=vr[13][z];
}
O[0][0][t7][t5]=vr[0][0];
O[0][0][t7][t5 + 1]=vr[1][0];
O[0][0][t7][t5 + 2]=vr[2][0];
O[0][0][t7 + 1][t5]=vr[3][0];
O[0][0][t7 + 1][t5 + 1]=vr[4][0];
O[0][0][t7 + 1][t5 + 2]=vr[5][0];
O[0][0][t7 + 2][t5]=vr[6][0];
O[0][0][t7 + 2][t5 + 1]=vr[7][0];
O[0][0][t7 + 2][t5 + 2]=vr[8][0];
rv_region17_vl=1;
for(size_t z=0;z<rv_region17_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][t7][t5]=vr[0][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][0][t7][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][0][t7][t5 + 2]=vr[2][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[0][0][t7 + 1][t5]=vr[3][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[0][0][t7 + 1][t5 + 1]=vr[4][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[0][0][t7 + 1][t5 + 2]=vr[5][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[0][0][t7 + 2][t5]=vr[6][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[0][0][t7 + 2][t5 + 1]=vr[7][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[0][0][t7 + 2][t5 + 2]=vr[8][0];
}
bn_sum[t5] += R[0][0][t7][t5];
bn_sum[t5 + 1] += R[0][0][t7][t5 + 1];
bn_sum[t5 + 2] += R[0][0][t7][t5 + 2];
bn_sum[t5] += R[0][0][t7 + 1][t5];
bn_sum[t5 + 1] += R[0][0][t7 + 1][t5 + 1];
bn_sum[t5 + 2] += R[0][0][t7 + 1][t5 + 2];
bn_sum[t5] += R[0][0][t7 + 2][t5];
bn_sum[t5 + 1] += R[0][0][t7 + 2][t5 + 1];
bn_sum[t5 + 2] += R[0][0][t7 + 2][t5 + 2];
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5] = bias[t5];
O[0][0][t7][t5 + 1] = bias[t5 + 1];
O[0][0][t7][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region18_vl=8;float vr[32][8];
vr[0][0]=O[0][0][t7][t5];
vr[1][0]=O[0][0][t7][t5 + 1];
vr[2][0]=O[0][0][t7][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[2][0]+=vr[7][z];
}
O[0][0][t7][t5]=vr[0][0];
O[0][0][t7][t5 + 1]=vr[1][0];
O[0][0][t7][t5 + 2]=vr[2][0];
rv_region18_vl=1;
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][t7][t5]=vr[0][0];
for(size_t z=0;z<rv_region18_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][0][t7][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region18_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][0][t7][t5 + 2]=vr[2][0];
}
bn_sum[t5] += R[0][0][t7][t5];
bn_sum[t5 + 1] += R[0][0][t7][t5 + 1];
bn_sum[t5 + 2] += R[0][0][t7][t5 + 2];
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 2);t7 += 3){
O[0][0][t7][t5] = bias[t5];
O[0][0][t7 + 1][t5] = bias[t5];
O[0][0][t7 + 2][t5] = bias[t5];
{
long v_origin;
size_t rv_region19_vl=8;float vr[32][8];
vr[0][0]=O[0][0][t7][t5];
vr[1][0]=O[0][0][t7 + 1][t5];
vr[2][0]=O[0][0][t7 + 2][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[2][0]+=vr[7][z];
}
O[0][0][t7][t5]=vr[0][0];
O[0][0][t7 + 1][t5]=vr[1][0];
O[0][0][t7 + 2][t5]=vr[2][0];
rv_region19_vl=1;
for(size_t z=0;z<rv_region19_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][t7][t5]=vr[0][0];
for(size_t z=0;z<rv_region19_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][0][t7 + 1][t5]=vr[1][0];
for(size_t z=0;z<rv_region19_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][0][t7 + 2][t5]=vr[2][0];
}
bn_sum[t5] += R[0][0][t7][t5];
bn_sum[t5] += R[0][0][t7 + 1][t5];
bn_sum[t5] += R[0][0][t7 + 2][t5];
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5] = bias[t5];
{
long v_origin;
size_t rv_region20_vl=8;float vr[32][8];
vr[0][0]=O[0][0][t7][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][0][t7][t5]=vr[0][0];
rv_region20_vl=1;
for(size_t z=0;z<rv_region20_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][t7][t5]=vr[0][0];
}
bn_sum[t5] += R[0][0][t7][t5];
}
}
}
}
}
for(t4 = 0;t4 <= 7;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 2);t7 += 3){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7][t9][t5 + 2] = bias[t5 + 2];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9][t5 + 2] = bias[t5 + 2];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9][t5 + 2] = bias[t5 + 2];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7][t9 + 1][t5 + 1] = bias[t5 + 1];
O[0][t7][t9 + 1][t5 + 2] = bias[t5 + 2];
O[0][t7 + 1][t9 + 1][t5] = bias[t5];
O[0][t7 + 1][t9 + 1][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9 + 1][t5 + 2] = bias[t5 + 2];
O[0][t7 + 2][t9 + 1][t5] = bias[t5];
O[0][t7 + 2][t9 + 1][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9 + 1][t5 + 2] = bias[t5 + 2];
O[0][t7][t9 + 2][t5] = bias[t5];
O[0][t7][t9 + 2][t5 + 1] = bias[t5 + 1];
O[0][t7][t9 + 2][t5 + 2] = bias[t5 + 2];
O[0][t7 + 1][t9 + 2][t5] = bias[t5];
O[0][t7 + 1][t9 + 2][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9 + 2][t5 + 2] = bias[t5 + 2];
O[0][t7 + 2][t9 + 2][t5] = bias[t5];
O[0][t7 + 2][t9 + 2][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9 + 2][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region21_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7][t9][t5 + 1];
vr[2][0]=O[0][t7][t9][t5 + 2];
vr[3][0]=O[0][t7 + 1][t9][t5];
vr[4][0]=O[0][t7 + 1][t9][t5 + 1];
vr[5][0]=O[0][t7 + 1][t9][t5 + 2];
vr[6][0]=O[0][t7 + 2][t9][t5];
vr[7][0]=O[0][t7 + 2][t9][t5 + 1];
vr[8][0]=O[0][t7 + 2][t9][t5 + 2];
vr[9][0]=O[0][t7][t9 + 1][t5];
vr[10][0]=O[0][t7][t9 + 1][t5 + 1];
vr[11][0]=O[0][t7][t9 + 1][t5 + 2];
vr[12][0]=O[0][t7 + 1][t9 + 1][t5];
vr[13][0]=O[0][t7 + 1][t9 + 1][t5 + 1];
vr[14][0]=O[0][t7 + 1][t9 + 1][t5 + 2];
vr[15][0]=O[0][t7 + 2][t9 + 1][t5];
vr[16][0]=O[0][t7 + 2][t9 + 1][t5 + 1];
vr[17][0]=O[0][t7 + 2][t9 + 1][t5 + 2];
vr[18][0]=O[0][t7][t9 + 2][t5];
vr[19][0]=O[0][t7][t9 + 2][t5 + 1];
vr[20][0]=O[0][t7][t9 + 2][t5 + 2];
vr[21][0]=O[0][t7 + 1][t9 + 2][t5];
vr[22][0]=O[0][t7 + 1][t9 + 2][t5 + 1];
vr[23][0]=O[0][t7 + 1][t9 + 2][t5 + 2];
vr[24][0]=O[0][t7 + 2][t9 + 2][t5];
vr[25][0]=O[0][t7 + 2][t9 + 2][t5 + 1];
vr[26][0]=O[0][t7 + 2][t9 + 2][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[27][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[26][0]+=vr[31][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7][t9][t5 + 1]=vr[1][0];
O[0][t7][t9][t5 + 2]=vr[2][0];
O[0][t7 + 1][t9][t5]=vr[3][0];
O[0][t7 + 1][t9][t5 + 1]=vr[4][0];
O[0][t7 + 1][t9][t5 + 2]=vr[5][0];
O[0][t7 + 2][t9][t5]=vr[6][0];
O[0][t7 + 2][t9][t5 + 1]=vr[7][0];
O[0][t7 + 2][t9][t5 + 2]=vr[8][0];
O[0][t7][t9 + 1][t5]=vr[9][0];
O[0][t7][t9 + 1][t5 + 1]=vr[10][0];
O[0][t7][t9 + 1][t5 + 2]=vr[11][0];
O[0][t7 + 1][t9 + 1][t5]=vr[12][0];
O[0][t7 + 1][t9 + 1][t5 + 1]=vr[13][0];
O[0][t7 + 1][t9 + 1][t5 + 2]=vr[14][0];
O[0][t7 + 2][t9 + 1][t5]=vr[15][0];
O[0][t7 + 2][t9 + 1][t5 + 1]=vr[16][0];
O[0][t7 + 2][t9 + 1][t5 + 2]=vr[17][0];
O[0][t7][t9 + 2][t5]=vr[18][0];
O[0][t7][t9 + 2][t5 + 1]=vr[19][0];
O[0][t7][t9 + 2][t5 + 2]=vr[20][0];
O[0][t7 + 1][t9 + 2][t5]=vr[21][0];
O[0][t7 + 1][t9 + 2][t5 + 1]=vr[22][0];
O[0][t7 + 1][t9 + 2][t5 + 2]=vr[23][0];
O[0][t7 + 2][t9 + 2][t5]=vr[24][0];
O[0][t7 + 2][t9 + 2][t5 + 1]=vr[25][0];
O[0][t7 + 2][t9 + 2][t5 + 2]=vr[26][0];
rv_region21_vl=1;
for(size_t z=0;z<rv_region21_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7][t9][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7][t9][t5 + 2]=vr[2][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[0][t7 + 1][t9][t5]=vr[3][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[0][t7 + 1][t9][t5 + 1]=vr[4][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[0][t7 + 1][t9][t5 + 2]=vr[5][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[0][t7 + 2][t9][t5]=vr[6][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[0][t7 + 2][t9][t5 + 1]=vr[7][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[0][t7 + 2][t9][t5 + 2]=vr[8][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[0][t7][t9 + 1][t5]=vr[9][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[0][t7][t9 + 1][t5 + 1]=vr[10][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[0][t7][t9 + 1][t5 + 2]=vr[11][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
R[0][t7 + 1][t9 + 1][t5]=vr[12][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
R[0][t7 + 1][t9 + 1][t5 + 1]=vr[13][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[14][z]=vr[14][z]>0.0f?vr[14][z]:0.0f;
R[0][t7 + 1][t9 + 1][t5 + 2]=vr[14][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[15][z]=vr[15][z]>0.0f?vr[15][z]:0.0f;
R[0][t7 + 2][t9 + 1][t5]=vr[15][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[16][z]>0.0f?vr[16][z]:0.0f;
R[0][t7 + 2][t9 + 1][t5 + 1]=vr[16][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[17][z]=vr[17][z]>0.0f?vr[17][z]:0.0f;
R[0][t7 + 2][t9 + 1][t5 + 2]=vr[17][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[18][z]=vr[18][z]>0.0f?vr[18][z]:0.0f;
R[0][t7][t9 + 2][t5]=vr[18][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[19][z]=vr[19][z]>0.0f?vr[19][z]:0.0f;
R[0][t7][t9 + 2][t5 + 1]=vr[19][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[20][z]=vr[20][z]>0.0f?vr[20][z]:0.0f;
R[0][t7][t9 + 2][t5 + 2]=vr[20][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[21][z]=vr[21][z]>0.0f?vr[21][z]:0.0f;
R[0][t7 + 1][t9 + 2][t5]=vr[21][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[22][z]=vr[22][z]>0.0f?vr[22][z]:0.0f;
R[0][t7 + 1][t9 + 2][t5 + 1]=vr[22][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[23][z]=vr[23][z]>0.0f?vr[23][z]:0.0f;
R[0][t7 + 1][t9 + 2][t5 + 2]=vr[23][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[24][z]=vr[24][z]>0.0f?vr[24][z]:0.0f;
R[0][t7 + 2][t9 + 2][t5]=vr[24][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[25][z]=vr[25][z]>0.0f?vr[25][z]:0.0f;
R[0][t7 + 2][t9 + 2][t5 + 1]=vr[25][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[26][z]=vr[26][z]>0.0f?vr[26][z]:0.0f;
R[0][t7 + 2][t9 + 2][t5 + 2]=vr[26][0];
}
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7][t9][t5 + 2] = bias[t5 + 2];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9][t5 + 2] = bias[t5 + 2];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region22_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7][t9][t5 + 1];
vr[2][0]=O[0][t7][t9][t5 + 2];
vr[3][0]=O[0][t7 + 1][t9][t5];
vr[4][0]=O[0][t7 + 1][t9][t5 + 1];
vr[5][0]=O[0][t7 + 1][t9][t5 + 2];
vr[6][0]=O[0][t7 + 2][t9][t5];
vr[7][0]=O[0][t7 + 2][t9][t5 + 1];
vr[8][0]=O[0][t7 + 2][t9][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][0]+=vr[13][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7][t9][t5 + 1]=vr[1][0];
O[0][t7][t9][t5 + 2]=vr[2][0];
O[0][t7 + 1][t9][t5]=vr[3][0];
O[0][t7 + 1][t9][t5 + 1]=vr[4][0];
O[0][t7 + 1][t9][t5 + 2]=vr[5][0];
O[0][t7 + 2][t9][t5]=vr[6][0];
O[0][t7 + 2][t9][t5 + 1]=vr[7][0];
O[0][t7 + 2][t9][t5 + 2]=vr[8][0];
rv_region22_vl=1;
for(size_t z=0;z<rv_region22_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7][t9][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7][t9][t5 + 2]=vr[2][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[0][t7 + 1][t9][t5]=vr[3][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[0][t7 + 1][t9][t5 + 1]=vr[4][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[0][t7 + 1][t9][t5 + 2]=vr[5][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[0][t7 + 2][t9][t5]=vr[6][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[0][t7 + 2][t9][t5 + 1]=vr[7][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[0][t7 + 2][t9][t5 + 2]=vr[8][0];
}
}
{
t9 = 0;
while(t9<=(15 - 2)){
size_t rv_vl23=f_vl((size_t)(((15 - 2)-t9)/3+1));
{
fv rv_v24=f_load(&R[0][t7][t9][t5],768,rv_vl23);
bn_sum[t5]=f_red(rv_v24,bn_sum[t5],rv_vl23);
fv rv_v25=f_load(&R[0][t7][t9][t5 + 1],768,rv_vl23);
bn_sum[t5 + 1]=f_red(rv_v25,bn_sum[t5 + 1],rv_vl23);
fv rv_v26=f_load(&R[0][t7][t9][t5 + 2],768,rv_vl23);
bn_sum[t5 + 2]=f_red(rv_v26,bn_sum[t5 + 2],rv_vl23);
fv rv_v27=f_load(&R[0][t7][t9 + 1][t5],768,rv_vl23);
bn_sum[t5]=f_red(rv_v27,bn_sum[t5],rv_vl23);
fv rv_v28=f_load(&R[0][t7][t9 + 1][t5 + 1],768,rv_vl23);
bn_sum[t5 + 1]=f_red(rv_v28,bn_sum[t5 + 1],rv_vl23);
fv rv_v29=f_load(&R[0][t7][t9 + 1][t5 + 2],768,rv_vl23);
bn_sum[t5 + 2]=f_red(rv_v29,bn_sum[t5 + 2],rv_vl23);
fv rv_v30=f_load(&R[0][t7][t9 + 2][t5],768,rv_vl23);
bn_sum[t5]=f_red(rv_v30,bn_sum[t5],rv_vl23);
fv rv_v31=f_load(&R[0][t7][t9 + 2][t5 + 1],768,rv_vl23);
bn_sum[t5 + 1]=f_red(rv_v31,bn_sum[t5 + 1],rv_vl23);
fv rv_v32=f_load(&R[0][t7][t9 + 2][t5 + 2],768,rv_vl23);
bn_sum[t5 + 2]=f_red(rv_v32,bn_sum[t5 + 2],rv_vl23);
}
t9+=(int)rv_vl23*3;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl33=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v34=f_load(&R[0][t7][t9][t5],256,rv_vl33);
bn_sum[t5]=f_red(rv_v34,bn_sum[t5],rv_vl33);
fv rv_v35=f_load(&R[0][t7][t9][t5 + 1],256,rv_vl33);
bn_sum[t5 + 1]=f_red(rv_v35,bn_sum[t5 + 1],rv_vl33);
fv rv_v36=f_load(&R[0][t7][t9][t5 + 2],256,rv_vl33);
bn_sum[t5 + 2]=f_red(rv_v36,bn_sum[t5 + 2],rv_vl33);
}
t9+=(int)rv_vl33*1;
}
}
{
t9 = 0;
while(t9<=(15 - 2)){
size_t rv_vl37=f_vl((size_t)(((15 - 2)-t9)/3+1));
{
fv rv_v38=f_load(&R[0][t7 + 1][t9][t5],768,rv_vl37);
bn_sum[t5]=f_red(rv_v38,bn_sum[t5],rv_vl37);
fv rv_v39=f_load(&R[0][t7 + 1][t9][t5 + 1],768,rv_vl37);
bn_sum[t5 + 1]=f_red(rv_v39,bn_sum[t5 + 1],rv_vl37);
fv rv_v40=f_load(&R[0][t7 + 1][t9][t5 + 2],768,rv_vl37);
bn_sum[t5 + 2]=f_red(rv_v40,bn_sum[t5 + 2],rv_vl37);
fv rv_v41=f_load(&R[0][t7 + 1][t9 + 1][t5],768,rv_vl37);
bn_sum[t5]=f_red(rv_v41,bn_sum[t5],rv_vl37);
fv rv_v42=f_load(&R[0][t7 + 1][t9 + 1][t5 + 1],768,rv_vl37);
bn_sum[t5 + 1]=f_red(rv_v42,bn_sum[t5 + 1],rv_vl37);
fv rv_v43=f_load(&R[0][t7 + 1][t9 + 1][t5 + 2],768,rv_vl37);
bn_sum[t5 + 2]=f_red(rv_v43,bn_sum[t5 + 2],rv_vl37);
fv rv_v44=f_load(&R[0][t7 + 1][t9 + 2][t5],768,rv_vl37);
bn_sum[t5]=f_red(rv_v44,bn_sum[t5],rv_vl37);
fv rv_v45=f_load(&R[0][t7 + 1][t9 + 2][t5 + 1],768,rv_vl37);
bn_sum[t5 + 1]=f_red(rv_v45,bn_sum[t5 + 1],rv_vl37);
fv rv_v46=f_load(&R[0][t7 + 1][t9 + 2][t5 + 2],768,rv_vl37);
bn_sum[t5 + 2]=f_red(rv_v46,bn_sum[t5 + 2],rv_vl37);
}
t9+=(int)rv_vl37*3;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl47=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v48=f_load(&R[0][t7 + 1][t9][t5],256,rv_vl47);
bn_sum[t5]=f_red(rv_v48,bn_sum[t5],rv_vl47);
fv rv_v49=f_load(&R[0][t7 + 1][t9][t5 + 1],256,rv_vl47);
bn_sum[t5 + 1]=f_red(rv_v49,bn_sum[t5 + 1],rv_vl47);
fv rv_v50=f_load(&R[0][t7 + 1][t9][t5 + 2],256,rv_vl47);
bn_sum[t5 + 2]=f_red(rv_v50,bn_sum[t5 + 2],rv_vl47);
}
t9+=(int)rv_vl47*1;
}
}
{
t9 = 0;
while(t9<=(15 - 2)){
size_t rv_vl51=f_vl((size_t)(((15 - 2)-t9)/3+1));
{
fv rv_v52=f_load(&R[0][t7 + 2][t9][t5],768,rv_vl51);
bn_sum[t5]=f_red(rv_v52,bn_sum[t5],rv_vl51);
fv rv_v53=f_load(&R[0][t7 + 2][t9][t5 + 1],768,rv_vl51);
bn_sum[t5 + 1]=f_red(rv_v53,bn_sum[t5 + 1],rv_vl51);
fv rv_v54=f_load(&R[0][t7 + 2][t9][t5 + 2],768,rv_vl51);
bn_sum[t5 + 2]=f_red(rv_v54,bn_sum[t5 + 2],rv_vl51);
fv rv_v55=f_load(&R[0][t7 + 2][t9 + 1][t5],768,rv_vl51);
bn_sum[t5]=f_red(rv_v55,bn_sum[t5],rv_vl51);
fv rv_v56=f_load(&R[0][t7 + 2][t9 + 1][t5 + 1],768,rv_vl51);
bn_sum[t5 + 1]=f_red(rv_v56,bn_sum[t5 + 1],rv_vl51);
fv rv_v57=f_load(&R[0][t7 + 2][t9 + 1][t5 + 2],768,rv_vl51);
bn_sum[t5 + 2]=f_red(rv_v57,bn_sum[t5 + 2],rv_vl51);
fv rv_v58=f_load(&R[0][t7 + 2][t9 + 2][t5],768,rv_vl51);
bn_sum[t5]=f_red(rv_v58,bn_sum[t5],rv_vl51);
fv rv_v59=f_load(&R[0][t7 + 2][t9 + 2][t5 + 1],768,rv_vl51);
bn_sum[t5 + 1]=f_red(rv_v59,bn_sum[t5 + 1],rv_vl51);
fv rv_v60=f_load(&R[0][t7 + 2][t9 + 2][t5 + 2],768,rv_vl51);
bn_sum[t5 + 2]=f_red(rv_v60,bn_sum[t5 + 2],rv_vl51);
}
t9+=(int)rv_vl51*3;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl61=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v62=f_load(&R[0][t7 + 2][t9][t5],256,rv_vl61);
bn_sum[t5]=f_red(rv_v62,bn_sum[t5],rv_vl61);
fv rv_v63=f_load(&R[0][t7 + 2][t9][t5 + 1],256,rv_vl61);
bn_sum[t5 + 1]=f_red(rv_v63,bn_sum[t5 + 1],rv_vl61);
fv rv_v64=f_load(&R[0][t7 + 2][t9][t5 + 2],256,rv_vl61);
bn_sum[t5 + 2]=f_red(rv_v64,bn_sum[t5 + 2],rv_vl61);
}
t9+=(int)rv_vl61*1;
}
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7][t9][t5 + 2] = bias[t5 + 2];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7][t9 + 1][t5 + 1] = bias[t5 + 1];
O[0][t7][t9 + 1][t5 + 2] = bias[t5 + 2];
O[0][t7][t9 + 2][t5] = bias[t5];
O[0][t7][t9 + 2][t5 + 1] = bias[t5 + 1];
O[0][t7][t9 + 2][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region65_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7][t9][t5 + 1];
vr[2][0]=O[0][t7][t9][t5 + 2];
vr[3][0]=O[0][t7][t9 + 1][t5];
vr[4][0]=O[0][t7][t9 + 1][t5 + 1];
vr[5][0]=O[0][t7][t9 + 1][t5 + 2];
vr[6][0]=O[0][t7][t9 + 2][t5];
vr[7][0]=O[0][t7][t9 + 2][t5 + 1];
vr[8][0]=O[0][t7][t9 + 2][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region65_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region65_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region65_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region65_vl;z++) vr[8][0]+=vr[13][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7][t9][t5 + 1]=vr[1][0];
O[0][t7][t9][t5 + 2]=vr[2][0];
O[0][t7][t9 + 1][t5]=vr[3][0];
O[0][t7][t9 + 1][t5 + 1]=vr[4][0];
O[0][t7][t9 + 1][t5 + 2]=vr[5][0];
O[0][t7][t9 + 2][t5]=vr[6][0];
O[0][t7][t9 + 2][t5 + 1]=vr[7][0];
O[0][t7][t9 + 2][t5 + 2]=vr[8][0];
rv_region65_vl=1;
for(size_t z=0;z<rv_region65_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region65_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7][t9][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region65_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7][t9][t5 + 2]=vr[2][0];
for(size_t z=0;z<rv_region65_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[0][t7][t9 + 1][t5]=vr[3][0];
for(size_t z=0;z<rv_region65_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[0][t7][t9 + 1][t5 + 1]=vr[4][0];
for(size_t z=0;z<rv_region65_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[0][t7][t9 + 1][t5 + 2]=vr[5][0];
for(size_t z=0;z<rv_region65_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[0][t7][t9 + 2][t5]=vr[6][0];
for(size_t z=0;z<rv_region65_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[0][t7][t9 + 2][t5 + 1]=vr[7][0];
for(size_t z=0;z<rv_region65_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[0][t7][t9 + 2][t5 + 2]=vr[8][0];
}
bn_sum[t5] += R[0][t7][t9][t5];
bn_sum[t5 + 1] += R[0][t7][t9][t5 + 1];
bn_sum[t5 + 2] += R[0][t7][t9][t5 + 2];
bn_sum[t5] += R[0][t7][t9 + 1][t5];
bn_sum[t5 + 1] += R[0][t7][t9 + 1][t5 + 1];
bn_sum[t5 + 2] += R[0][t7][t9 + 1][t5 + 2];
bn_sum[t5] += R[0][t7][t9 + 2][t5];
bn_sum[t5 + 1] += R[0][t7][t9 + 2][t5 + 1];
bn_sum[t5 + 2] += R[0][t7][t9 + 2][t5 + 2];
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7][t9][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region66_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7][t9][t5 + 1];
vr[2][0]=O[0][t7][t9][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[2][0]+=vr[7][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7][t9][t5 + 1]=vr[1][0];
O[0][t7][t9][t5 + 2]=vr[2][0];
rv_region66_vl=1;
for(size_t z=0;z<rv_region66_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region66_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7][t9][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region66_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7][t9][t5 + 2]=vr[2][0];
}
bn_sum[t5] += R[0][t7][t9][t5];
bn_sum[t5 + 1] += R[0][t7][t9][t5 + 1];
bn_sum[t5 + 2] += R[0][t7][t9][t5 + 2];
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 2);t7 += 3){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
O[0][t7][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7 + 1][t9 + 1][t5] = bias[t5];
O[0][t7 + 2][t9 + 1][t5] = bias[t5];
O[0][t7][t9 + 2][t5] = bias[t5];
O[0][t7 + 1][t9 + 2][t5] = bias[t5];
O[0][t7 + 2][t9 + 2][t5] = bias[t5];
{
long v_origin;
size_t rv_region67_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7 + 1][t9][t5];
vr[2][0]=O[0][t7 + 2][t9][t5];
vr[3][0]=O[0][t7][t9 + 1][t5];
vr[4][0]=O[0][t7 + 1][t9 + 1][t5];
vr[5][0]=O[0][t7 + 2][t9 + 1][t5];
vr[6][0]=O[0][t7][t9 + 2][t5];
vr[7][0]=O[0][t7 + 1][t9 + 2][t5];
vr[8][0]=O[0][t7 + 2][t9 + 2][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[11][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[9][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region67_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[8][0]+=vr[13][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7 + 1][t9][t5]=vr[1][0];
O[0][t7 + 2][t9][t5]=vr[2][0];
O[0][t7][t9 + 1][t5]=vr[3][0];
O[0][t7 + 1][t9 + 1][t5]=vr[4][0];
O[0][t7 + 2][t9 + 1][t5]=vr[5][0];
O[0][t7][t9 + 2][t5]=vr[6][0];
O[0][t7 + 1][t9 + 2][t5]=vr[7][0];
O[0][t7 + 2][t9 + 2][t5]=vr[8][0];
rv_region67_vl=1;
for(size_t z=0;z<rv_region67_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region67_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7 + 1][t9][t5]=vr[1][0];
for(size_t z=0;z<rv_region67_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7 + 2][t9][t5]=vr[2][0];
for(size_t z=0;z<rv_region67_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[0][t7][t9 + 1][t5]=vr[3][0];
for(size_t z=0;z<rv_region67_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[0][t7 + 1][t9 + 1][t5]=vr[4][0];
for(size_t z=0;z<rv_region67_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[0][t7 + 2][t9 + 1][t5]=vr[5][0];
for(size_t z=0;z<rv_region67_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[0][t7][t9 + 2][t5]=vr[6][0];
for(size_t z=0;z<rv_region67_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[0][t7 + 1][t9 + 2][t5]=vr[7][0];
for(size_t z=0;z<rv_region67_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[0][t7 + 2][t9 + 2][t5]=vr[8][0];
}
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5] = bias[t5];
{
long v_origin;
size_t rv_region68_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7 + 1][t9][t5];
vr[2][0]=O[0][t7 + 2][t9][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[7][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7 + 1][t9][t5]=vr[1][0];
O[0][t7 + 2][t9][t5]=vr[2][0];
rv_region68_vl=1;
for(size_t z=0;z<rv_region68_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7 + 1][t9][t5]=vr[1][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7 + 2][t9][t5]=vr[2][0];
}
}
{
{
t9 = 0;
while(t9<=(15 - 2)){
size_t rv_vl69=f_vl((size_t)(((15 - 2)-t9)/3+1));
{
fv rv_v70=f_load(&R[0][t7][t9][t5],768,rv_vl69);
bn_sum[t5]=f_red(rv_v70,bn_sum[t5],rv_vl69);
fv rv_v71=f_load(&R[0][t7][t9 + 1][t5],768,rv_vl69);
bn_sum[t5]=f_red(rv_v71,bn_sum[t5],rv_vl69);
fv rv_v72=f_load(&R[0][t7][t9 + 2][t5],768,rv_vl69);
bn_sum[t5]=f_red(rv_v72,bn_sum[t5],rv_vl69);
}
t9+=(int)rv_vl69*3;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl73=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v74=f_load(&R[0][t7][t9][t5],256,rv_vl73);
bn_sum[t5]=f_red(rv_v74,bn_sum[t5],rv_vl73);
}
t9+=(int)rv_vl73*1;
}
}
}
{
{
t9 = 0;
while(t9<=(15 - 2)){
size_t rv_vl75=f_vl((size_t)(((15 - 2)-t9)/3+1));
{
fv rv_v76=f_load(&R[0][t7 + 1][t9][t5],768,rv_vl75);
bn_sum[t5]=f_red(rv_v76,bn_sum[t5],rv_vl75);
fv rv_v77=f_load(&R[0][t7 + 1][t9 + 1][t5],768,rv_vl75);
bn_sum[t5]=f_red(rv_v77,bn_sum[t5],rv_vl75);
fv rv_v78=f_load(&R[0][t7 + 1][t9 + 2][t5],768,rv_vl75);
bn_sum[t5]=f_red(rv_v78,bn_sum[t5],rv_vl75);
}
t9+=(int)rv_vl75*3;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl79=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v80=f_load(&R[0][t7 + 1][t9][t5],256,rv_vl79);
bn_sum[t5]=f_red(rv_v80,bn_sum[t5],rv_vl79);
}
t9+=(int)rv_vl79*1;
}
}
}
{
{
t9 = 0;
while(t9<=(15 - 2)){
size_t rv_vl81=f_vl((size_t)(((15 - 2)-t9)/3+1));
{
fv rv_v82=f_load(&R[0][t7 + 2][t9][t5],768,rv_vl81);
bn_sum[t5]=f_red(rv_v82,bn_sum[t5],rv_vl81);
fv rv_v83=f_load(&R[0][t7 + 2][t9 + 1][t5],768,rv_vl81);
bn_sum[t5]=f_red(rv_v83,bn_sum[t5],rv_vl81);
fv rv_v84=f_load(&R[0][t7 + 2][t9 + 2][t5],768,rv_vl81);
bn_sum[t5]=f_red(rv_v84,bn_sum[t5],rv_vl81);
}
t9+=(int)rv_vl81*3;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl85=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v86=f_load(&R[0][t7 + 2][t9][t5],256,rv_vl85);
bn_sum[t5]=f_red(rv_v86,bn_sum[t5],rv_vl85);
}
t9+=(int)rv_vl85*1;
}
}
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7][t9 + 2][t5] = bias[t5];
{
long v_origin;
size_t rv_region87_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7][t9 + 1][t5];
vr[2][0]=O[0][t7][t9 + 2][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region87_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region87_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region87_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region87_vl;z++) vr[2][0]+=vr[7][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7][t9 + 1][t5]=vr[1][0];
O[0][t7][t9 + 2][t5]=vr[2][0];
rv_region87_vl=1;
for(size_t z=0;z<rv_region87_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region87_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7][t9 + 1][t5]=vr[1][0];
for(size_t z=0;z<rv_region87_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7][t9 + 2][t5]=vr[2][0];
}
bn_sum[t5] += R[0][t7][t9][t5];
bn_sum[t5] += R[0][t7][t9 + 1][t5];
bn_sum[t5] += R[0][t7][t9 + 2][t5];
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
{
long v_origin;
size_t rv_region88_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region88_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region88_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region88_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region88_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region88_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region88_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region88_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region88_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region88_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region88_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region88_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region88_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region88_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region88_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region88_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region88_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region88_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region88_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region88_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region88_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][t7][t9][t5]=vr[0][0];
rv_region88_vl=1;
for(size_t z=0;z<rv_region88_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
}
bn_sum[t5] += R[0][t7][t9][t5];
}
}
}
}
}
}
}
for(t4 = 0;t4 <= 15;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(t11 = 0;t11 <= (15 - 2);t11 += 3){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11][t5 + 2] = bias[t5 + 2];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 1][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7][t9 + 1][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11 + 1][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 2][t11 + 1][t5] = bias[t5];
O[t7][t9 + 2][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11 + 1][t5 + 2] = bias[t5 + 2];
O[t7][t9][t11 + 2][t5] = bias[t5];
O[t7][t9][t11 + 2][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 2][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 1][t11 + 2][t5] = bias[t5];
O[t7][t9 + 1][t11 + 2][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11 + 2][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 2][t11 + 2][t5] = bias[t5];
O[t7][t9 + 2][t11 + 2][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11 + 2][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region89_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11][t5 + 1];
vr[2][0]=O[t7][t9][t11][t5 + 2];
vr[3][0]=O[t7][t9 + 1][t11][t5];
vr[4][0]=O[t7][t9 + 1][t11][t5 + 1];
vr[5][0]=O[t7][t9 + 1][t11][t5 + 2];
vr[6][0]=O[t7][t9 + 2][t11][t5];
vr[7][0]=O[t7][t9 + 2][t11][t5 + 1];
vr[8][0]=O[t7][t9 + 2][t11][t5 + 2];
vr[9][0]=O[t7][t9][t11 + 1][t5];
vr[10][0]=O[t7][t9][t11 + 1][t5 + 1];
vr[11][0]=O[t7][t9][t11 + 1][t5 + 2];
vr[12][0]=O[t7][t9 + 1][t11 + 1][t5];
vr[13][0]=O[t7][t9 + 1][t11 + 1][t5 + 1];
vr[14][0]=O[t7][t9 + 1][t11 + 1][t5 + 2];
vr[15][0]=O[t7][t9 + 2][t11 + 1][t5];
vr[16][0]=O[t7][t9 + 2][t11 + 1][t5 + 1];
vr[17][0]=O[t7][t9 + 2][t11 + 1][t5 + 2];
vr[18][0]=O[t7][t9][t11 + 2][t5];
vr[19][0]=O[t7][t9][t11 + 2][t5 + 1];
vr[20][0]=O[t7][t9][t11 + 2][t5 + 2];
vr[21][0]=O[t7][t9 + 1][t11 + 2][t5];
vr[22][0]=O[t7][t9 + 1][t11 + 2][t5 + 1];
vr[23][0]=O[t7][t9 + 1][t11 + 2][t5 + 2];
vr[24][0]=O[t7][t9 + 2][t11 + 2][t5];
vr[25][0]=O[t7][t9 + 2][t11 + 2][t5 + 1];
vr[26][0]=O[t7][t9 + 2][t11 + 2][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[26][0]+=vr[31][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[29][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[30][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[29][z]*vr[30][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[27][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region89_vl;z++) vr[28][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region89_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region89_vl;z++)vr[31][z]=vr[27][z]*vr[28][z];
for(size_t z=0;z<rv_region89_vl;z++) vr[26][0]+=vr[31][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11][t5 + 1]=vr[1][0];
O[t7][t9][t11][t5 + 2]=vr[2][0];
O[t7][t9 + 1][t11][t5]=vr[3][0];
O[t7][t9 + 1][t11][t5 + 1]=vr[4][0];
O[t7][t9 + 1][t11][t5 + 2]=vr[5][0];
O[t7][t9 + 2][t11][t5]=vr[6][0];
O[t7][t9 + 2][t11][t5 + 1]=vr[7][0];
O[t7][t9 + 2][t11][t5 + 2]=vr[8][0];
O[t7][t9][t11 + 1][t5]=vr[9][0];
O[t7][t9][t11 + 1][t5 + 1]=vr[10][0];
O[t7][t9][t11 + 1][t5 + 2]=vr[11][0];
O[t7][t9 + 1][t11 + 1][t5]=vr[12][0];
O[t7][t9 + 1][t11 + 1][t5 + 1]=vr[13][0];
O[t7][t9 + 1][t11 + 1][t5 + 2]=vr[14][0];
O[t7][t9 + 2][t11 + 1][t5]=vr[15][0];
O[t7][t9 + 2][t11 + 1][t5 + 1]=vr[16][0];
O[t7][t9 + 2][t11 + 1][t5 + 2]=vr[17][0];
O[t7][t9][t11 + 2][t5]=vr[18][0];
O[t7][t9][t11 + 2][t5 + 1]=vr[19][0];
O[t7][t9][t11 + 2][t5 + 2]=vr[20][0];
O[t7][t9 + 1][t11 + 2][t5]=vr[21][0];
O[t7][t9 + 1][t11 + 2][t5 + 1]=vr[22][0];
O[t7][t9 + 1][t11 + 2][t5 + 2]=vr[23][0];
O[t7][t9 + 2][t11 + 2][t5]=vr[24][0];
O[t7][t9 + 2][t11 + 2][t5 + 1]=vr[25][0];
O[t7][t9 + 2][t11 + 2][t5 + 2]=vr[26][0];
rv_region89_vl=1;
for(size_t z=0;z<rv_region89_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9][t11][t5 + 2]=vr[2][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[3][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9 + 1][t11][t5 + 1]=vr[4][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7][t9 + 1][t11][t5 + 2]=vr[5][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[6][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t7][t9 + 2][t11][t5 + 1]=vr[7][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t7][t9 + 2][t11][t5 + 2]=vr[8][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[t7][t9][t11 + 1][t5]=vr[9][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[t7][t9][t11 + 1][t5 + 1]=vr[10][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[t7][t9][t11 + 1][t5 + 2]=vr[11][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
R[t7][t9 + 1][t11 + 1][t5]=vr[12][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
R[t7][t9 + 1][t11 + 1][t5 + 1]=vr[13][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[14][z]=vr[14][z]>0.0f?vr[14][z]:0.0f;
R[t7][t9 + 1][t11 + 1][t5 + 2]=vr[14][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[15][z]=vr[15][z]>0.0f?vr[15][z]:0.0f;
R[t7][t9 + 2][t11 + 1][t5]=vr[15][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[16][z]=vr[16][z]>0.0f?vr[16][z]:0.0f;
R[t7][t9 + 2][t11 + 1][t5 + 1]=vr[16][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[17][z]=vr[17][z]>0.0f?vr[17][z]:0.0f;
R[t7][t9 + 2][t11 + 1][t5 + 2]=vr[17][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[18][z]=vr[18][z]>0.0f?vr[18][z]:0.0f;
R[t7][t9][t11 + 2][t5]=vr[18][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[19][z]=vr[19][z]>0.0f?vr[19][z]:0.0f;
R[t7][t9][t11 + 2][t5 + 1]=vr[19][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[20][z]=vr[20][z]>0.0f?vr[20][z]:0.0f;
R[t7][t9][t11 + 2][t5 + 2]=vr[20][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[21][z]=vr[21][z]>0.0f?vr[21][z]:0.0f;
R[t7][t9 + 1][t11 + 2][t5]=vr[21][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[22][z]=vr[22][z]>0.0f?vr[22][z]:0.0f;
R[t7][t9 + 1][t11 + 2][t5 + 1]=vr[22][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[23][z]=vr[23][z]>0.0f?vr[23][z]:0.0f;
R[t7][t9 + 1][t11 + 2][t5 + 2]=vr[23][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[24][z]=vr[24][z]>0.0f?vr[24][z]:0.0f;
R[t7][t9 + 2][t11 + 2][t5]=vr[24][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[25][z]=vr[25][z]>0.0f?vr[25][z]:0.0f;
R[t7][t9 + 2][t11 + 2][t5 + 1]=vr[25][0];
for(size_t z=0;z<rv_region89_vl;z++)vr[26][z]=vr[26][z]>0.0f?vr[26][z]:0.0f;
R[t7][t9 + 2][t11 + 2][t5 + 2]=vr[26][0];
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11][t5 + 2] = bias[t5 + 2];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region90_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11][t5 + 1];
vr[2][0]=O[t7][t9][t11][t5 + 2];
vr[3][0]=O[t7][t9 + 1][t11][t5];
vr[4][0]=O[t7][t9 + 1][t11][t5 + 1];
vr[5][0]=O[t7][t9 + 1][t11][t5 + 2];
vr[6][0]=O[t7][t9 + 2][t11][t5];
vr[7][0]=O[t7][t9 + 2][t11][t5 + 1];
vr[8][0]=O[t7][t9 + 2][t11][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region90_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region90_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region90_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region90_vl;z++) vr[8][0]+=vr[13][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11][t5 + 1]=vr[1][0];
O[t7][t9][t11][t5 + 2]=vr[2][0];
O[t7][t9 + 1][t11][t5]=vr[3][0];
O[t7][t9 + 1][t11][t5 + 1]=vr[4][0];
O[t7][t9 + 1][t11][t5 + 2]=vr[5][0];
O[t7][t9 + 2][t11][t5]=vr[6][0];
O[t7][t9 + 2][t11][t5 + 1]=vr[7][0];
O[t7][t9 + 2][t11][t5 + 2]=vr[8][0];
rv_region90_vl=1;
for(size_t z=0;z<rv_region90_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region90_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region90_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9][t11][t5 + 2]=vr[2][0];
for(size_t z=0;z<rv_region90_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[3][0];
for(size_t z=0;z<rv_region90_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9 + 1][t11][t5 + 1]=vr[4][0];
for(size_t z=0;z<rv_region90_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7][t9 + 1][t11][t5 + 2]=vr[5][0];
for(size_t z=0;z<rv_region90_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[6][0];
for(size_t z=0;z<rv_region90_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t7][t9 + 2][t11][t5 + 1]=vr[7][0];
for(size_t z=0;z<rv_region90_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t7][t9 + 2][t11][t5 + 2]=vr[8][0];
}
}
{
t11 = 0;
while(t11<=(15 - 2)){
size_t rv_vl91=f_vl((size_t)(((15 - 2)-t11)/3+1));
{
fv rv_v92=f_load(&R[t7][t9][t11][t5],768,rv_vl91);
bn_sum[t5]=f_red(rv_v92,bn_sum[t5],rv_vl91);
fv rv_v93=f_load(&R[t7][t9][t11][t5 + 1],768,rv_vl91);
bn_sum[t5 + 1]=f_red(rv_v93,bn_sum[t5 + 1],rv_vl91);
fv rv_v94=f_load(&R[t7][t9][t11][t5 + 2],768,rv_vl91);
bn_sum[t5 + 2]=f_red(rv_v94,bn_sum[t5 + 2],rv_vl91);
fv rv_v95=f_load(&R[t7][t9][t11 + 1][t5],768,rv_vl91);
bn_sum[t5]=f_red(rv_v95,bn_sum[t5],rv_vl91);
fv rv_v96=f_load(&R[t7][t9][t11 + 1][t5 + 1],768,rv_vl91);
bn_sum[t5 + 1]=f_red(rv_v96,bn_sum[t5 + 1],rv_vl91);
fv rv_v97=f_load(&R[t7][t9][t11 + 1][t5 + 2],768,rv_vl91);
bn_sum[t5 + 2]=f_red(rv_v97,bn_sum[t5 + 2],rv_vl91);
fv rv_v98=f_load(&R[t7][t9][t11 + 2][t5],768,rv_vl91);
bn_sum[t5]=f_red(rv_v98,bn_sum[t5],rv_vl91);
fv rv_v99=f_load(&R[t7][t9][t11 + 2][t5 + 1],768,rv_vl91);
bn_sum[t5 + 1]=f_red(rv_v99,bn_sum[t5 + 1],rv_vl91);
fv rv_v100=f_load(&R[t7][t9][t11 + 2][t5 + 2],768,rv_vl91);
bn_sum[t5 + 2]=f_red(rv_v100,bn_sum[t5 + 2],rv_vl91);
}
t11+=(int)rv_vl91*3;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl101=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v102=f_load(&R[t7][t9][t11][t5],256,rv_vl101);
bn_sum[t5]=f_red(rv_v102,bn_sum[t5],rv_vl101);
fv rv_v103=f_load(&R[t7][t9][t11][t5 + 1],256,rv_vl101);
bn_sum[t5 + 1]=f_red(rv_v103,bn_sum[t5 + 1],rv_vl101);
fv rv_v104=f_load(&R[t7][t9][t11][t5 + 2],256,rv_vl101);
bn_sum[t5 + 2]=f_red(rv_v104,bn_sum[t5 + 2],rv_vl101);
}
t11+=(int)rv_vl101*1;
}
}
{
t11 = 0;
while(t11<=(15 - 2)){
size_t rv_vl105=f_vl((size_t)(((15 - 2)-t11)/3+1));
{
fv rv_v106=f_load(&R[t7][t9 + 1][t11][t5],768,rv_vl105);
bn_sum[t5]=f_red(rv_v106,bn_sum[t5],rv_vl105);
fv rv_v107=f_load(&R[t7][t9 + 1][t11][t5 + 1],768,rv_vl105);
bn_sum[t5 + 1]=f_red(rv_v107,bn_sum[t5 + 1],rv_vl105);
fv rv_v108=f_load(&R[t7][t9 + 1][t11][t5 + 2],768,rv_vl105);
bn_sum[t5 + 2]=f_red(rv_v108,bn_sum[t5 + 2],rv_vl105);
fv rv_v109=f_load(&R[t7][t9 + 1][t11 + 1][t5],768,rv_vl105);
bn_sum[t5]=f_red(rv_v109,bn_sum[t5],rv_vl105);
fv rv_v110=f_load(&R[t7][t9 + 1][t11 + 1][t5 + 1],768,rv_vl105);
bn_sum[t5 + 1]=f_red(rv_v110,bn_sum[t5 + 1],rv_vl105);
fv rv_v111=f_load(&R[t7][t9 + 1][t11 + 1][t5 + 2],768,rv_vl105);
bn_sum[t5 + 2]=f_red(rv_v111,bn_sum[t5 + 2],rv_vl105);
fv rv_v112=f_load(&R[t7][t9 + 1][t11 + 2][t5],768,rv_vl105);
bn_sum[t5]=f_red(rv_v112,bn_sum[t5],rv_vl105);
fv rv_v113=f_load(&R[t7][t9 + 1][t11 + 2][t5 + 1],768,rv_vl105);
bn_sum[t5 + 1]=f_red(rv_v113,bn_sum[t5 + 1],rv_vl105);
fv rv_v114=f_load(&R[t7][t9 + 1][t11 + 2][t5 + 2],768,rv_vl105);
bn_sum[t5 + 2]=f_red(rv_v114,bn_sum[t5 + 2],rv_vl105);
}
t11+=(int)rv_vl105*3;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl115=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v116=f_load(&R[t7][t9 + 1][t11][t5],256,rv_vl115);
bn_sum[t5]=f_red(rv_v116,bn_sum[t5],rv_vl115);
fv rv_v117=f_load(&R[t7][t9 + 1][t11][t5 + 1],256,rv_vl115);
bn_sum[t5 + 1]=f_red(rv_v117,bn_sum[t5 + 1],rv_vl115);
fv rv_v118=f_load(&R[t7][t9 + 1][t11][t5 + 2],256,rv_vl115);
bn_sum[t5 + 2]=f_red(rv_v118,bn_sum[t5 + 2],rv_vl115);
}
t11+=(int)rv_vl115*1;
}
}
{
t11 = 0;
while(t11<=(15 - 2)){
size_t rv_vl119=f_vl((size_t)(((15 - 2)-t11)/3+1));
{
fv rv_v120=f_load(&R[t7][t9 + 2][t11][t5],768,rv_vl119);
bn_sum[t5]=f_red(rv_v120,bn_sum[t5],rv_vl119);
fv rv_v121=f_load(&R[t7][t9 + 2][t11][t5 + 1],768,rv_vl119);
bn_sum[t5 + 1]=f_red(rv_v121,bn_sum[t5 + 1],rv_vl119);
fv rv_v122=f_load(&R[t7][t9 + 2][t11][t5 + 2],768,rv_vl119);
bn_sum[t5 + 2]=f_red(rv_v122,bn_sum[t5 + 2],rv_vl119);
fv rv_v123=f_load(&R[t7][t9 + 2][t11 + 1][t5],768,rv_vl119);
bn_sum[t5]=f_red(rv_v123,bn_sum[t5],rv_vl119);
fv rv_v124=f_load(&R[t7][t9 + 2][t11 + 1][t5 + 1],768,rv_vl119);
bn_sum[t5 + 1]=f_red(rv_v124,bn_sum[t5 + 1],rv_vl119);
fv rv_v125=f_load(&R[t7][t9 + 2][t11 + 1][t5 + 2],768,rv_vl119);
bn_sum[t5 + 2]=f_red(rv_v125,bn_sum[t5 + 2],rv_vl119);
fv rv_v126=f_load(&R[t7][t9 + 2][t11 + 2][t5],768,rv_vl119);
bn_sum[t5]=f_red(rv_v126,bn_sum[t5],rv_vl119);
fv rv_v127=f_load(&R[t7][t9 + 2][t11 + 2][t5 + 1],768,rv_vl119);
bn_sum[t5 + 1]=f_red(rv_v127,bn_sum[t5 + 1],rv_vl119);
fv rv_v128=f_load(&R[t7][t9 + 2][t11 + 2][t5 + 2],768,rv_vl119);
bn_sum[t5 + 2]=f_red(rv_v128,bn_sum[t5 + 2],rv_vl119);
}
t11+=(int)rv_vl119*3;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl129=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v130=f_load(&R[t7][t9 + 2][t11][t5],256,rv_vl129);
bn_sum[t5]=f_red(rv_v130,bn_sum[t5],rv_vl129);
fv rv_v131=f_load(&R[t7][t9 + 2][t11][t5 + 1],256,rv_vl129);
bn_sum[t5 + 1]=f_red(rv_v131,bn_sum[t5 + 1],rv_vl129);
fv rv_v132=f_load(&R[t7][t9 + 2][t11][t5 + 2],256,rv_vl129);
bn_sum[t5 + 2]=f_red(rv_v132,bn_sum[t5 + 2],rv_vl129);
}
t11+=(int)rv_vl129*1;
}
}
}
for(t9 = t9;t9 <= 15;t9++){
for(t11 = 0;t11 <= (15 - 2);t11 += 3){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11][t5 + 2] = bias[t5 + 2];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 1][t5 + 2] = bias[t5 + 2];
O[t7][t9][t11 + 2][t5] = bias[t5];
O[t7][t9][t11 + 2][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 2][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region133_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11][t5 + 1];
vr[2][0]=O[t7][t9][t11][t5 + 2];
vr[3][0]=O[t7][t9][t11 + 1][t5];
vr[4][0]=O[t7][t9][t11 + 1][t5 + 1];
vr[5][0]=O[t7][t9][t11 + 1][t5 + 2];
vr[6][0]=O[t7][t9][t11 + 2][t5];
vr[7][0]=O[t7][t9][t11 + 2][t5 + 1];
vr[8][0]=O[t7][t9][t11 + 2][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region133_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region133_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region133_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region133_vl;z++) vr[8][0]+=vr[13][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11][t5 + 1]=vr[1][0];
O[t7][t9][t11][t5 + 2]=vr[2][0];
O[t7][t9][t11 + 1][t5]=vr[3][0];
O[t7][t9][t11 + 1][t5 + 1]=vr[4][0];
O[t7][t9][t11 + 1][t5 + 2]=vr[5][0];
O[t7][t9][t11 + 2][t5]=vr[6][0];
O[t7][t9][t11 + 2][t5 + 1]=vr[7][0];
O[t7][t9][t11 + 2][t5 + 2]=vr[8][0];
rv_region133_vl=1;
for(size_t z=0;z<rv_region133_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region133_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region133_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9][t11][t5 + 2]=vr[2][0];
for(size_t z=0;z<rv_region133_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7][t9][t11 + 1][t5]=vr[3][0];
for(size_t z=0;z<rv_region133_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9][t11 + 1][t5 + 1]=vr[4][0];
for(size_t z=0;z<rv_region133_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7][t9][t11 + 1][t5 + 2]=vr[5][0];
for(size_t z=0;z<rv_region133_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t7][t9][t11 + 2][t5]=vr[6][0];
for(size_t z=0;z<rv_region133_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t7][t9][t11 + 2][t5 + 1]=vr[7][0];
for(size_t z=0;z<rv_region133_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t7][t9][t11 + 2][t5 + 2]=vr[8][0];
}
bn_sum[t5] += R[t7][t9][t11][t5];
bn_sum[t5 + 1] += R[t7][t9][t11][t5 + 1];
bn_sum[t5 + 2] += R[t7][t9][t11][t5 + 2];
bn_sum[t5] += R[t7][t9][t11 + 1][t5];
bn_sum[t5 + 1] += R[t7][t9][t11 + 1][t5 + 1];
bn_sum[t5 + 2] += R[t7][t9][t11 + 1][t5 + 2];
bn_sum[t5] += R[t7][t9][t11 + 2][t5];
bn_sum[t5 + 1] += R[t7][t9][t11 + 2][t5 + 1];
bn_sum[t5 + 2] += R[t7][t9][t11 + 2][t5 + 2];
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11][t5 + 2] = bias[t5 + 2];
{
long v_origin;
size_t rv_region134_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11][t5 + 1];
vr[2][0]=O[t7][t9][t11][t5 + 2];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region134_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region134_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region134_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region134_vl;z++) vr[2][0]+=vr[7][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11][t5 + 1]=vr[1][0];
O[t7][t9][t11][t5 + 2]=vr[2][0];
rv_region134_vl=1;
for(size_t z=0;z<rv_region134_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region134_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region134_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9][t11][t5 + 2]=vr[2][0];
}
bn_sum[t5] += R[t7][t9][t11][t5];
bn_sum[t5 + 1] += R[t7][t9][t11][t5 + 1];
bn_sum[t5 + 2] += R[t7][t9][t11][t5 + 2];
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(t11 = 0;t11 <= (15 - 2);t11 += 3){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7][t9 + 2][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 2][t5] = bias[t5];
O[t7][t9 + 1][t11 + 2][t5] = bias[t5];
O[t7][t9 + 2][t11 + 2][t5] = bias[t5];
{
long v_origin;
size_t rv_region135_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9 + 1][t11][t5];
vr[2][0]=O[t7][t9 + 2][t11][t5];
vr[3][0]=O[t7][t9][t11 + 1][t5];
vr[4][0]=O[t7][t9 + 1][t11 + 1][t5];
vr[5][0]=O[t7][t9 + 2][t11 + 1][t5];
vr[6][0]=O[t7][t9][t11 + 2][t5];
vr[7][0]=O[t7][t9 + 1][t11 + 2][t5];
vr[8][0]=O[t7][t9 + 2][t11 + 2][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[8][0]+=vr[13][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[0][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[1][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[2][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[3][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[4][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[5][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[12][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[6][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[11][z]*vr[12][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region135_vl;z++) vr[10][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region135_vl;z++) vr[7][0]+=vr[13][z];
for(size_t z=0;z<rv_region135_vl;z++)vr[13][z]=vr[9][z]*vr[10][z];
for(size_t z=0;z<rv_region135_vl;z++) vr[8][0]+=vr[13][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9 + 1][t11][t5]=vr[1][0];
O[t7][t9 + 2][t11][t5]=vr[2][0];
O[t7][t9][t11 + 1][t5]=vr[3][0];
O[t7][t9 + 1][t11 + 1][t5]=vr[4][0];
O[t7][t9 + 2][t11 + 1][t5]=vr[5][0];
O[t7][t9][t11 + 2][t5]=vr[6][0];
O[t7][t9 + 1][t11 + 2][t5]=vr[7][0];
O[t7][t9 + 2][t11 + 2][t5]=vr[8][0];
rv_region135_vl=1;
for(size_t z=0;z<rv_region135_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region135_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[1][0];
for(size_t z=0;z<rv_region135_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[2][0];
for(size_t z=0;z<rv_region135_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7][t9][t11 + 1][t5]=vr[3][0];
for(size_t z=0;z<rv_region135_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9 + 1][t11 + 1][t5]=vr[4][0];
for(size_t z=0;z<rv_region135_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7][t9 + 2][t11 + 1][t5]=vr[5][0];
for(size_t z=0;z<rv_region135_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t7][t9][t11 + 2][t5]=vr[6][0];
for(size_t z=0;z<rv_region135_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t7][t9 + 1][t11 + 2][t5]=vr[7][0];
for(size_t z=0;z<rv_region135_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t7][t9 + 2][t11 + 2][t5]=vr[8][0];
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region136_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9 + 1][t11][t5];
vr[2][0]=O[t7][t9 + 2][t11][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[7][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9 + 1][t11][t5]=vr[1][0];
O[t7][t9 + 2][t11][t5]=vr[2][0];
rv_region136_vl=1;
for(size_t z=0;z<rv_region136_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[1][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[2][0];
}
}
{
{
t11 = 0;
while(t11<=(15 - 2)){
size_t rv_vl137=f_vl((size_t)(((15 - 2)-t11)/3+1));
{
fv rv_v138=f_load(&R[t7][t9][t11][t5],768,rv_vl137);
bn_sum[t5]=f_red(rv_v138,bn_sum[t5],rv_vl137);
fv rv_v139=f_load(&R[t7][t9][t11 + 1][t5],768,rv_vl137);
bn_sum[t5]=f_red(rv_v139,bn_sum[t5],rv_vl137);
fv rv_v140=f_load(&R[t7][t9][t11 + 2][t5],768,rv_vl137);
bn_sum[t5]=f_red(rv_v140,bn_sum[t5],rv_vl137);
}
t11+=(int)rv_vl137*3;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl141=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v142=f_load(&R[t7][t9][t11][t5],256,rv_vl141);
bn_sum[t5]=f_red(rv_v142,bn_sum[t5],rv_vl141);
}
t11+=(int)rv_vl141*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 2)){
size_t rv_vl143=f_vl((size_t)(((15 - 2)-t11)/3+1));
{
fv rv_v144=f_load(&R[t7][t9 + 1][t11][t5],768,rv_vl143);
bn_sum[t5]=f_red(rv_v144,bn_sum[t5],rv_vl143);
fv rv_v145=f_load(&R[t7][t9 + 1][t11 + 1][t5],768,rv_vl143);
bn_sum[t5]=f_red(rv_v145,bn_sum[t5],rv_vl143);
fv rv_v146=f_load(&R[t7][t9 + 1][t11 + 2][t5],768,rv_vl143);
bn_sum[t5]=f_red(rv_v146,bn_sum[t5],rv_vl143);
}
t11+=(int)rv_vl143*3;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl147=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v148=f_load(&R[t7][t9 + 1][t11][t5],256,rv_vl147);
bn_sum[t5]=f_red(rv_v148,bn_sum[t5],rv_vl147);
}
t11+=(int)rv_vl147*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 2)){
size_t rv_vl149=f_vl((size_t)(((15 - 2)-t11)/3+1));
{
fv rv_v150=f_load(&R[t7][t9 + 2][t11][t5],768,rv_vl149);
bn_sum[t5]=f_red(rv_v150,bn_sum[t5],rv_vl149);
fv rv_v151=f_load(&R[t7][t9 + 2][t11 + 1][t5],768,rv_vl149);
bn_sum[t5]=f_red(rv_v151,bn_sum[t5],rv_vl149);
fv rv_v152=f_load(&R[t7][t9 + 2][t11 + 2][t5],768,rv_vl149);
bn_sum[t5]=f_red(rv_v152,bn_sum[t5],rv_vl149);
}
t11+=(int)rv_vl149*3;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl153=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v154=f_load(&R[t7][t9 + 2][t11][t5],256,rv_vl153);
bn_sum[t5]=f_red(rv_v154,bn_sum[t5],rv_vl153);
}
t11+=(int)rv_vl153*1;
}
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
for(t11 = 0;t11 <= (15 - 2);t11 += 3){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 2][t5] = bias[t5];
{
long v_origin;
size_t rv_region155_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11 + 1][t5];
vr[2][0]=O[t7][t9][t11 + 2][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 2) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 2) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 2) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region155_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region155_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region155_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region155_vl;z++) vr[2][0]+=vr[7][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11 + 1][t5]=vr[1][0];
O[t7][t9][t11 + 2][t5]=vr[2][0];
rv_region155_vl=1;
for(size_t z=0;z<rv_region155_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region155_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11 + 1][t5]=vr[1][0];
for(size_t z=0;z<rv_region155_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9][t11 + 2][t5]=vr[2][0];
}
bn_sum[t5] += R[t7][t9][t11][t5];
bn_sum[t5] += R[t7][t9][t11 + 1][t5];
bn_sum[t5] += R[t7][t9][t11 + 2][t5];
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region156_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region156_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region156_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region156_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region156_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region156_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region156_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region156_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region156_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region156_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region156_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region156_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region156_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region156_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region156_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region156_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region156_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region156_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region156_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region156_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region156_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region156_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region156_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region156_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region156_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region156_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region156_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region156_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region156_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region156_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region156_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region156_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region156_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region156_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region156_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region156_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region156_vl;z++) vr[0][0]+=vr[5][z];
}
O[t7][t9][t11][t5]=vr[0][0];
rv_region156_vl=1;
for(size_t z=0;z<rv_region156_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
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
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl157=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v158=f_load(&bn_sum[t5],4,rv_vl157);
fv rv_v159=f_splat((float)(1.0f / 8192),rv_vl157);
fv rv_v160=f_mul(rv_v158,rv_v159,rv_vl157);
f_store(&bn_mean[t5],4,rv_v160,rv_vl157);
}
t5+=(int)rv_vl157*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl161=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v162=f_splat((float)(1.0f - 0.1f),rv_vl161);
fv rv_v163=f_load(&bn_running_mean[t5],4,rv_vl161);
fv rv_v164=f_mul(rv_v162,rv_v163,rv_vl161);
fv rv_v165=f_splat((float)(0.1f),rv_vl161);
fv rv_v166=f_load(&bn_mean[t5],4,rv_vl161);
fv rv_v167=f_mul(rv_v165,rv_v166,rv_vl161);
fv rv_v168=f_add(rv_v164,rv_v167,rv_vl161);
f_store(&bn_running_mean[t5],4,rv_v168,rv_vl161);
}
t5+=(int)rv_vl161*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 28);t5 += 29){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region169_vl=8;float vr[32][8];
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
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 1]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 2]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 3])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 3]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 4])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 4]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 5])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 6])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 6]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 7])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 7]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 8])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 8]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 9])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 9]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 10])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 10]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 11])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 11]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 12])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 12]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 13])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 13]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 14])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 14]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 15])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 15]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 16])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 16]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 17])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 17]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 18])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 18]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 19])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 19]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 20])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 20]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 21])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 21]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 22])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 22]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 23])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 23]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 24])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 24]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 25])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 25]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 26])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 26]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 27])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[26][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 27]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 28])+z*(256));
for(size_t z=0;z<rv_region169_vl;z++) vr[27][0]+=vr[31][z];
for(size_t z=0;z<rv_region169_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 28]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region169_vl;z++) vr[28][0]+=vr[31][z];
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
size_t rv_region170_vl=8;float vr[32][8];
vr[0][0]=bn_sqsum[t5];
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=8){
for(size_t z=0;z<rv_region170_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5])+z*(256));
for(size_t z=0;z<rv_region170_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region170_vl;z++) vr[0][0]+=vr[3][z];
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
size_t rv_vl171=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v172=f_load(&bn_sqsum[t5],4,rv_vl171);
fv rv_v173=f_splat((float)(1.0f / 8192),rv_vl171);
fv rv_v174=f_mul(rv_v172,rv_v173,rv_vl171);
f_store(&bn_var[t5],4,rv_v174,rv_vl171);
}
t5+=(int)rv_vl171*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl175=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v176=f_load(&R[0][0][0][t5],4,rv_vl175);
fv rv_v177=f_load(&bn_mean[t5],4,rv_vl175);
fv rv_v178=f_sub(rv_v176,rv_v177,rv_vl175);
fv rv_v179=f_load(&bn_invstd[0][t5],4,rv_vl175);
fv rv_v180=f_mul(rv_v178,rv_v179,rv_vl175);
f_store(&Xnorm[0][0][0][t5],4,rv_v180,rv_vl175);
}
t5+=(int)rv_vl175*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl181=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v182=f_load(&bn_gamma[t5],4,rv_vl181);
fv rv_v183=f_load(&Xnorm[0][0][0][t5],4,rv_vl181);
fv rv_v184=f_mul(rv_v182,rv_v183,rv_vl181);
fv rv_v185=f_load(&bn_beta[t5],4,rv_vl181);
fv rv_v186=f_add(rv_v184,rv_v185,rv_vl181);
f_store(&Y[0][0][0][t5],4,rv_v186,rv_vl181);
}
t5+=(int)rv_vl181*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl187=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v188=f_splat((float)(1.0f - 0.1f),rv_vl187);
fv rv_v189=f_load(&bn_running_var[t5],4,rv_vl187);
fv rv_v190=f_mul(rv_v188,rv_v189,rv_vl187);
fv rv_v191=f_splat((float)(0.1f),rv_vl187);
fv rv_v192=f_load(&bn_var[t5],4,rv_vl187);
fv rv_v193=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl187);
fv rv_v194=f_mul(rv_v192,rv_v193,rv_vl187);
fv rv_v195=f_mul(rv_v191,rv_v194,rv_vl187);
fv rv_v196=f_add(rv_v190,rv_v195,rv_vl187);
f_store(&bn_running_var[t5],4,rv_v196,rv_vl187);
}
t5+=(int)rv_vl187*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl197=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v198=f_load(&R[0][0][t7 - 30][t5],256,rv_vl197);
fv rv_v199=f_splat((float)(bn_mean[t5]),rv_vl197);
fv rv_v200=f_sub(rv_v198,rv_v199,rv_vl197);
fv rv_v201=f_splat((float)(bn_invstd[0][t5]),rv_vl197);
fv rv_v202=f_mul(rv_v200,rv_v201,rv_vl197);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v202,rv_vl197);
fv rv_v203=f_splat((float)(bn_gamma[t5]),rv_vl197);
fv rv_v204=f_mul(rv_v203,rv_v202,rv_vl197);
fv rv_v205=f_splat((float)(bn_beta[t5]),rv_vl197);
fv rv_v206=f_add(rv_v204,rv_v205,rv_vl197);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v206,rv_vl197);
}
t7+=(int)rv_vl197*1;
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
size_t rv_vl207=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v208=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl207);
fv rv_v209=f_splat((float)(bn_mean[t5]),rv_vl207);
fv rv_v210=f_sub(rv_v208,rv_v209,rv_vl207);
fv rv_v211=f_splat((float)(bn_invstd[0][t5]),rv_vl207);
fv rv_v212=f_mul(rv_v210,rv_v211,rv_vl207);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v212,rv_vl207);
fv rv_v213=f_splat((float)(bn_gamma[t5]),rv_vl207);
fv rv_v214=f_mul(rv_v213,rv_v212,rv_vl207);
fv rv_v215=f_splat((float)(bn_beta[t5]),rv_vl207);
fv rv_v216=f_add(rv_v214,rv_v215,rv_vl207);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v216,rv_vl207);
}
t9+=(int)rv_vl207*1;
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
size_t rv_vl217=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v218=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl217);
fv rv_v219=f_splat((float)(bn_mean[t5]),rv_vl217);
fv rv_v220=f_sub(rv_v218,rv_v219,rv_vl217);
fv rv_v221=f_splat((float)(bn_invstd[0][t5]),rv_vl217);
fv rv_v222=f_mul(rv_v220,rv_v221,rv_vl217);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v222,rv_vl217);
fv rv_v223=f_splat((float)(bn_gamma[t5]),rv_vl217);
fv rv_v224=f_mul(rv_v223,rv_v222,rv_vl217);
fv rv_v225=f_splat((float)(bn_beta[t5]),rv_vl217);
fv rv_v226=f_add(rv_v224,rv_v225,rv_vl217);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v226,rv_vl217);
}
t9+=(int)rv_vl217*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl227=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v228=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl227);
fv rv_v229=f_splat((float)(bn_mean[t5]),rv_vl227);
fv rv_v230=f_sub(rv_v228,rv_v229,rv_vl227);
fv rv_v231=f_splat((float)(bn_invstd[0][t5]),rv_vl227);
fv rv_v232=f_mul(rv_v230,rv_v231,rv_vl227);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v232,rv_vl227);
fv rv_v233=f_splat((float)(bn_gamma[t5]),rv_vl227);
fv rv_v234=f_mul(rv_v233,rv_v232,rv_vl227);
fv rv_v235=f_splat((float)(bn_beta[t5]),rv_vl227);
fv rv_v236=f_add(rv_v234,rv_v235,rv_vl227);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v236,rv_vl227);
fv rv_v237=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl227);
fv rv_v238=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl227);
mv rv_v239=f_ge(rv_v237,rv_v238,rv_vl227);
fv rv_v240=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl227);
mv rv_v241=f_ge(rv_v237,rv_v240,rv_vl227);
mv rv_v242=m_and(rv_v239,rv_v241,rv_vl227);
fv rv_v243=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl227);
mv rv_v244=f_ge(rv_v237,rv_v243,rv_vl227);
mv rv_v245=m_and(rv_v242,rv_v244,rv_vl227);
iv rv_v246=i_splat((int32_t)(0),rv_vl227);
mv rv_v247=f_ge(rv_v238,rv_v240,rv_vl227);
mv rv_v248=f_ge(rv_v238,rv_v243,rv_vl227);
mv rv_v249=m_and(rv_v247,rv_v248,rv_vl227);
iv rv_v250=i_splat((int32_t)(2),rv_vl227);
mv rv_v251=f_ge(rv_v240,rv_v243,rv_vl227);
iv rv_v252=i_splat((int32_t)(1),rv_vl227);
iv rv_v253=i_splat((int32_t)(3),rv_vl227);
iv rv_v254=i_sel(rv_v253,rv_v252,rv_v251,rv_vl227);
iv rv_v255=i_sel(rv_v254,rv_v250,rv_v249,rv_vl227);
iv rv_v256=i_sel(rv_v255,rv_v246,rv_v245,rv_vl227);
i_store(&PoolIdx[0][t7 - 38][t9 - 38][t5],256,rv_v256,rv_vl227);
fv rv_v257=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl227);
fv rv_v258=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl227);
mv rv_v259=f_ge(rv_v257,rv_v258,rv_vl227);
fv rv_v260=f_sel(rv_v258,rv_v257,rv_v259,rv_vl227);
fv rv_v261=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl227);
fv rv_v262=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl227);
mv rv_v263=f_ge(rv_v261,rv_v262,rv_vl227);
fv rv_v264=f_sel(rv_v262,rv_v261,rv_v263,rv_vl227);
mv rv_v265=f_ge(rv_v260,rv_v264,rv_vl227);
fv rv_v266=f_sel(rv_v264,rv_v260,rv_v265,rv_vl227);
f_store(&P[0][t7 - 38][t9 - 38][t5],256,rv_v266,rv_vl227);
}
t9+=(int)rv_vl227*1;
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
size_t rv_vl267=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v268=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl267);
fv rv_v269=f_splat((float)(bn_mean[t5]),rv_vl267);
fv rv_v270=f_sub(rv_v268,rv_v269,rv_vl267);
fv rv_v271=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl267);
fv rv_v272=f_mul(rv_v270,rv_v271,rv_vl267);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v272,rv_vl267);
fv rv_v273=f_splat((float)(bn_gamma[t5]),rv_vl267);
fv rv_v274=f_mul(rv_v273,rv_v272,rv_vl267);
fv rv_v275=f_splat((float)(bn_beta[t5]),rv_vl267);
fv rv_v276=f_add(rv_v274,rv_v275,rv_vl267);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v276,rv_vl267);
}
t11+=(int)rv_vl267*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl277=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v278=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl277);
fv rv_v279=f_splat((float)(bn_mean[t5]),rv_vl277);
fv rv_v280=f_sub(rv_v278,rv_v279,rv_vl277);
fv rv_v281=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl277);
fv rv_v282=f_mul(rv_v280,rv_v281,rv_vl277);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v282,rv_vl277);
fv rv_v283=f_splat((float)(bn_gamma[t5]),rv_vl277);
fv rv_v284=f_mul(rv_v283,rv_v282,rv_vl277);
fv rv_v285=f_splat((float)(bn_beta[t5]),rv_vl277);
fv rv_v286=f_add(rv_v284,rv_v285,rv_vl277);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v286,rv_vl277);
}
t11+=(int)rv_vl277*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl287=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v288=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl287);
fv rv_v289=f_splat((float)(bn_mean[t5]),rv_vl287);
fv rv_v290=f_sub(rv_v288,rv_v289,rv_vl287);
fv rv_v291=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl287);
fv rv_v292=f_mul(rv_v290,rv_v291,rv_vl287);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v292,rv_vl287);
fv rv_v293=f_splat((float)(bn_gamma[t5]),rv_vl287);
fv rv_v294=f_mul(rv_v293,rv_v292,rv_vl287);
fv rv_v295=f_splat((float)(bn_beta[t5]),rv_vl287);
fv rv_v296=f_add(rv_v294,rv_v295,rv_vl287);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v296,rv_vl287);
fv rv_v297=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl287);
fv rv_v298=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl287);
mv rv_v299=f_ge(rv_v297,rv_v298,rv_vl287);
fv rv_v300=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl287);
mv rv_v301=f_ge(rv_v297,rv_v300,rv_vl287);
mv rv_v302=m_and(rv_v299,rv_v301,rv_vl287);
fv rv_v303=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl287);
mv rv_v304=f_ge(rv_v297,rv_v303,rv_vl287);
mv rv_v305=m_and(rv_v302,rv_v304,rv_vl287);
iv rv_v306=i_splat((int32_t)(0),rv_vl287);
mv rv_v307=f_ge(rv_v298,rv_v300,rv_vl287);
mv rv_v308=f_ge(rv_v298,rv_v303,rv_vl287);
mv rv_v309=m_and(rv_v307,rv_v308,rv_vl287);
iv rv_v310=i_splat((int32_t)(2),rv_vl287);
mv rv_v311=f_ge(rv_v300,rv_v303,rv_vl287);
iv rv_v312=i_splat((int32_t)(1),rv_vl287);
iv rv_v313=i_splat((int32_t)(3),rv_vl287);
iv rv_v314=i_sel(rv_v313,rv_v312,rv_v311,rv_vl287);
iv rv_v315=i_sel(rv_v314,rv_v310,rv_v309,rv_vl287);
iv rv_v316=i_sel(rv_v315,rv_v306,rv_v305,rv_vl287);
i_store(&PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v316,rv_vl287);
fv rv_v317=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl287);
fv rv_v318=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl287);
mv rv_v319=f_ge(rv_v317,rv_v318,rv_vl287);
fv rv_v320=f_sel(rv_v318,rv_v317,rv_v319,rv_vl287);
fv rv_v321=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl287);
fv rv_v322=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl287);
mv rv_v323=f_ge(rv_v321,rv_v322,rv_vl287);
fv rv_v324=f_sel(rv_v322,rv_v321,rv_v323,rv_vl287);
mv rv_v325=f_ge(rv_v320,rv_v324,rv_vl287);
fv rv_v326=f_sel(rv_v324,rv_v320,rv_v325,rv_vl287);
f_store(&P[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v326,rv_vl287);
}
t11+=(int)rv_vl287*1;
}
}
}
}
}
}
}
}
}

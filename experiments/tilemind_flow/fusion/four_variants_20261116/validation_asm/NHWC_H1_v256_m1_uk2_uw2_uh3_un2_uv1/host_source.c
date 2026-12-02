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
long v_origin;
size_t rv_region5_vl=8;float vr[32][8];
vr[0][0]=O[0][0][0][t5];
vr[1][0]=O[0][0][0][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region5_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0][t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[3][z]=*(float*)((char*)(&W[0][t7][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0][t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region5_vl;z++) vr[5][z]=*(float*)((char*)(&W[0][t7][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region5_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region5_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region5_vl;z++) vr[1][0]+=vr[6][z];
}
O[0][0][0][t5]=vr[0][0];
O[0][0][0][t5 + 1]=vr[1][0];
rv_region5_vl=1;
for(size_t z=0;z<rv_region5_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][0][t5]=vr[0][0];
for(size_t z=0;z<rv_region5_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][0][0][t5 + 1]=vr[1][0];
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = 2 * t4;t7 <= min(4, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region7_vl=8;float vr[32][8];
vr[0][0]=O[0][0][0][t5];
vr[1][0]=O[0][0][0][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region7_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][1][t7 - 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][z]=*(float*)((char*)(&W[1][t7 - 2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][1][t7 - 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][z]=*(float*)((char*)(&W[1][t7 - 2][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region7_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region7_vl;z++) vr[1][0]+=vr[6][z];
}
O[0][0][0][t5]=vr[0][0];
O[0][0][0][t5 + 1]=vr[1][0];
rv_region7_vl=1;
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][0][t5]=vr[0][0];
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][0][0][t5 + 1]=vr[1][0];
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region11_vl=8;float vr[32][8];
vr[0][0]=O[0][0][0][t5];
vr[1][0]=O[0][0][0][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region11_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][2][t7 - 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[3][z]=*(float*)((char*)(&W[2][t7 - 4][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][2][t7 - 4][v_origin])+z*(4));
for(size_t z=0;z<rv_region11_vl;z++) vr[5][z]=*(float*)((char*)(&W[2][t7 - 4][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region11_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region11_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region11_vl;z++) vr[1][0]+=vr[6][z];
}
O[0][0][0][t5]=vr[0][0];
O[0][0][0][t5 + 1]=vr[1][0];
rv_region11_vl=1;
for(size_t z=0;z<rv_region11_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][0][t5]=vr[0][0];
for(size_t z=0;z<rv_region11_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][0][0][t5 + 1]=vr[1][0];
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 1);t7 += 2){
O[0][0][t7][t5] = bias[t5];
O[0][0][t7][t5 + 1] = bias[t5 + 1];
O[0][0][t7 + 1][t5] = bias[t5];
O[0][0][t7 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region17_vl=8;float vr[32][8];
vr[0][0]=O[0][0][t7][t5];
vr[1][0]=O[0][0][t7][t5 + 1];
vr[2][0]=O[0][0][t7 + 1][t5];
vr[3][0]=O[0][0][t7 + 1][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region17_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region17_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region17_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region17_vl;z++) vr[3][0]+=vr[8][z];
}
O[0][0][t7][t5]=vr[0][0];
O[0][0][t7][t5 + 1]=vr[1][0];
O[0][0][t7 + 1][t5]=vr[2][0];
O[0][0][t7 + 1][t5 + 1]=vr[3][0];
rv_region17_vl=1;
for(size_t z=0;z<rv_region17_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][t7][t5]=vr[0][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][0][t7][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][0][t7 + 1][t5]=vr[2][0];
for(size_t z=0;z<rv_region17_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[0][0][t7 + 1][t5 + 1]=vr[3][0];
}
bn_sum[t5] += R[0][0][t7][t5];
bn_sum[t5 + 1] += R[0][0][t7][t5 + 1];
bn_sum[t5] += R[0][0][t7 + 1][t5];
bn_sum[t5 + 1] += R[0][0][t7 + 1][t5 + 1];
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
O[0][0][t7][t5] = bias[t5];
O[0][0][t7][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region18_vl=8;float vr[32][8];
vr[0][0]=O[0][0][t7][t5];
vr[1][0]=O[0][0][t7][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region18_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region18_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region18_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region18_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region18_vl;z++) vr[1][0]+=vr[6][z];
}
O[0][0][t7][t5]=vr[0][0];
O[0][0][t7][t5 + 1]=vr[1][0];
rv_region18_vl=1;
for(size_t z=0;z<rv_region18_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][t7][t5]=vr[0][0];
for(size_t z=0;z<rv_region18_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][0][t7][t5 + 1]=vr[1][0];
}
bn_sum[t5] += R[0][0][t7][t5];
bn_sum[t5 + 1] += R[0][0][t7][t5 + 1];
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 1);t7 += 2){
O[0][0][t7][t5] = bias[t5];
O[0][0][t7 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region19_vl=8;float vr[32][8];
vr[0][0]=O[0][0][t7][t5];
vr[1][0]=O[0][0][t7 + 1][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 0][((t7 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 1][((t7 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][0 + 2][((t7 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region19_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[1][0]+=vr[6][z];
}
O[0][0][t7][t5]=vr[0][0];
O[0][0][t7 + 1][t5]=vr[1][0];
rv_region19_vl=1;
for(size_t z=0;z<rv_region19_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][0][t7][t5]=vr[0][0];
for(size_t z=0;z<rv_region19_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][0][t7 + 1][t5]=vr[1][0];
}
bn_sum[t5] += R[0][0][t7][t5];
bn_sum[t5] += R[0][0][t7 + 1][t5];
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 2);t7 += 3){
for(t9 = 0;t9 <= (15 - 1);t9 += 2){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5 + 1] = bias[t5 + 1];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7][t9 + 1][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9 + 1][t5] = bias[t5];
O[0][t7 + 1][t9 + 1][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9 + 1][t5] = bias[t5];
O[0][t7 + 2][t9 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region21_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7][t9][t5 + 1];
vr[2][0]=O[0][t7 + 1][t9][t5];
vr[3][0]=O[0][t7 + 1][t9][t5 + 1];
vr[4][0]=O[0][t7 + 2][t9][t5];
vr[5][0]=O[0][t7 + 2][t9][t5 + 1];
vr[6][0]=O[0][t7][t9 + 1][t5];
vr[7][0]=O[0][t7][t9 + 1][t5 + 1];
vr[8][0]=O[0][t7 + 1][t9 + 1][t5];
vr[9][0]=O[0][t7 + 1][t9 + 1][t5 + 1];
vr[10][0]=O[0][t7 + 2][t9 + 1][t5];
vr[11][0]=O[0][t7 + 2][t9 + 1][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[12][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[14][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region21_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[16][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7][t9][t5 + 1]=vr[1][0];
O[0][t7 + 1][t9][t5]=vr[2][0];
O[0][t7 + 1][t9][t5 + 1]=vr[3][0];
O[0][t7 + 2][t9][t5]=vr[4][0];
O[0][t7 + 2][t9][t5 + 1]=vr[5][0];
O[0][t7][t9 + 1][t5]=vr[6][0];
O[0][t7][t9 + 1][t5 + 1]=vr[7][0];
O[0][t7 + 1][t9 + 1][t5]=vr[8][0];
O[0][t7 + 1][t9 + 1][t5 + 1]=vr[9][0];
O[0][t7 + 2][t9 + 1][t5]=vr[10][0];
O[0][t7 + 2][t9 + 1][t5 + 1]=vr[11][0];
rv_region21_vl=1;
for(size_t z=0;z<rv_region21_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7][t9][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7 + 1][t9][t5]=vr[2][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[0][t7 + 1][t9][t5 + 1]=vr[3][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[0][t7 + 2][t9][t5]=vr[4][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[0][t7 + 2][t9][t5 + 1]=vr[5][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[0][t7][t9 + 1][t5]=vr[6][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[0][t7][t9 + 1][t5 + 1]=vr[7][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[0][t7 + 1][t9 + 1][t5]=vr[8][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[0][t7 + 1][t9 + 1][t5 + 1]=vr[9][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[0][t7 + 2][t9 + 1][t5]=vr[10][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[0][t7 + 2][t9 + 1][t5 + 1]=vr[11][0];
}
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5 + 1] = bias[t5 + 1];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region22_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7][t9][t5 + 1];
vr[2][0]=O[0][t7 + 1][t9][t5];
vr[3][0]=O[0][t7 + 1][t9][t5 + 1];
vr[4][0]=O[0][t7 + 2][t9][t5];
vr[5][0]=O[0][t7 + 2][t9][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region22_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region22_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region22_vl;z++) vr[5][0]+=vr[10][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7][t9][t5 + 1]=vr[1][0];
O[0][t7 + 1][t9][t5]=vr[2][0];
O[0][t7 + 1][t9][t5 + 1]=vr[3][0];
O[0][t7 + 2][t9][t5]=vr[4][0];
O[0][t7 + 2][t9][t5 + 1]=vr[5][0];
rv_region22_vl=1;
for(size_t z=0;z<rv_region22_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7][t9][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7 + 1][t9][t5]=vr[2][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[0][t7 + 1][t9][t5 + 1]=vr[3][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[0][t7 + 2][t9][t5]=vr[4][0];
for(size_t z=0;z<rv_region22_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[0][t7 + 2][t9][t5 + 1]=vr[5][0];
}
}
{
t9 = 0;
while(t9<=(15 - 1)){
size_t rv_vl23=f_vl((size_t)(((15 - 1)-t9)/2+1));
{
fv rv_v24=f_load(&R[0][t7][t9][t5],512,rv_vl23);
bn_sum[t5]=f_red(rv_v24,bn_sum[t5],rv_vl23);
fv rv_v25=f_load(&R[0][t7][t9][t5 + 1],512,rv_vl23);
bn_sum[t5 + 1]=f_red(rv_v25,bn_sum[t5 + 1],rv_vl23);
fv rv_v26=f_load(&R[0][t7][t9 + 1][t5],512,rv_vl23);
bn_sum[t5]=f_red(rv_v26,bn_sum[t5],rv_vl23);
fv rv_v27=f_load(&R[0][t7][t9 + 1][t5 + 1],512,rv_vl23);
bn_sum[t5 + 1]=f_red(rv_v27,bn_sum[t5 + 1],rv_vl23);
}
t9+=(int)rv_vl23*2;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl28=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v29=f_load(&R[0][t7][t9][t5],256,rv_vl28);
bn_sum[t5]=f_red(rv_v29,bn_sum[t5],rv_vl28);
fv rv_v30=f_load(&R[0][t7][t9][t5 + 1],256,rv_vl28);
bn_sum[t5 + 1]=f_red(rv_v30,bn_sum[t5 + 1],rv_vl28);
}
t9+=(int)rv_vl28*1;
}
}
{
t9 = 0;
while(t9<=(15 - 1)){
size_t rv_vl31=f_vl((size_t)(((15 - 1)-t9)/2+1));
{
fv rv_v32=f_load(&R[0][t7 + 1][t9][t5],512,rv_vl31);
bn_sum[t5]=f_red(rv_v32,bn_sum[t5],rv_vl31);
fv rv_v33=f_load(&R[0][t7 + 1][t9][t5 + 1],512,rv_vl31);
bn_sum[t5 + 1]=f_red(rv_v33,bn_sum[t5 + 1],rv_vl31);
fv rv_v34=f_load(&R[0][t7 + 1][t9 + 1][t5],512,rv_vl31);
bn_sum[t5]=f_red(rv_v34,bn_sum[t5],rv_vl31);
fv rv_v35=f_load(&R[0][t7 + 1][t9 + 1][t5 + 1],512,rv_vl31);
bn_sum[t5 + 1]=f_red(rv_v35,bn_sum[t5 + 1],rv_vl31);
}
t9+=(int)rv_vl31*2;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl36=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v37=f_load(&R[0][t7 + 1][t9][t5],256,rv_vl36);
bn_sum[t5]=f_red(rv_v37,bn_sum[t5],rv_vl36);
fv rv_v38=f_load(&R[0][t7 + 1][t9][t5 + 1],256,rv_vl36);
bn_sum[t5 + 1]=f_red(rv_v38,bn_sum[t5 + 1],rv_vl36);
}
t9+=(int)rv_vl36*1;
}
}
{
t9 = 0;
while(t9<=(15 - 1)){
size_t rv_vl39=f_vl((size_t)(((15 - 1)-t9)/2+1));
{
fv rv_v40=f_load(&R[0][t7 + 2][t9][t5],512,rv_vl39);
bn_sum[t5]=f_red(rv_v40,bn_sum[t5],rv_vl39);
fv rv_v41=f_load(&R[0][t7 + 2][t9][t5 + 1],512,rv_vl39);
bn_sum[t5 + 1]=f_red(rv_v41,bn_sum[t5 + 1],rv_vl39);
fv rv_v42=f_load(&R[0][t7 + 2][t9 + 1][t5],512,rv_vl39);
bn_sum[t5]=f_red(rv_v42,bn_sum[t5],rv_vl39);
fv rv_v43=f_load(&R[0][t7 + 2][t9 + 1][t5 + 1],512,rv_vl39);
bn_sum[t5 + 1]=f_red(rv_v43,bn_sum[t5 + 1],rv_vl39);
}
t9+=(int)rv_vl39*2;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl44=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v45=f_load(&R[0][t7 + 2][t9][t5],256,rv_vl44);
bn_sum[t5]=f_red(rv_v45,bn_sum[t5],rv_vl44);
fv rv_v46=f_load(&R[0][t7 + 2][t9][t5 + 1],256,rv_vl44);
bn_sum[t5 + 1]=f_red(rv_v46,bn_sum[t5 + 1],rv_vl44);
}
t9+=(int)rv_vl44*1;
}
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= (15 - 1);t9 += 2){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7][t9 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region47_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7][t9][t5 + 1];
vr[2][0]=O[0][t7][t9 + 1][t5];
vr[3][0]=O[0][t7][t9 + 1][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region47_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region47_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region47_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region47_vl;z++) vr[3][0]+=vr[8][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7][t9][t5 + 1]=vr[1][0];
O[0][t7][t9 + 1][t5]=vr[2][0];
O[0][t7][t9 + 1][t5 + 1]=vr[3][0];
rv_region47_vl=1;
for(size_t z=0;z<rv_region47_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region47_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7][t9][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region47_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7][t9 + 1][t5]=vr[2][0];
for(size_t z=0;z<rv_region47_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[0][t7][t9 + 1][t5 + 1]=vr[3][0];
}
bn_sum[t5] += R[0][t7][t9][t5];
bn_sum[t5 + 1] += R[0][t7][t9][t5 + 1];
bn_sum[t5] += R[0][t7][t9 + 1][t5];
bn_sum[t5 + 1] += R[0][t7][t9 + 1][t5 + 1];
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region48_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7][t9][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region48_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region48_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region48_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region48_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region48_vl;z++) vr[1][0]+=vr[6][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7][t9][t5 + 1]=vr[1][0];
rv_region48_vl=1;
for(size_t z=0;z<rv_region48_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region48_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7][t9][t5 + 1]=vr[1][0];
}
bn_sum[t5] += R[0][t7][t9][t5];
bn_sum[t5 + 1] += R[0][t7][t9][t5 + 1];
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 2);t7 += 3){
for(t9 = 0;t9 <= (15 - 1);t9 += 2){
O[0][t7][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5] = bias[t5];
O[0][t7][t9 + 1][t5] = bias[t5];
O[0][t7 + 1][t9 + 1][t5] = bias[t5];
O[0][t7 + 2][t9 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region49_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7 + 1][t9][t5];
vr[2][0]=O[0][t7 + 2][t9][t5];
vr[3][0]=O[0][t7][t9 + 1][t5];
vr[4][0]=O[0][t7 + 1][t9 + 1][t5];
vr[5][0]=O[0][t7 + 2][t9 + 1][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[6][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[8][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region49_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region49_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region49_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region49_vl;z++) vr[5][0]+=vr[10][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7 + 1][t9][t5]=vr[1][0];
O[0][t7 + 2][t9][t5]=vr[2][0];
O[0][t7][t9 + 1][t5]=vr[3][0];
O[0][t7 + 1][t9 + 1][t5]=vr[4][0];
O[0][t7 + 2][t9 + 1][t5]=vr[5][0];
rv_region49_vl=1;
for(size_t z=0;z<rv_region49_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region49_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7 + 1][t9][t5]=vr[1][0];
for(size_t z=0;z<rv_region49_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7 + 2][t9][t5]=vr[2][0];
for(size_t z=0;z<rv_region49_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[0][t7][t9 + 1][t5]=vr[3][0];
for(size_t z=0;z<rv_region49_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[0][t7 + 1][t9 + 1][t5]=vr[4][0];
for(size_t z=0;z<rv_region49_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[0][t7 + 2][t9 + 1][t5]=vr[5][0];
}
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
O[0][t7 + 1][t9][t5] = bias[t5];
O[0][t7 + 2][t9][t5] = bias[t5];
{
long v_origin;
size_t rv_region50_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7 + 1][t9][t5];
vr[2][0]=O[0][t7 + 2][t9][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[5][z]=*(float*)((char*)(&I[0][(t7 + 1) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[3][z]=*(float*)((char*)(&I[0][(t7 + 2) + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region50_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region50_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region50_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region50_vl;z++) vr[2][0]+=vr[7][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7 + 1][t9][t5]=vr[1][0];
O[0][t7 + 2][t9][t5]=vr[2][0];
rv_region50_vl=1;
for(size_t z=0;z<rv_region50_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region50_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7 + 1][t9][t5]=vr[1][0];
for(size_t z=0;z<rv_region50_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[0][t7 + 2][t9][t5]=vr[2][0];
}
}
{
{
t9 = 0;
while(t9<=(15 - 1)){
size_t rv_vl51=f_vl((size_t)(((15 - 1)-t9)/2+1));
{
fv rv_v52=f_load(&R[0][t7][t9][t5],512,rv_vl51);
bn_sum[t5]=f_red(rv_v52,bn_sum[t5],rv_vl51);
fv rv_v53=f_load(&R[0][t7][t9 + 1][t5],512,rv_vl51);
bn_sum[t5]=f_red(rv_v53,bn_sum[t5],rv_vl51);
}
t9+=(int)rv_vl51*2;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl54=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v55=f_load(&R[0][t7][t9][t5],256,rv_vl54);
bn_sum[t5]=f_red(rv_v55,bn_sum[t5],rv_vl54);
}
t9+=(int)rv_vl54*1;
}
}
}
{
{
t9 = 0;
while(t9<=(15 - 1)){
size_t rv_vl56=f_vl((size_t)(((15 - 1)-t9)/2+1));
{
fv rv_v57=f_load(&R[0][t7 + 1][t9][t5],512,rv_vl56);
bn_sum[t5]=f_red(rv_v57,bn_sum[t5],rv_vl56);
fv rv_v58=f_load(&R[0][t7 + 1][t9 + 1][t5],512,rv_vl56);
bn_sum[t5]=f_red(rv_v58,bn_sum[t5],rv_vl56);
}
t9+=(int)rv_vl56*2;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl59=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v60=f_load(&R[0][t7 + 1][t9][t5],256,rv_vl59);
bn_sum[t5]=f_red(rv_v60,bn_sum[t5],rv_vl59);
}
t9+=(int)rv_vl59*1;
}
}
}
{
{
t9 = 0;
while(t9<=(15 - 1)){
size_t rv_vl61=f_vl((size_t)(((15 - 1)-t9)/2+1));
{
fv rv_v62=f_load(&R[0][t7 + 2][t9][t5],512,rv_vl61);
bn_sum[t5]=f_red(rv_v62,bn_sum[t5],rv_vl61);
fv rv_v63=f_load(&R[0][t7 + 2][t9 + 1][t5],512,rv_vl61);
bn_sum[t5]=f_red(rv_v63,bn_sum[t5],rv_vl61);
}
t9+=(int)rv_vl61*2;
}
}
{
t9 = t9;
while(t9<=(15)){
size_t rv_vl64=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v65=f_load(&R[0][t7 + 2][t9][t5],256,rv_vl64);
bn_sum[t5]=f_red(rv_v65,bn_sum[t5],rv_vl64);
}
t9+=(int)rv_vl64*1;
}
}
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 1);t9 += 2){
O[0][t7][t9][t5] = bias[t5];
O[0][t7][t9 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region66_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
vr[1][0]=O[0][t7][t9 + 1][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][((t9 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][((t9 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region66_vl;z++) vr[2][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[4][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][((t9 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region66_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region66_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region66_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region66_vl;z++) vr[1][0]+=vr[6][z];
}
O[0][t7][t9][t5]=vr[0][0];
O[0][t7][t9 + 1][t5]=vr[1][0];
rv_region66_vl=1;
for(size_t z=0;z<rv_region66_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region66_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[0][t7][t9 + 1][t5]=vr[1][0];
}
bn_sum[t5] += R[0][t7][t9][t5];
bn_sum[t5] += R[0][t7][t9 + 1][t5];
}
for(t9 = t9;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
{
long v_origin;
size_t rv_region67_vl=8;float vr[32][8];
vr[0][0]=O[0][t7][t9][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region67_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region67_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region67_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region67_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][t7][t9][t5]=vr[0][0];
rv_region67_vl=1;
for(size_t z=0;z<rv_region67_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 1);t5 += 2){
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 1);t7 += 2){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9 + 1][t11][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9 + 2][t11][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7][t9 + 1][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11 + 1][t5] = bias[t5];
O[t7][t9 + 2][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9 + 2][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region68_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11][t5 + 1];
vr[2][0]=O[t7 + 1][t9][t11][t5];
vr[3][0]=O[t7 + 1][t9][t11][t5 + 1];
vr[4][0]=O[t7][t9 + 1][t11][t5];
vr[5][0]=O[t7][t9 + 1][t11][t5 + 1];
vr[6][0]=O[t7 + 1][t9 + 1][t11][t5];
vr[7][0]=O[t7 + 1][t9 + 1][t11][t5 + 1];
vr[8][0]=O[t7][t9 + 2][t11][t5];
vr[9][0]=O[t7][t9 + 2][t11][t5 + 1];
vr[10][0]=O[t7 + 1][t9 + 2][t11][t5];
vr[11][0]=O[t7 + 1][t9 + 2][t11][t5 + 1];
vr[12][0]=O[t7][t9][t11 + 1][t5];
vr[13][0]=O[t7][t9][t11 + 1][t5 + 1];
vr[14][0]=O[t7 + 1][t9][t11 + 1][t5];
vr[15][0]=O[t7 + 1][t9][t11 + 1][t5 + 1];
vr[16][0]=O[t7][t9 + 1][t11 + 1][t5];
vr[17][0]=O[t7][t9 + 1][t11 + 1][t5 + 1];
vr[18][0]=O[t7 + 1][t9 + 1][t11 + 1][t5];
vr[19][0]=O[t7 + 1][t9 + 1][t11 + 1][t5 + 1];
vr[20][0]=O[t7][t9 + 2][t11 + 1][t5];
vr[21][0]=O[t7][t9 + 2][t11 + 1][t5 + 1];
vr[22][0]=O[t7 + 1][t9 + 2][t11 + 1][t5];
vr[23][0]=O[t7 + 1][t9 + 2][t11 + 1][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[23][0]+=vr[28][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[0][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[1][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[2][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[3][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[4][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[5][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[6][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[7][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[8][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[9][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[10][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[11][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[12][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[13][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[14][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[15][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[16][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[17][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[18][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[19][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[20][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[25][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[21][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[24][z]*vr[25][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[26][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region68_vl;z++) vr[27][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region68_vl;z++) vr[22][0]+=vr[28][z];
for(size_t z=0;z<rv_region68_vl;z++)vr[28][z]=vr[26][z]*vr[27][z];
for(size_t z=0;z<rv_region68_vl;z++) vr[23][0]+=vr[28][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11][t5 + 1]=vr[1][0];
O[t7 + 1][t9][t11][t5]=vr[2][0];
O[t7 + 1][t9][t11][t5 + 1]=vr[3][0];
O[t7][t9 + 1][t11][t5]=vr[4][0];
O[t7][t9 + 1][t11][t5 + 1]=vr[5][0];
O[t7 + 1][t9 + 1][t11][t5]=vr[6][0];
O[t7 + 1][t9 + 1][t11][t5 + 1]=vr[7][0];
O[t7][t9 + 2][t11][t5]=vr[8][0];
O[t7][t9 + 2][t11][t5 + 1]=vr[9][0];
O[t7 + 1][t9 + 2][t11][t5]=vr[10][0];
O[t7 + 1][t9 + 2][t11][t5 + 1]=vr[11][0];
O[t7][t9][t11 + 1][t5]=vr[12][0];
O[t7][t9][t11 + 1][t5 + 1]=vr[13][0];
O[t7 + 1][t9][t11 + 1][t5]=vr[14][0];
O[t7 + 1][t9][t11 + 1][t5 + 1]=vr[15][0];
O[t7][t9 + 1][t11 + 1][t5]=vr[16][0];
O[t7][t9 + 1][t11 + 1][t5 + 1]=vr[17][0];
O[t7 + 1][t9 + 1][t11 + 1][t5]=vr[18][0];
O[t7 + 1][t9 + 1][t11 + 1][t5 + 1]=vr[19][0];
O[t7][t9 + 2][t11 + 1][t5]=vr[20][0];
O[t7][t9 + 2][t11 + 1][t5 + 1]=vr[21][0];
O[t7 + 1][t9 + 2][t11 + 1][t5]=vr[22][0];
O[t7 + 1][t9 + 2][t11 + 1][t5 + 1]=vr[23][0];
rv_region68_vl=1;
for(size_t z=0;z<rv_region68_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7 + 1][t9][t11][t5]=vr[2][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7 + 1][t9][t11][t5 + 1]=vr[3][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[4][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7][t9 + 1][t11][t5 + 1]=vr[5][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t7 + 1][t9 + 1][t11][t5]=vr[6][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t7 + 1][t9 + 1][t11][t5 + 1]=vr[7][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[8][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[t7][t9 + 2][t11][t5 + 1]=vr[9][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[t7 + 1][t9 + 2][t11][t5]=vr[10][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[t7 + 1][t9 + 2][t11][t5 + 1]=vr[11][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
R[t7][t9][t11 + 1][t5]=vr[12][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
R[t7][t9][t11 + 1][t5 + 1]=vr[13][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[14][z]=vr[14][z]>0.0f?vr[14][z]:0.0f;
R[t7 + 1][t9][t11 + 1][t5]=vr[14][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[15][z]=vr[15][z]>0.0f?vr[15][z]:0.0f;
R[t7 + 1][t9][t11 + 1][t5 + 1]=vr[15][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[16][z]=vr[16][z]>0.0f?vr[16][z]:0.0f;
R[t7][t9 + 1][t11 + 1][t5]=vr[16][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[17][z]=vr[17][z]>0.0f?vr[17][z]:0.0f;
R[t7][t9 + 1][t11 + 1][t5 + 1]=vr[17][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[18][z]=vr[18][z]>0.0f?vr[18][z]:0.0f;
R[t7 + 1][t9 + 1][t11 + 1][t5]=vr[18][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[19][z]=vr[19][z]>0.0f?vr[19][z]:0.0f;
R[t7 + 1][t9 + 1][t11 + 1][t5 + 1]=vr[19][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[20][z]=vr[20][z]>0.0f?vr[20][z]:0.0f;
R[t7][t9 + 2][t11 + 1][t5]=vr[20][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[21][z]=vr[21][z]>0.0f?vr[21][z]:0.0f;
R[t7][t9 + 2][t11 + 1][t5 + 1]=vr[21][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[22][z]=vr[22][z]>0.0f?vr[22][z]:0.0f;
R[t7 + 1][t9 + 2][t11 + 1][t5]=vr[22][0];
for(size_t z=0;z<rv_region68_vl;z++)vr[23][z]=vr[23][z]>0.0f?vr[23][z]:0.0f;
R[t7 + 1][t9 + 2][t11 + 1][t5 + 1]=vr[23][0];
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9 + 1][t11][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9 + 2][t11][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region69_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11][t5 + 1];
vr[2][0]=O[t7 + 1][t9][t11][t5];
vr[3][0]=O[t7 + 1][t9][t11][t5 + 1];
vr[4][0]=O[t7][t9 + 1][t11][t5];
vr[5][0]=O[t7][t9 + 1][t11][t5 + 1];
vr[6][0]=O[t7 + 1][t9 + 1][t11][t5];
vr[7][0]=O[t7 + 1][t9 + 1][t11][t5 + 1];
vr[8][0]=O[t7][t9 + 2][t11][t5];
vr[9][0]=O[t7][t9 + 2][t11][t5 + 1];
vr[10][0]=O[t7 + 1][t9 + 2][t11][t5];
vr[11][0]=O[t7 + 1][t9 + 2][t11][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region69_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region69_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region69_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region69_vl;z++) vr[11][0]+=vr[16][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11][t5 + 1]=vr[1][0];
O[t7 + 1][t9][t11][t5]=vr[2][0];
O[t7 + 1][t9][t11][t5 + 1]=vr[3][0];
O[t7][t9 + 1][t11][t5]=vr[4][0];
O[t7][t9 + 1][t11][t5 + 1]=vr[5][0];
O[t7 + 1][t9 + 1][t11][t5]=vr[6][0];
O[t7 + 1][t9 + 1][t11][t5 + 1]=vr[7][0];
O[t7][t9 + 2][t11][t5]=vr[8][0];
O[t7][t9 + 2][t11][t5 + 1]=vr[9][0];
O[t7 + 1][t9 + 2][t11][t5]=vr[10][0];
O[t7 + 1][t9 + 2][t11][t5 + 1]=vr[11][0];
rv_region69_vl=1;
for(size_t z=0;z<rv_region69_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region69_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region69_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7 + 1][t9][t11][t5]=vr[2][0];
for(size_t z=0;z<rv_region69_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7 + 1][t9][t11][t5 + 1]=vr[3][0];
for(size_t z=0;z<rv_region69_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[4][0];
for(size_t z=0;z<rv_region69_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7][t9 + 1][t11][t5 + 1]=vr[5][0];
for(size_t z=0;z<rv_region69_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t7 + 1][t9 + 1][t11][t5]=vr[6][0];
for(size_t z=0;z<rv_region69_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t7 + 1][t9 + 1][t11][t5 + 1]=vr[7][0];
for(size_t z=0;z<rv_region69_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[8][0];
for(size_t z=0;z<rv_region69_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[t7][t9 + 2][t11][t5 + 1]=vr[9][0];
for(size_t z=0;z<rv_region69_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[t7 + 1][t9 + 2][t11][t5]=vr[10][0];
for(size_t z=0;z<rv_region69_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[t7 + 1][t9 + 2][t11][t5 + 1]=vr[11][0];
}
}
}
for(t9 = t9;t9 <= 15;t9++){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region70_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11][t5 + 1];
vr[2][0]=O[t7 + 1][t9][t11][t5];
vr[3][0]=O[t7 + 1][t9][t11][t5 + 1];
vr[4][0]=O[t7][t9][t11 + 1][t5];
vr[5][0]=O[t7][t9][t11 + 1][t5 + 1];
vr[6][0]=O[t7 + 1][t9][t11 + 1][t5];
vr[7][0]=O[t7 + 1][t9][t11 + 1][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[7][0]+=vr[12][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[0][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[1][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[2][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[3][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[4][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[5][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region70_vl;z++) vr[11][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region70_vl;z++) vr[6][0]+=vr[12][z];
for(size_t z=0;z<rv_region70_vl;z++)vr[12][z]=vr[10][z]*vr[11][z];
for(size_t z=0;z<rv_region70_vl;z++) vr[7][0]+=vr[12][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11][t5 + 1]=vr[1][0];
O[t7 + 1][t9][t11][t5]=vr[2][0];
O[t7 + 1][t9][t11][t5 + 1]=vr[3][0];
O[t7][t9][t11 + 1][t5]=vr[4][0];
O[t7][t9][t11 + 1][t5 + 1]=vr[5][0];
O[t7 + 1][t9][t11 + 1][t5]=vr[6][0];
O[t7 + 1][t9][t11 + 1][t5 + 1]=vr[7][0];
rv_region70_vl=1;
for(size_t z=0;z<rv_region70_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region70_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region70_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7 + 1][t9][t11][t5]=vr[2][0];
for(size_t z=0;z<rv_region70_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7 + 1][t9][t11][t5 + 1]=vr[3][0];
for(size_t z=0;z<rv_region70_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9][t11 + 1][t5]=vr[4][0];
for(size_t z=0;z<rv_region70_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7][t9][t11 + 1][t5 + 1]=vr[5][0];
for(size_t z=0;z<rv_region70_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t7 + 1][t9][t11 + 1][t5]=vr[6][0];
for(size_t z=0;z<rv_region70_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t7 + 1][t9][t11 + 1][t5 + 1]=vr[7][0];
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region71_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11][t5 + 1];
vr[2][0]=O[t7 + 1][t9][t11][t5];
vr[3][0]=O[t7 + 1][t9][t11][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region71_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region71_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region71_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region71_vl;z++) vr[3][0]+=vr[8][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11][t5 + 1]=vr[1][0];
O[t7 + 1][t9][t11][t5]=vr[2][0];
O[t7 + 1][t9][t11][t5 + 1]=vr[3][0];
rv_region71_vl=1;
for(size_t z=0;z<rv_region71_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region71_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region71_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7 + 1][t9][t11][t5]=vr[2][0];
for(size_t z=0;z<rv_region71_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7 + 1][t9][t11][t5 + 1]=vr[3][0];
}
}
}
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl72=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v73=f_load(&R[t7][t9][t11][t5],512,rv_vl72);
bn_sum[t5]=f_red(rv_v73,bn_sum[t5],rv_vl72);
fv rv_v74=f_load(&R[t7][t9][t11][t5 + 1],512,rv_vl72);
bn_sum[t5 + 1]=f_red(rv_v74,bn_sum[t5 + 1],rv_vl72);
fv rv_v75=f_load(&R[t7][t9][t11 + 1][t5],512,rv_vl72);
bn_sum[t5]=f_red(rv_v75,bn_sum[t5],rv_vl72);
fv rv_v76=f_load(&R[t7][t9][t11 + 1][t5 + 1],512,rv_vl72);
bn_sum[t5 + 1]=f_red(rv_v76,bn_sum[t5 + 1],rv_vl72);
}
t11+=(int)rv_vl72*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl77=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v78=f_load(&R[t7][t9][t11][t5],256,rv_vl77);
bn_sum[t5]=f_red(rv_v78,bn_sum[t5],rv_vl77);
fv rv_v79=f_load(&R[t7][t9][t11][t5 + 1],256,rv_vl77);
bn_sum[t5 + 1]=f_red(rv_v79,bn_sum[t5 + 1],rv_vl77);
}
t11+=(int)rv_vl77*1;
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl80=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v81=f_load(&R[t7][t9 + 1][t11][t5],512,rv_vl80);
bn_sum[t5]=f_red(rv_v81,bn_sum[t5],rv_vl80);
fv rv_v82=f_load(&R[t7][t9 + 1][t11][t5 + 1],512,rv_vl80);
bn_sum[t5 + 1]=f_red(rv_v82,bn_sum[t5 + 1],rv_vl80);
fv rv_v83=f_load(&R[t7][t9 + 1][t11 + 1][t5],512,rv_vl80);
bn_sum[t5]=f_red(rv_v83,bn_sum[t5],rv_vl80);
fv rv_v84=f_load(&R[t7][t9 + 1][t11 + 1][t5 + 1],512,rv_vl80);
bn_sum[t5 + 1]=f_red(rv_v84,bn_sum[t5 + 1],rv_vl80);
}
t11+=(int)rv_vl80*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl85=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v86=f_load(&R[t7][t9 + 1][t11][t5],256,rv_vl85);
bn_sum[t5]=f_red(rv_v86,bn_sum[t5],rv_vl85);
fv rv_v87=f_load(&R[t7][t9 + 1][t11][t5 + 1],256,rv_vl85);
bn_sum[t5 + 1]=f_red(rv_v87,bn_sum[t5 + 1],rv_vl85);
}
t11+=(int)rv_vl85*1;
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl88=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v89=f_load(&R[t7][t9 + 2][t11][t5],512,rv_vl88);
bn_sum[t5]=f_red(rv_v89,bn_sum[t5],rv_vl88);
fv rv_v90=f_load(&R[t7][t9 + 2][t11][t5 + 1],512,rv_vl88);
bn_sum[t5 + 1]=f_red(rv_v90,bn_sum[t5 + 1],rv_vl88);
fv rv_v91=f_load(&R[t7][t9 + 2][t11 + 1][t5],512,rv_vl88);
bn_sum[t5]=f_red(rv_v91,bn_sum[t5],rv_vl88);
fv rv_v92=f_load(&R[t7][t9 + 2][t11 + 1][t5 + 1],512,rv_vl88);
bn_sum[t5 + 1]=f_red(rv_v92,bn_sum[t5 + 1],rv_vl88);
}
t11+=(int)rv_vl88*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl93=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v94=f_load(&R[t7][t9 + 2][t11][t5],256,rv_vl93);
bn_sum[t5]=f_red(rv_v94,bn_sum[t5],rv_vl93);
fv rv_v95=f_load(&R[t7][t9 + 2][t11][t5 + 1],256,rv_vl93);
bn_sum[t5 + 1]=f_red(rv_v95,bn_sum[t5 + 1],rv_vl93);
}
t11+=(int)rv_vl93*1;
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl96=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v97=f_load(&R[t7][t9][t11][t5],512,rv_vl96);
bn_sum[t5]=f_red(rv_v97,bn_sum[t5],rv_vl96);
fv rv_v98=f_load(&R[t7][t9][t11][t5 + 1],512,rv_vl96);
bn_sum[t5 + 1]=f_red(rv_v98,bn_sum[t5 + 1],rv_vl96);
fv rv_v99=f_load(&R[t7][t9][t11 + 1][t5],512,rv_vl96);
bn_sum[t5]=f_red(rv_v99,bn_sum[t5],rv_vl96);
fv rv_v100=f_load(&R[t7][t9][t11 + 1][t5 + 1],512,rv_vl96);
bn_sum[t5 + 1]=f_red(rv_v100,bn_sum[t5 + 1],rv_vl96);
}
t11+=(int)rv_vl96*2;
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
}
t11+=(int)rv_vl101*1;
}
}
}
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl104=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v105=f_load(&R[t7 + 1][t9][t11][t5],512,rv_vl104);
bn_sum[t5]=f_red(rv_v105,bn_sum[t5],rv_vl104);
fv rv_v106=f_load(&R[t7 + 1][t9][t11][t5 + 1],512,rv_vl104);
bn_sum[t5 + 1]=f_red(rv_v106,bn_sum[t5 + 1],rv_vl104);
fv rv_v107=f_load(&R[t7 + 1][t9][t11 + 1][t5],512,rv_vl104);
bn_sum[t5]=f_red(rv_v107,bn_sum[t5],rv_vl104);
fv rv_v108=f_load(&R[t7 + 1][t9][t11 + 1][t5 + 1],512,rv_vl104);
bn_sum[t5 + 1]=f_red(rv_v108,bn_sum[t5 + 1],rv_vl104);
}
t11+=(int)rv_vl104*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl109=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v110=f_load(&R[t7 + 1][t9][t11][t5],256,rv_vl109);
bn_sum[t5]=f_red(rv_v110,bn_sum[t5],rv_vl109);
fv rv_v111=f_load(&R[t7 + 1][t9][t11][t5 + 1],256,rv_vl109);
bn_sum[t5 + 1]=f_red(rv_v111,bn_sum[t5 + 1],rv_vl109);
}
t11+=(int)rv_vl109*1;
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl112=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v113=f_load(&R[t7 + 1][t9 + 1][t11][t5],512,rv_vl112);
bn_sum[t5]=f_red(rv_v113,bn_sum[t5],rv_vl112);
fv rv_v114=f_load(&R[t7 + 1][t9 + 1][t11][t5 + 1],512,rv_vl112);
bn_sum[t5 + 1]=f_red(rv_v114,bn_sum[t5 + 1],rv_vl112);
fv rv_v115=f_load(&R[t7 + 1][t9 + 1][t11 + 1][t5],512,rv_vl112);
bn_sum[t5]=f_red(rv_v115,bn_sum[t5],rv_vl112);
fv rv_v116=f_load(&R[t7 + 1][t9 + 1][t11 + 1][t5 + 1],512,rv_vl112);
bn_sum[t5 + 1]=f_red(rv_v116,bn_sum[t5 + 1],rv_vl112);
}
t11+=(int)rv_vl112*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl117=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v118=f_load(&R[t7 + 1][t9 + 1][t11][t5],256,rv_vl117);
bn_sum[t5]=f_red(rv_v118,bn_sum[t5],rv_vl117);
fv rv_v119=f_load(&R[t7 + 1][t9 + 1][t11][t5 + 1],256,rv_vl117);
bn_sum[t5 + 1]=f_red(rv_v119,bn_sum[t5 + 1],rv_vl117);
}
t11+=(int)rv_vl117*1;
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl120=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v121=f_load(&R[t7 + 1][t9 + 2][t11][t5],512,rv_vl120);
bn_sum[t5]=f_red(rv_v121,bn_sum[t5],rv_vl120);
fv rv_v122=f_load(&R[t7 + 1][t9 + 2][t11][t5 + 1],512,rv_vl120);
bn_sum[t5 + 1]=f_red(rv_v122,bn_sum[t5 + 1],rv_vl120);
fv rv_v123=f_load(&R[t7 + 1][t9 + 2][t11 + 1][t5],512,rv_vl120);
bn_sum[t5]=f_red(rv_v123,bn_sum[t5],rv_vl120);
fv rv_v124=f_load(&R[t7 + 1][t9 + 2][t11 + 1][t5 + 1],512,rv_vl120);
bn_sum[t5 + 1]=f_red(rv_v124,bn_sum[t5 + 1],rv_vl120);
}
t11+=(int)rv_vl120*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl125=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v126=f_load(&R[t7 + 1][t9 + 2][t11][t5],256,rv_vl125);
bn_sum[t5]=f_red(rv_v126,bn_sum[t5],rv_vl125);
fv rv_v127=f_load(&R[t7 + 1][t9 + 2][t11][t5 + 1],256,rv_vl125);
bn_sum[t5 + 1]=f_red(rv_v127,bn_sum[t5 + 1],rv_vl125);
}
t11+=(int)rv_vl125*1;
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl128=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v129=f_load(&R[t7 + 1][t9][t11][t5],512,rv_vl128);
bn_sum[t5]=f_red(rv_v129,bn_sum[t5],rv_vl128);
fv rv_v130=f_load(&R[t7 + 1][t9][t11][t5 + 1],512,rv_vl128);
bn_sum[t5 + 1]=f_red(rv_v130,bn_sum[t5 + 1],rv_vl128);
fv rv_v131=f_load(&R[t7 + 1][t9][t11 + 1][t5],512,rv_vl128);
bn_sum[t5]=f_red(rv_v131,bn_sum[t5],rv_vl128);
fv rv_v132=f_load(&R[t7 + 1][t9][t11 + 1][t5 + 1],512,rv_vl128);
bn_sum[t5 + 1]=f_red(rv_v132,bn_sum[t5 + 1],rv_vl128);
}
t11+=(int)rv_vl128*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl133=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v134=f_load(&R[t7 + 1][t9][t11][t5],256,rv_vl133);
bn_sum[t5]=f_red(rv_v134,bn_sum[t5],rv_vl133);
fv rv_v135=f_load(&R[t7 + 1][t9][t11][t5 + 1],256,rv_vl133);
bn_sum[t5 + 1]=f_red(rv_v135,bn_sum[t5 + 1],rv_vl133);
}
t11+=(int)rv_vl133*1;
}
}
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7][t9 + 1][t11 + 1][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11 + 1][t5] = bias[t5];
O[t7][t9 + 2][t11 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region136_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11][t5 + 1];
vr[2][0]=O[t7][t9 + 1][t11][t5];
vr[3][0]=O[t7][t9 + 1][t11][t5 + 1];
vr[4][0]=O[t7][t9 + 2][t11][t5];
vr[5][0]=O[t7][t9 + 2][t11][t5 + 1];
vr[6][0]=O[t7][t9][t11 + 1][t5];
vr[7][0]=O[t7][t9][t11 + 1][t5 + 1];
vr[8][0]=O[t7][t9 + 1][t11 + 1][t5];
vr[9][0]=O[t7][t9 + 1][t11 + 1][t5 + 1];
vr[10][0]=O[t7][t9 + 2][t11 + 1][t5];
vr[11][0]=O[t7][t9 + 2][t11 + 1][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region136_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region136_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region136_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region136_vl;z++) vr[11][0]+=vr[16][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11][t5 + 1]=vr[1][0];
O[t7][t9 + 1][t11][t5]=vr[2][0];
O[t7][t9 + 1][t11][t5 + 1]=vr[3][0];
O[t7][t9 + 2][t11][t5]=vr[4][0];
O[t7][t9 + 2][t11][t5 + 1]=vr[5][0];
O[t7][t9][t11 + 1][t5]=vr[6][0];
O[t7][t9][t11 + 1][t5 + 1]=vr[7][0];
O[t7][t9 + 1][t11 + 1][t5]=vr[8][0];
O[t7][t9 + 1][t11 + 1][t5 + 1]=vr[9][0];
O[t7][t9 + 2][t11 + 1][t5]=vr[10][0];
O[t7][t9 + 2][t11 + 1][t5 + 1]=vr[11][0];
rv_region136_vl=1;
for(size_t z=0;z<rv_region136_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[2][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7][t9 + 1][t11][t5 + 1]=vr[3][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[4][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7][t9 + 2][t11][t5 + 1]=vr[5][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t7][t9][t11 + 1][t5]=vr[6][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t7][t9][t11 + 1][t5 + 1]=vr[7][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t7][t9 + 1][t11 + 1][t5]=vr[8][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[t7][t9 + 1][t11 + 1][t5 + 1]=vr[9][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[t7][t9 + 2][t11 + 1][t5]=vr[10][0];
for(size_t z=0;z<rv_region136_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[t7][t9 + 2][t11 + 1][t5 + 1]=vr[11][0];
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region137_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11][t5 + 1];
vr[2][0]=O[t7][t9 + 1][t11][t5];
vr[3][0]=O[t7][t9 + 1][t11][t5 + 1];
vr[4][0]=O[t7][t9 + 2][t11][t5];
vr[5][0]=O[t7][t9 + 2][t11][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region137_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region137_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region137_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region137_vl;z++) vr[5][0]+=vr[10][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11][t5 + 1]=vr[1][0];
O[t7][t9 + 1][t11][t5]=vr[2][0];
O[t7][t9 + 1][t11][t5 + 1]=vr[3][0];
O[t7][t9 + 2][t11][t5]=vr[4][0];
O[t7][t9 + 2][t11][t5 + 1]=vr[5][0];
rv_region137_vl=1;
for(size_t z=0;z<rv_region137_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region137_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region137_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[2][0];
for(size_t z=0;z<rv_region137_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7][t9 + 1][t11][t5 + 1]=vr[3][0];
for(size_t z=0;z<rv_region137_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[4][0];
for(size_t z=0;z<rv_region137_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7][t9 + 2][t11][t5 + 1]=vr[5][0];
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl138=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v139=f_load(&R[t7][t9][t11][t5],512,rv_vl138);
bn_sum[t5]=f_red(rv_v139,bn_sum[t5],rv_vl138);
fv rv_v140=f_load(&R[t7][t9][t11][t5 + 1],512,rv_vl138);
bn_sum[t5 + 1]=f_red(rv_v140,bn_sum[t5 + 1],rv_vl138);
fv rv_v141=f_load(&R[t7][t9][t11 + 1][t5],512,rv_vl138);
bn_sum[t5]=f_red(rv_v141,bn_sum[t5],rv_vl138);
fv rv_v142=f_load(&R[t7][t9][t11 + 1][t5 + 1],512,rv_vl138);
bn_sum[t5 + 1]=f_red(rv_v142,bn_sum[t5 + 1],rv_vl138);
}
t11+=(int)rv_vl138*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl143=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v144=f_load(&R[t7][t9][t11][t5],256,rv_vl143);
bn_sum[t5]=f_red(rv_v144,bn_sum[t5],rv_vl143);
fv rv_v145=f_load(&R[t7][t9][t11][t5 + 1],256,rv_vl143);
bn_sum[t5 + 1]=f_red(rv_v145,bn_sum[t5 + 1],rv_vl143);
}
t11+=(int)rv_vl143*1;
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl146=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v147=f_load(&R[t7][t9 + 1][t11][t5],512,rv_vl146);
bn_sum[t5]=f_red(rv_v147,bn_sum[t5],rv_vl146);
fv rv_v148=f_load(&R[t7][t9 + 1][t11][t5 + 1],512,rv_vl146);
bn_sum[t5 + 1]=f_red(rv_v148,bn_sum[t5 + 1],rv_vl146);
fv rv_v149=f_load(&R[t7][t9 + 1][t11 + 1][t5],512,rv_vl146);
bn_sum[t5]=f_red(rv_v149,bn_sum[t5],rv_vl146);
fv rv_v150=f_load(&R[t7][t9 + 1][t11 + 1][t5 + 1],512,rv_vl146);
bn_sum[t5 + 1]=f_red(rv_v150,bn_sum[t5 + 1],rv_vl146);
}
t11+=(int)rv_vl146*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl151=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v152=f_load(&R[t7][t9 + 1][t11][t5],256,rv_vl151);
bn_sum[t5]=f_red(rv_v152,bn_sum[t5],rv_vl151);
fv rv_v153=f_load(&R[t7][t9 + 1][t11][t5 + 1],256,rv_vl151);
bn_sum[t5 + 1]=f_red(rv_v153,bn_sum[t5 + 1],rv_vl151);
}
t11+=(int)rv_vl151*1;
}
}
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl154=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v155=f_load(&R[t7][t9 + 2][t11][t5],512,rv_vl154);
bn_sum[t5]=f_red(rv_v155,bn_sum[t5],rv_vl154);
fv rv_v156=f_load(&R[t7][t9 + 2][t11][t5 + 1],512,rv_vl154);
bn_sum[t5 + 1]=f_red(rv_v156,bn_sum[t5 + 1],rv_vl154);
fv rv_v157=f_load(&R[t7][t9 + 2][t11 + 1][t5],512,rv_vl154);
bn_sum[t5]=f_red(rv_v157,bn_sum[t5],rv_vl154);
fv rv_v158=f_load(&R[t7][t9 + 2][t11 + 1][t5 + 1],512,rv_vl154);
bn_sum[t5 + 1]=f_red(rv_v158,bn_sum[t5 + 1],rv_vl154);
}
t11+=(int)rv_vl154*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl159=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v160=f_load(&R[t7][t9 + 2][t11][t5],256,rv_vl159);
bn_sum[t5]=f_red(rv_v160,bn_sum[t5],rv_vl159);
fv rv_v161=f_load(&R[t7][t9 + 2][t11][t5 + 1],256,rv_vl159);
bn_sum[t5 + 1]=f_red(rv_v161,bn_sum[t5 + 1],rv_vl159);
}
t11+=(int)rv_vl159*1;
}
}
}
for(t9 = t9;t9 <= 15;t9++){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9][t11 + 1][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region162_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11][t5 + 1];
vr[2][0]=O[t7][t9][t11 + 1][t5];
vr[3][0]=O[t7][t9][t11 + 1][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region162_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region162_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region162_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region162_vl;z++) vr[3][0]+=vr[8][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11][t5 + 1]=vr[1][0];
O[t7][t9][t11 + 1][t5]=vr[2][0];
O[t7][t9][t11 + 1][t5 + 1]=vr[3][0];
rv_region162_vl=1;
for(size_t z=0;z<rv_region162_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region162_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11][t5 + 1]=vr[1][0];
for(size_t z=0;z<rv_region162_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9][t11 + 1][t5]=vr[2][0];
for(size_t z=0;z<rv_region162_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7][t9][t11 + 1][t5 + 1]=vr[3][0];
}
bn_sum[t5] += R[t7][t9][t11][t5];
bn_sum[t5 + 1] += R[t7][t9][t11][t5 + 1];
bn_sum[t5] += R[t7][t9][t11 + 1][t5];
bn_sum[t5 + 1] += R[t7][t9][t11 + 1][t5 + 1];
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11][t5 + 1] = bias[t5 + 1];
{
long v_origin;
size_t rv_region163_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11][t5 + 1];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region163_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region163_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region163_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region163_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region163_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region163_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region163_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region163_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region163_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region163_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region163_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region163_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region163_vl;z++) vr[1][0]+=vr[6][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11][t5 + 1]=vr[1][0];
rv_region163_vl=1;
for(size_t z=0;z<rv_region163_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region163_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11][t5 + 1]=vr[1][0];
}
bn_sum[t5] += R[t7][t9][t11][t5];
bn_sum[t5 + 1] += R[t7][t9][t11][t5 + 1];
}
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
{
for(t7 = max(1, 2 * t4);t7 <= (((2 * t4) + 1) - 1);t7 += 2){
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11][t5] = bias[t5];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9][t11 + 1][t5] = bias[t5];
O[t7][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7][t9 + 2][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region164_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7 + 1][t9][t11][t5];
vr[2][0]=O[t7][t9 + 1][t11][t5];
vr[3][0]=O[t7 + 1][t9 + 1][t11][t5];
vr[4][0]=O[t7][t9 + 2][t11][t5];
vr[5][0]=O[t7 + 1][t9 + 2][t11][t5];
vr[6][0]=O[t7][t9][t11 + 1][t5];
vr[7][0]=O[t7 + 1][t9][t11 + 1][t5];
vr[8][0]=O[t7][t9 + 1][t11 + 1][t5];
vr[9][0]=O[t7 + 1][t9 + 1][t11 + 1][t5];
vr[10][0]=O[t7][t9 + 2][t11 + 1][t5];
vr[11][0]=O[t7 + 1][t9 + 2][t11 + 1][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[11][0]+=vr[16][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[0][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[1][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[2][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[3][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[4][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[5][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[6][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[7][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[8][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[12][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[13][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[9][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[12][z]*vr[13][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[14][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region164_vl;z++) vr[15][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region164_vl;z++) vr[10][0]+=vr[16][z];
for(size_t z=0;z<rv_region164_vl;z++)vr[16][z]=vr[14][z]*vr[15][z];
for(size_t z=0;z<rv_region164_vl;z++) vr[11][0]+=vr[16][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7 + 1][t9][t11][t5]=vr[1][0];
O[t7][t9 + 1][t11][t5]=vr[2][0];
O[t7 + 1][t9 + 1][t11][t5]=vr[3][0];
O[t7][t9 + 2][t11][t5]=vr[4][0];
O[t7 + 1][t9 + 2][t11][t5]=vr[5][0];
O[t7][t9][t11 + 1][t5]=vr[6][0];
O[t7 + 1][t9][t11 + 1][t5]=vr[7][0];
O[t7][t9 + 1][t11 + 1][t5]=vr[8][0];
O[t7 + 1][t9 + 1][t11 + 1][t5]=vr[9][0];
O[t7][t9 + 2][t11 + 1][t5]=vr[10][0];
O[t7 + 1][t9 + 2][t11 + 1][t5]=vr[11][0];
rv_region164_vl=1;
for(size_t z=0;z<rv_region164_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region164_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7 + 1][t9][t11][t5]=vr[1][0];
for(size_t z=0;z<rv_region164_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[2][0];
for(size_t z=0;z<rv_region164_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7 + 1][t9 + 1][t11][t5]=vr[3][0];
for(size_t z=0;z<rv_region164_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[4][0];
for(size_t z=0;z<rv_region164_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7 + 1][t9 + 2][t11][t5]=vr[5][0];
for(size_t z=0;z<rv_region164_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
R[t7][t9][t11 + 1][t5]=vr[6][0];
for(size_t z=0;z<rv_region164_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
R[t7 + 1][t9][t11 + 1][t5]=vr[7][0];
for(size_t z=0;z<rv_region164_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
R[t7][t9 + 1][t11 + 1][t5]=vr[8][0];
for(size_t z=0;z<rv_region164_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
R[t7 + 1][t9 + 1][t11 + 1][t5]=vr[9][0];
for(size_t z=0;z<rv_region164_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
R[t7][t9 + 2][t11 + 1][t5]=vr[10][0];
for(size_t z=0;z<rv_region164_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
R[t7 + 1][t9 + 2][t11 + 1][t5]=vr[11][0];
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7 + 1][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7 + 1][t9 + 2][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region165_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7 + 1][t9][t11][t5];
vr[2][0]=O[t7][t9 + 1][t11][t5];
vr[3][0]=O[t7 + 1][t9 + 1][t11][t5];
vr[4][0]=O[t7][t9 + 2][t11][t5];
vr[5][0]=O[t7 + 1][t9 + 2][t11][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7 + 1][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region165_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region165_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region165_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region165_vl;z++) vr[5][0]+=vr[10][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7 + 1][t9][t11][t5]=vr[1][0];
O[t7][t9 + 1][t11][t5]=vr[2][0];
O[t7 + 1][t9 + 1][t11][t5]=vr[3][0];
O[t7][t9 + 2][t11][t5]=vr[4][0];
O[t7 + 1][t9 + 2][t11][t5]=vr[5][0];
rv_region165_vl=1;
for(size_t z=0;z<rv_region165_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region165_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7 + 1][t9][t11][t5]=vr[1][0];
for(size_t z=0;z<rv_region165_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[2][0];
for(size_t z=0;z<rv_region165_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7 + 1][t9 + 1][t11][t5]=vr[3][0];
for(size_t z=0;z<rv_region165_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[4][0];
for(size_t z=0;z<rv_region165_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7 + 1][t9 + 2][t11][t5]=vr[5][0];
}
}
}
for(t9 = t9;t9 <= 15;t9++){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5] = bias[t5];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7 + 1][t9][t11 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region166_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7 + 1][t9][t11][t5];
vr[2][0]=O[t7][t9][t11 + 1][t5];
vr[3][0]=O[t7 + 1][t9][t11 + 1][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[3][0]+=vr[8][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[0][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[1][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region166_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region166_vl;z++) vr[2][0]+=vr[8][z];
for(size_t z=0;z<rv_region166_vl;z++)vr[8][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region166_vl;z++) vr[3][0]+=vr[8][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7 + 1][t9][t11][t5]=vr[1][0];
O[t7][t9][t11 + 1][t5]=vr[2][0];
O[t7 + 1][t9][t11 + 1][t5]=vr[3][0];
rv_region166_vl=1;
for(size_t z=0;z<rv_region166_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region166_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7 + 1][t9][t11][t5]=vr[1][0];
for(size_t z=0;z<rv_region166_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9][t11 + 1][t5]=vr[2][0];
for(size_t z=0;z<rv_region166_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7 + 1][t9][t11 + 1][t5]=vr[3][0];
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7 + 1][t9][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region167_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7 + 1][t9][t11][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region167_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region167_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region167_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region167_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region167_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region167_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region167_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region167_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region167_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7 + 1][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region167_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region167_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region167_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region167_vl;z++) vr[1][0]+=vr[6][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7 + 1][t9][t11][t5]=vr[1][0];
rv_region167_vl=1;
for(size_t z=0;z<rv_region167_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region167_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7 + 1][t9][t11][t5]=vr[1][0];
}
}
}
{
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl168=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v169=f_load(&R[t7][t9][t11][t5],512,rv_vl168);
bn_sum[t5]=f_red(rv_v169,bn_sum[t5],rv_vl168);
fv rv_v170=f_load(&R[t7][t9][t11 + 1][t5],512,rv_vl168);
bn_sum[t5]=f_red(rv_v170,bn_sum[t5],rv_vl168);
}
t11+=(int)rv_vl168*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl171=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v172=f_load(&R[t7][t9][t11][t5],256,rv_vl171);
bn_sum[t5]=f_red(rv_v172,bn_sum[t5],rv_vl171);
}
t11+=(int)rv_vl171*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl173=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v174=f_load(&R[t7][t9 + 1][t11][t5],512,rv_vl173);
bn_sum[t5]=f_red(rv_v174,bn_sum[t5],rv_vl173);
fv rv_v175=f_load(&R[t7][t9 + 1][t11 + 1][t5],512,rv_vl173);
bn_sum[t5]=f_red(rv_v175,bn_sum[t5],rv_vl173);
}
t11+=(int)rv_vl173*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl176=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v177=f_load(&R[t7][t9 + 1][t11][t5],256,rv_vl176);
bn_sum[t5]=f_red(rv_v177,bn_sum[t5],rv_vl176);
}
t11+=(int)rv_vl176*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl178=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v179=f_load(&R[t7][t9 + 2][t11][t5],512,rv_vl178);
bn_sum[t5]=f_red(rv_v179,bn_sum[t5],rv_vl178);
fv rv_v180=f_load(&R[t7][t9 + 2][t11 + 1][t5],512,rv_vl178);
bn_sum[t5]=f_red(rv_v180,bn_sum[t5],rv_vl178);
}
t11+=(int)rv_vl178*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl181=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v182=f_load(&R[t7][t9 + 2][t11][t5],256,rv_vl181);
bn_sum[t5]=f_red(rv_v182,bn_sum[t5],rv_vl181);
}
t11+=(int)rv_vl181*1;
}
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl183=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v184=f_load(&R[t7][t9][t11][t5],512,rv_vl183);
bn_sum[t5]=f_red(rv_v184,bn_sum[t5],rv_vl183);
fv rv_v185=f_load(&R[t7][t9][t11 + 1][t5],512,rv_vl183);
bn_sum[t5]=f_red(rv_v185,bn_sum[t5],rv_vl183);
}
t11+=(int)rv_vl183*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl186=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v187=f_load(&R[t7][t9][t11][t5],256,rv_vl186);
bn_sum[t5]=f_red(rv_v187,bn_sum[t5],rv_vl186);
}
t11+=(int)rv_vl186*1;
}
}
}
}
}
{
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl188=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v189=f_load(&R[t7 + 1][t9][t11][t5],512,rv_vl188);
bn_sum[t5]=f_red(rv_v189,bn_sum[t5],rv_vl188);
fv rv_v190=f_load(&R[t7 + 1][t9][t11 + 1][t5],512,rv_vl188);
bn_sum[t5]=f_red(rv_v190,bn_sum[t5],rv_vl188);
}
t11+=(int)rv_vl188*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl191=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v192=f_load(&R[t7 + 1][t9][t11][t5],256,rv_vl191);
bn_sum[t5]=f_red(rv_v192,bn_sum[t5],rv_vl191);
}
t11+=(int)rv_vl191*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl193=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v194=f_load(&R[t7 + 1][t9 + 1][t11][t5],512,rv_vl193);
bn_sum[t5]=f_red(rv_v194,bn_sum[t5],rv_vl193);
fv rv_v195=f_load(&R[t7 + 1][t9 + 1][t11 + 1][t5],512,rv_vl193);
bn_sum[t5]=f_red(rv_v195,bn_sum[t5],rv_vl193);
}
t11+=(int)rv_vl193*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl196=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v197=f_load(&R[t7 + 1][t9 + 1][t11][t5],256,rv_vl196);
bn_sum[t5]=f_red(rv_v197,bn_sum[t5],rv_vl196);
}
t11+=(int)rv_vl196*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl198=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v199=f_load(&R[t7 + 1][t9 + 2][t11][t5],512,rv_vl198);
bn_sum[t5]=f_red(rv_v199,bn_sum[t5],rv_vl198);
fv rv_v200=f_load(&R[t7 + 1][t9 + 2][t11 + 1][t5],512,rv_vl198);
bn_sum[t5]=f_red(rv_v200,bn_sum[t5],rv_vl198);
}
t11+=(int)rv_vl198*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl201=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v202=f_load(&R[t7 + 1][t9 + 2][t11][t5],256,rv_vl201);
bn_sum[t5]=f_red(rv_v202,bn_sum[t5],rv_vl201);
}
t11+=(int)rv_vl201*1;
}
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl203=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v204=f_load(&R[t7 + 1][t9][t11][t5],512,rv_vl203);
bn_sum[t5]=f_red(rv_v204,bn_sum[t5],rv_vl203);
fv rv_v205=f_load(&R[t7 + 1][t9][t11 + 1][t5],512,rv_vl203);
bn_sum[t5]=f_red(rv_v205,bn_sum[t5],rv_vl203);
}
t11+=(int)rv_vl203*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl206=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v207=f_load(&R[t7 + 1][t9][t11][t5],256,rv_vl206);
bn_sum[t5]=f_red(rv_v207,bn_sum[t5],rv_vl206);
}
t11+=(int)rv_vl206*1;
}
}
}
}
}
}
for(t7 = t7;t7 <= ((2 * t4) + 1);t7++){
{
for(t9 = 0;t9 <= (15 - 2);t9 += 3){
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
O[t7][t9][t11 + 1][t5] = bias[t5];
O[t7][t9 + 1][t11 + 1][t5] = bias[t5];
O[t7][t9 + 2][t11 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region208_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9 + 1][t11][t5];
vr[2][0]=O[t7][t9 + 2][t11][t5];
vr[3][0]=O[t7][t9][t11 + 1][t5];
vr[4][0]=O[t7][t9 + 1][t11 + 1][t5];
vr[5][0]=O[t7][t9 + 2][t11 + 1][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[5][0]+=vr[10][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[0][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[1][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[2][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[7][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[3][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[6][z]*vr[7][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region208_vl;z++) vr[9][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region208_vl;z++) vr[4][0]+=vr[10][z];
for(size_t z=0;z<rv_region208_vl;z++)vr[10][z]=vr[8][z]*vr[9][z];
for(size_t z=0;z<rv_region208_vl;z++) vr[5][0]+=vr[10][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9 + 1][t11][t5]=vr[1][0];
O[t7][t9 + 2][t11][t5]=vr[2][0];
O[t7][t9][t11 + 1][t5]=vr[3][0];
O[t7][t9 + 1][t11 + 1][t5]=vr[4][0];
O[t7][t9 + 2][t11 + 1][t5]=vr[5][0];
rv_region208_vl=1;
for(size_t z=0;z<rv_region208_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region208_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[1][0];
for(size_t z=0;z<rv_region208_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[2][0];
for(size_t z=0;z<rv_region208_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
R[t7][t9][t11 + 1][t5]=vr[3][0];
for(size_t z=0;z<rv_region208_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
R[t7][t9 + 1][t11 + 1][t5]=vr[4][0];
for(size_t z=0;z<rv_region208_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
R[t7][t9 + 2][t11 + 1][t5]=vr[5][0];
}
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9 + 1][t11][t5] = bias[t5];
O[t7][t9 + 2][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region209_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9 + 1][t11][t5];
vr[2][0]=O[t7][t9 + 2][t11][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[2][0]+=vr[7][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[5][z]=*(float*)((char*)(&I[t7][(t9 + 1) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[6][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[0][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[5][z]*vr[6][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[3][z]=*(float*)((char*)(&I[t7][(t9 + 2) + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region209_vl;z++) vr[4][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region209_vl;z++) vr[1][0]+=vr[7][z];
for(size_t z=0;z<rv_region209_vl;z++)vr[7][z]=vr[3][z]*vr[4][z];
for(size_t z=0;z<rv_region209_vl;z++) vr[2][0]+=vr[7][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9 + 1][t11][t5]=vr[1][0];
O[t7][t9 + 2][t11][t5]=vr[2][0];
rv_region209_vl=1;
for(size_t z=0;z<rv_region209_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region209_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9 + 1][t11][t5]=vr[1][0];
for(size_t z=0;z<rv_region209_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
R[t7][t9 + 2][t11][t5]=vr[2][0];
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl210=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v211=f_load(&R[t7][t9][t11][t5],512,rv_vl210);
bn_sum[t5]=f_red(rv_v211,bn_sum[t5],rv_vl210);
fv rv_v212=f_load(&R[t7][t9][t11 + 1][t5],512,rv_vl210);
bn_sum[t5]=f_red(rv_v212,bn_sum[t5],rv_vl210);
}
t11+=(int)rv_vl210*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl213=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v214=f_load(&R[t7][t9][t11][t5],256,rv_vl213);
bn_sum[t5]=f_red(rv_v214,bn_sum[t5],rv_vl213);
}
t11+=(int)rv_vl213*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl215=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v216=f_load(&R[t7][t9 + 1][t11][t5],512,rv_vl215);
bn_sum[t5]=f_red(rv_v216,bn_sum[t5],rv_vl215);
fv rv_v217=f_load(&R[t7][t9 + 1][t11 + 1][t5],512,rv_vl215);
bn_sum[t5]=f_red(rv_v217,bn_sum[t5],rv_vl215);
}
t11+=(int)rv_vl215*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl218=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v219=f_load(&R[t7][t9 + 1][t11][t5],256,rv_vl218);
bn_sum[t5]=f_red(rv_v219,bn_sum[t5],rv_vl218);
}
t11+=(int)rv_vl218*1;
}
}
}
{
{
t11 = 0;
while(t11<=(15 - 1)){
size_t rv_vl220=f_vl((size_t)(((15 - 1)-t11)/2+1));
{
fv rv_v221=f_load(&R[t7][t9 + 2][t11][t5],512,rv_vl220);
bn_sum[t5]=f_red(rv_v221,bn_sum[t5],rv_vl220);
fv rv_v222=f_load(&R[t7][t9 + 2][t11 + 1][t5],512,rv_vl220);
bn_sum[t5]=f_red(rv_v222,bn_sum[t5],rv_vl220);
}
t11+=(int)rv_vl220*2;
}
}
{
t11 = t11;
while(t11<=(15)){
size_t rv_vl223=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v224=f_load(&R[t7][t9 + 2][t11][t5],256,rv_vl223);
bn_sum[t5]=f_red(rv_v224,bn_sum[t5],rv_vl223);
}
t11+=(int)rv_vl223*1;
}
}
}
}
for(t9 = t9;t9 <= 15;t9++){
{
for(t11 = 0;t11 <= (15 - 1);t11 += 2){
O[t7][t9][t11][t5] = bias[t5];
O[t7][t9][t11 + 1][t5] = bias[t5];
{
long v_origin;
size_t rv_region225_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
vr[1][0]=O[t7][t9][t11 + 1][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region225_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region225_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region225_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][((t11 + 1) - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region225_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region225_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region225_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][((t11 + 1) - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region225_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region225_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[1][0]+=vr[6][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region225_vl;z++) vr[2][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[3][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[2][z]*vr[3][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[4][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][((t11 + 1) - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region225_vl;z++) vr[5][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region225_vl;z++) vr[0][0]+=vr[6][z];
for(size_t z=0;z<rv_region225_vl;z++)vr[6][z]=vr[4][z]*vr[5][z];
for(size_t z=0;z<rv_region225_vl;z++) vr[1][0]+=vr[6][z];
}
O[t7][t9][t11][t5]=vr[0][0];
O[t7][t9][t11 + 1][t5]=vr[1][0];
rv_region225_vl=1;
for(size_t z=0;z<rv_region225_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region225_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
R[t7][t9][t11 + 1][t5]=vr[1][0];
}
bn_sum[t5] += R[t7][t9][t11][t5];
bn_sum[t5] += R[t7][t9][t11 + 1][t5];
}
for(t11 = t11;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region226_vl=8;float vr[32][8];
vr[0][0]=O[t7][t9][t11][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region226_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region226_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region226_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region226_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region226_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region226_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region226_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region226_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region226_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region226_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region226_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region226_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region226_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region226_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region226_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region226_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region226_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region226_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region226_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region226_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region226_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region226_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region226_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region226_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region226_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region226_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region226_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region226_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region226_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region226_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region226_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region226_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=8){
for(size_t z=0;z<rv_region226_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region226_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region226_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region226_vl;z++) vr[0][0]+=vr[5][z];
}
O[t7][t9][t11][t5]=vr[0][0];
rv_region226_vl=1;
for(size_t z=0;z<rv_region226_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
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
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl227=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v228=f_load(&bn_sum[t5],4,rv_vl227);
fv rv_v229=f_splat((float)(1.0f / 8192),rv_vl227);
fv rv_v230=f_mul(rv_v228,rv_v229,rv_vl227);
f_store(&bn_mean[t5],4,rv_v230,rv_vl227);
}
t5+=(int)rv_vl227*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl231=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v232=f_splat((float)(1.0f - 0.1f),rv_vl231);
fv rv_v233=f_load(&bn_running_mean[t5],4,rv_vl231);
fv rv_v234=f_mul(rv_v232,rv_v233,rv_vl231);
fv rv_v235=f_splat((float)(0.1f),rv_vl231);
fv rv_v236=f_load(&bn_mean[t5],4,rv_vl231);
fv rv_v237=f_mul(rv_v235,rv_v236,rv_vl231);
fv rv_v238=f_add(rv_v234,rv_v237,rv_vl231);
f_store(&bn_running_mean[t5],4,rv_v238,rv_vl231);
}
t5+=(int)rv_vl231*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 28);t5 += 29){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region239_vl=8;float vr[32][8];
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
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 1])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 1]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 2])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 2]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 3])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 3]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 4])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 4]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 5])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 6])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 6]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 7])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 7]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 8])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 8]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 9])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 9]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 10])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 10]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 11])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 11]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 12])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 12]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 13])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 13]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 14])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 14]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 15])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 15]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 16])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 16]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 17])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 17]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 18])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 18]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 19])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 19]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 20])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 20]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 21])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 21]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 22])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 22]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 23])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 23]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 24])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 24]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 25])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 25]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 26])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 26]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 27])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[26][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 27]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5 + 28])+z*(256));
for(size_t z=0;z<rv_region239_vl;z++) vr[27][0]+=vr[31][z];
for(size_t z=0;z<rv_region239_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 28]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region239_vl;z++) vr[28][0]+=vr[31][z];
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
size_t rv_region240_vl=8;float vr[32][8];
vr[0][0]=bn_sqsum[t5];
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=8){
for(size_t z=0;z<rv_region240_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5])+z*(256));
for(size_t z=0;z<rv_region240_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region240_vl;z++) vr[0][0]+=vr[3][z];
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
size_t rv_vl241=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v242=f_load(&bn_sqsum[t5],4,rv_vl241);
fv rv_v243=f_splat((float)(1.0f / 8192),rv_vl241);
fv rv_v244=f_mul(rv_v242,rv_v243,rv_vl241);
f_store(&bn_var[t5],4,rv_v244,rv_vl241);
}
t5+=(int)rv_vl241*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl245=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v246=f_load(&R[0][0][0][t5],4,rv_vl245);
fv rv_v247=f_load(&bn_mean[t5],4,rv_vl245);
fv rv_v248=f_sub(rv_v246,rv_v247,rv_vl245);
fv rv_v249=f_load(&bn_invstd[0][t5],4,rv_vl245);
fv rv_v250=f_mul(rv_v248,rv_v249,rv_vl245);
f_store(&Xnorm[0][0][0][t5],4,rv_v250,rv_vl245);
}
t5+=(int)rv_vl245*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl251=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v252=f_load(&bn_gamma[t5],4,rv_vl251);
fv rv_v253=f_load(&Xnorm[0][0][0][t5],4,rv_vl251);
fv rv_v254=f_mul(rv_v252,rv_v253,rv_vl251);
fv rv_v255=f_load(&bn_beta[t5],4,rv_vl251);
fv rv_v256=f_add(rv_v254,rv_v255,rv_vl251);
f_store(&Y[0][0][0][t5],4,rv_v256,rv_vl251);
}
t5+=(int)rv_vl251*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl257=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v258=f_splat((float)(1.0f - 0.1f),rv_vl257);
fv rv_v259=f_load(&bn_running_var[t5],4,rv_vl257);
fv rv_v260=f_mul(rv_v258,rv_v259,rv_vl257);
fv rv_v261=f_splat((float)(0.1f),rv_vl257);
fv rv_v262=f_load(&bn_var[t5],4,rv_vl257);
fv rv_v263=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl257);
fv rv_v264=f_mul(rv_v262,rv_v263,rv_vl257);
fv rv_v265=f_mul(rv_v261,rv_v264,rv_vl257);
fv rv_v266=f_add(rv_v260,rv_v265,rv_vl257);
f_store(&bn_running_var[t5],4,rv_v266,rv_vl257);
}
t5+=(int)rv_vl257*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl267=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v268=f_load(&R[0][0][t7 - 30][t5],256,rv_vl267);
fv rv_v269=f_splat((float)(bn_mean[t5]),rv_vl267);
fv rv_v270=f_sub(rv_v268,rv_v269,rv_vl267);
fv rv_v271=f_splat((float)(bn_invstd[0][t5]),rv_vl267);
fv rv_v272=f_mul(rv_v270,rv_v271,rv_vl267);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v272,rv_vl267);
fv rv_v273=f_splat((float)(bn_gamma[t5]),rv_vl267);
fv rv_v274=f_mul(rv_v273,rv_v272,rv_vl267);
fv rv_v275=f_splat((float)(bn_beta[t5]),rv_vl267);
fv rv_v276=f_add(rv_v274,rv_v275,rv_vl267);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v276,rv_vl267);
}
t7+=(int)rv_vl267*1;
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
size_t rv_vl277=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v278=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl277);
fv rv_v279=f_splat((float)(bn_mean[t5]),rv_vl277);
fv rv_v280=f_sub(rv_v278,rv_v279,rv_vl277);
fv rv_v281=f_splat((float)(bn_invstd[0][t5]),rv_vl277);
fv rv_v282=f_mul(rv_v280,rv_v281,rv_vl277);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v282,rv_vl277);
fv rv_v283=f_splat((float)(bn_gamma[t5]),rv_vl277);
fv rv_v284=f_mul(rv_v283,rv_v282,rv_vl277);
fv rv_v285=f_splat((float)(bn_beta[t5]),rv_vl277);
fv rv_v286=f_add(rv_v284,rv_v285,rv_vl277);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v286,rv_vl277);
}
t9+=(int)rv_vl277*1;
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
size_t rv_vl287=f_vl((size_t)(((37)-t9)/1+1));
{
fv rv_v288=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl287);
fv rv_v289=f_splat((float)(bn_mean[t5]),rv_vl287);
fv rv_v290=f_sub(rv_v288,rv_v289,rv_vl287);
fv rv_v291=f_splat((float)(bn_invstd[0][t5]),rv_vl287);
fv rv_v292=f_mul(rv_v290,rv_v291,rv_vl287);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v292,rv_vl287);
fv rv_v293=f_splat((float)(bn_gamma[t5]),rv_vl287);
fv rv_v294=f_mul(rv_v293,rv_v292,rv_vl287);
fv rv_v295=f_splat((float)(bn_beta[t5]),rv_vl287);
fv rv_v296=f_add(rv_v294,rv_v295,rv_vl287);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v296,rv_vl287);
}
t9+=(int)rv_vl287*1;
}
}
{
t9 = 38;
while(t9<=(45)){
size_t rv_vl297=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v298=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl297);
fv rv_v299=f_splat((float)(bn_mean[t5]),rv_vl297);
fv rv_v300=f_sub(rv_v298,rv_v299,rv_vl297);
fv rv_v301=f_splat((float)(bn_invstd[0][t5]),rv_vl297);
fv rv_v302=f_mul(rv_v300,rv_v301,rv_vl297);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v302,rv_vl297);
fv rv_v303=f_splat((float)(bn_gamma[t5]),rv_vl297);
fv rv_v304=f_mul(rv_v303,rv_v302,rv_vl297);
fv rv_v305=f_splat((float)(bn_beta[t5]),rv_vl297);
fv rv_v306=f_add(rv_v304,rv_v305,rv_vl297);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v306,rv_vl297);
fv rv_v307=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl297);
fv rv_v308=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl297);
mv rv_v309=f_ge(rv_v307,rv_v308,rv_vl297);
fv rv_v310=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl297);
mv rv_v311=f_ge(rv_v307,rv_v310,rv_vl297);
mv rv_v312=m_and(rv_v309,rv_v311,rv_vl297);
fv rv_v313=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl297);
mv rv_v314=f_ge(rv_v307,rv_v313,rv_vl297);
mv rv_v315=m_and(rv_v312,rv_v314,rv_vl297);
iv rv_v316=i_splat((int32_t)(0),rv_vl297);
mv rv_v317=f_ge(rv_v308,rv_v310,rv_vl297);
mv rv_v318=f_ge(rv_v308,rv_v313,rv_vl297);
mv rv_v319=m_and(rv_v317,rv_v318,rv_vl297);
iv rv_v320=i_splat((int32_t)(2),rv_vl297);
mv rv_v321=f_ge(rv_v310,rv_v313,rv_vl297);
iv rv_v322=i_splat((int32_t)(1),rv_vl297);
iv rv_v323=i_splat((int32_t)(3),rv_vl297);
iv rv_v324=i_sel(rv_v323,rv_v322,rv_v321,rv_vl297);
iv rv_v325=i_sel(rv_v324,rv_v320,rv_v319,rv_vl297);
iv rv_v326=i_sel(rv_v325,rv_v316,rv_v315,rv_vl297);
i_store(&PoolIdx[0][t7 - 38][t9 - 38][t5],256,rv_v326,rv_vl297);
fv rv_v327=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl297);
fv rv_v328=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl297);
mv rv_v329=f_ge(rv_v327,rv_v328,rv_vl297);
fv rv_v330=f_sel(rv_v328,rv_v327,rv_v329,rv_vl297);
fv rv_v331=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl297);
fv rv_v332=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl297);
mv rv_v333=f_ge(rv_v331,rv_v332,rv_vl297);
fv rv_v334=f_sel(rv_v332,rv_v331,rv_v333,rv_vl297);
mv rv_v335=f_ge(rv_v330,rv_v334,rv_vl297);
fv rv_v336=f_sel(rv_v334,rv_v330,rv_v335,rv_vl297);
f_store(&P[0][t7 - 38][t9 - 38][t5],256,rv_v336,rv_vl297);
}
t9+=(int)rv_vl297*1;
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
size_t rv_vl337=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v338=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl337);
fv rv_v339=f_splat((float)(bn_mean[t5]),rv_vl337);
fv rv_v340=f_sub(rv_v338,rv_v339,rv_vl337);
fv rv_v341=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl337);
fv rv_v342=f_mul(rv_v340,rv_v341,rv_vl337);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v342,rv_vl337);
fv rv_v343=f_splat((float)(bn_gamma[t5]),rv_vl337);
fv rv_v344=f_mul(rv_v343,rv_v342,rv_vl337);
fv rv_v345=f_splat((float)(bn_beta[t5]),rv_vl337);
fv rv_v346=f_add(rv_v344,rv_v345,rv_vl337);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v346,rv_vl337);
}
t11+=(int)rv_vl337*1;
}
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(37)){
size_t rv_vl347=f_vl((size_t)(((37)-t11)/1+1));
{
fv rv_v348=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl347);
fv rv_v349=f_splat((float)(bn_mean[t5]),rv_vl347);
fv rv_v350=f_sub(rv_v348,rv_v349,rv_vl347);
fv rv_v351=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl347);
fv rv_v352=f_mul(rv_v350,rv_v351,rv_vl347);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v352,rv_vl347);
fv rv_v353=f_splat((float)(bn_gamma[t5]),rv_vl347);
fv rv_v354=f_mul(rv_v353,rv_v352,rv_vl347);
fv rv_v355=f_splat((float)(bn_beta[t5]),rv_vl347);
fv rv_v356=f_add(rv_v354,rv_v355,rv_vl347);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v356,rv_vl347);
}
t11+=(int)rv_vl347*1;
}
}
{
t11 = 38;
while(t11<=(45)){
size_t rv_vl357=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v358=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl357);
fv rv_v359=f_splat((float)(bn_mean[t5]),rv_vl357);
fv rv_v360=f_sub(rv_v358,rv_v359,rv_vl357);
fv rv_v361=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl357);
fv rv_v362=f_mul(rv_v360,rv_v361,rv_vl357);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v362,rv_vl357);
fv rv_v363=f_splat((float)(bn_gamma[t5]),rv_vl357);
fv rv_v364=f_mul(rv_v363,rv_v362,rv_vl357);
fv rv_v365=f_splat((float)(bn_beta[t5]),rv_vl357);
fv rv_v366=f_add(rv_v364,rv_v365,rv_vl357);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v366,rv_vl357);
fv rv_v367=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl357);
fv rv_v368=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl357);
mv rv_v369=f_ge(rv_v367,rv_v368,rv_vl357);
fv rv_v370=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl357);
mv rv_v371=f_ge(rv_v367,rv_v370,rv_vl357);
mv rv_v372=m_and(rv_v369,rv_v371,rv_vl357);
fv rv_v373=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl357);
mv rv_v374=f_ge(rv_v367,rv_v373,rv_vl357);
mv rv_v375=m_and(rv_v372,rv_v374,rv_vl357);
iv rv_v376=i_splat((int32_t)(0),rv_vl357);
mv rv_v377=f_ge(rv_v368,rv_v370,rv_vl357);
mv rv_v378=f_ge(rv_v368,rv_v373,rv_vl357);
mv rv_v379=m_and(rv_v377,rv_v378,rv_vl357);
iv rv_v380=i_splat((int32_t)(2),rv_vl357);
mv rv_v381=f_ge(rv_v370,rv_v373,rv_vl357);
iv rv_v382=i_splat((int32_t)(1),rv_vl357);
iv rv_v383=i_splat((int32_t)(3),rv_vl357);
iv rv_v384=i_sel(rv_v383,rv_v382,rv_v381,rv_vl357);
iv rv_v385=i_sel(rv_v384,rv_v380,rv_v379,rv_vl357);
iv rv_v386=i_sel(rv_v385,rv_v376,rv_v375,rv_vl357);
i_store(&PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v386,rv_vl357);
fv rv_v387=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl357);
fv rv_v388=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl357);
mv rv_v389=f_ge(rv_v387,rv_v388,rv_vl357);
fv rv_v390=f_sel(rv_v388,rv_v387,rv_v389,rv_vl357);
fv rv_v391=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl357);
fv rv_v392=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl357);
mv rv_v393=f_ge(rv_v391,rv_v392,rv_vl357);
fv rv_v394=f_sel(rv_v392,rv_v391,rv_v393,rv_vl357);
mv rv_v395=f_ge(rv_v390,rv_v394,rv_vl357);
fv rv_v396=f_sel(rv_v394,rv_v390,rv_v395,rv_vl357);
f_store(&P[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v396,rv_vl357);
}
t11+=(int)rv_vl357*1;
}
}
}
}
}
}
}
}
}

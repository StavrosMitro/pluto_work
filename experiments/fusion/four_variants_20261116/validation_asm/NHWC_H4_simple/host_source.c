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
size_t rv_region5_vl=16;float vr[32][16];
vr[0][0]=O[0][0][0][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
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
size_t rv_region6_vl=16;float vr[32][16];
vr[0][0]=O[0][0][0][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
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
size_t rv_region9_vl=16;float vr[32][16];
vr[0][0]=O[0][0][0][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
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
size_t rv_region14_vl=16;float vr[32][16];
vr[0][0]=O[0][0][t7][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 0][(t7 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 1][(t7 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0 + 2][(t7 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region14_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region14_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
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
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
O[0][t7][t9][t5] = bias[t5];
{
long v_origin;
size_t rv_region15_vl=16;float vr[32][16];
vr[0][0]=O[0][t7][t9][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region15_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region15_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region15_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 0)][(t9 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region15_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region15_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region15_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 1)][(t9 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region15_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region15_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region15_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7 + (0 + 2)][(t9 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region15_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region15_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region15_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][t7][t9][t5]=vr[0][0];
rv_region15_vl=1;
for(size_t z=0;z<rv_region15_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[0][t7][t9][t5]=vr[0][0];
}
bn_sum[t5] += R[0][t7][t9][t5];
}
}
}
}
for(t4 = 0;t4 <= 15;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
for(t9 = 0;t9 <= 15;t9++){
for(t11 = 0;t11 <= 15;t11++){
O[t7][t9][t11][t5] = bias[t5];
{
long v_origin;
size_t rv_region16_vl=16;float vr[32][16];
vr[0][0]=O[t7][t9][t11][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region16_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region16_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region16_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 0)][(t11 - (2 * (0 + 0))) + ((2 * (0 + 0)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 0][((-2) * (0 + 0)) + ((2 * (0 + 0)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region16_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region16_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region16_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 1)][(t11 - (2 * (0 + 1))) + ((2 * (0 + 1)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 1][((-2) * (0 + 1)) + ((2 * (0 + 1)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region16_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 0)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 0)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region16_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 1)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 1)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region16_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9 + (0 + 2)][(t11 - (2 * (0 + 2))) + ((2 * (0 + 2)) + 2)][v_origin])+z*(4));
for(size_t z=0;z<rv_region16_vl;z++) vr[2][z]=*(float*)((char*)(&W[0 + 2][((-2) * (0 + 2)) + ((2 * (0 + 2)) + 2)][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region16_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region16_vl;z++) vr[0][0]+=vr[5][z];
}
O[t7][t9][t11][t5]=vr[0][0];
rv_region16_vl=1;
for(size_t z=0;z<rv_region16_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
R[t7][t9][t11][t5]=vr[0][0];
}
bn_sum[t5] += R[t7][t9][t11][t5];
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl17=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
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
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl21=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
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
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region29_vl=16;float vr[32][16];
vr[0][0]=bn_sqsum[t5];
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
for(size_t z=0;z<rv_region29_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t9 - 15][v_origin - 15][t5])+z*(256));
for(size_t z=0;z<rv_region29_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region29_vl;z++) vr[0][0]+=vr[3][z];
}
}
bn_sqsum[t5]=vr[0][0];
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl30=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v31=f_load(&bn_sqsum[t5],4,rv_vl30);
fv rv_v32=f_splat((float)(1.0f / 8192),rv_vl30);
fv rv_v33=f_mul(rv_v31,rv_v32,rv_vl30);
f_store(&bn_var[t5],4,rv_v33,rv_vl30);
}
t5+=(int)rv_vl30*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl34=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v35=f_load(&R[0][0][0][t5],4,rv_vl34);
fv rv_v36=f_load(&bn_mean[t5],4,rv_vl34);
fv rv_v37=f_sub(rv_v35,rv_v36,rv_vl34);
fv rv_v38=f_load(&bn_invstd[0][t5],4,rv_vl34);
fv rv_v39=f_mul(rv_v37,rv_v38,rv_vl34);
f_store(&Xnorm[0][0][0][t5],4,rv_v39,rv_vl34);
}
t5+=(int)rv_vl34*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl40=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v41=f_load(&bn_gamma[t5],4,rv_vl40);
fv rv_v42=f_load(&Xnorm[0][0][0][t5],4,rv_vl40);
fv rv_v43=f_mul(rv_v41,rv_v42,rv_vl40);
fv rv_v44=f_load(&bn_beta[t5],4,rv_vl40);
fv rv_v45=f_add(rv_v43,rv_v44,rv_vl40);
f_store(&Y[0][0][0][t5],4,rv_v45,rv_vl40);
}
t5+=(int)rv_vl40*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl46=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v47=f_splat((float)(1.0f - 0.1f),rv_vl46);
fv rv_v48=f_load(&bn_running_var[t5],4,rv_vl46);
fv rv_v49=f_mul(rv_v47,rv_v48,rv_vl46);
fv rv_v50=f_splat((float)(0.1f),rv_vl46);
fv rv_v51=f_load(&bn_var[t5],4,rv_vl46);
fv rv_v52=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl46);
fv rv_v53=f_mul(rv_v51,rv_v52,rv_vl46);
fv rv_v54=f_mul(rv_v50,rv_v53,rv_vl46);
fv rv_v55=f_add(rv_v49,rv_v54,rv_vl46);
f_store(&bn_running_var[t5],4,rv_v55,rv_vl46);
}
t5+=(int)rv_vl46*1;
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl56=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v57=f_load(&R[0][0][t7 - 30][t5],256,rv_vl56);
fv rv_v58=f_splat((float)(bn_mean[t5]),rv_vl56);
fv rv_v59=f_sub(rv_v57,rv_v58,rv_vl56);
fv rv_v60=f_splat((float)(bn_invstd[0][t5]),rv_vl56);
fv rv_v61=f_mul(rv_v59,rv_v60,rv_vl56);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v61,rv_vl56);
fv rv_v62=f_splat((float)(bn_gamma[t5]),rv_vl56);
fv rv_v63=f_mul(rv_v62,rv_v61,rv_vl56);
fv rv_v64=f_splat((float)(bn_beta[t5]),rv_vl56);
fv rv_v65=f_add(rv_v63,rv_v64,rv_vl56);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v65,rv_vl56);
}
t7+=(int)rv_vl56*1;
}
}
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
{
t9 = 30;
while(t9<=(45)){
size_t rv_vl66=f_vl((size_t)(((45)-t9)/1+1));
{
fv rv_v67=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl66);
fv rv_v68=f_splat((float)(bn_mean[t5]),rv_vl66);
fv rv_v69=f_sub(rv_v67,rv_v68,rv_vl66);
fv rv_v70=f_splat((float)(bn_invstd[0][t5]),rv_vl66);
fv rv_v71=f_mul(rv_v69,rv_v70,rv_vl66);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v71,rv_vl66);
fv rv_v72=f_splat((float)(bn_gamma[t5]),rv_vl66);
fv rv_v73=f_mul(rv_v72,rv_v71,rv_vl66);
fv rv_v74=f_splat((float)(bn_beta[t5]),rv_vl66);
fv rv_v75=f_add(rv_v73,rv_v74,rv_vl66);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v75,rv_vl66);
}
t9+=(int)rv_vl66*1;
}
}
}
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
for(t9 = 30;t9 <= 45;t9++){
{
t11 = 30;
while(t11<=(45)){
size_t rv_vl76=f_vl((size_t)(((45)-t11)/1+1));
{
fv rv_v77=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl76);
fv rv_v78=f_splat((float)(bn_mean[t5]),rv_vl76);
fv rv_v79=f_sub(rv_v77,rv_v78,rv_vl76);
fv rv_v80=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl76);
fv rv_v81=f_mul(rv_v79,rv_v80,rv_vl76);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v81,rv_vl76);
fv rv_v82=f_splat((float)(bn_gamma[t5]),rv_vl76);
fv rv_v83=f_mul(rv_v82,rv_v81,rv_vl76);
fv rv_v84=f_splat((float)(bn_beta[t5]),rv_vl76);
fv rv_v85=f_add(rv_v83,rv_v84,rv_vl76);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v85,rv_vl76);
}
t11+=(int)rv_vl76*1;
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
size_t rv_vl86=f_vl((size_t)(((63)-t15)/1+1));
{
fv rv_v87=f_load(&Y[t9][2 * t11][2 * t13][t15],4,rv_vl86);
fv rv_v88=f_load(&Y[t9][(2 * t11) + 1][2 * t13][t15],4,rv_vl86);
mv rv_v89=f_ge(rv_v87,rv_v88,rv_vl86);
fv rv_v90=f_sel(rv_v88,rv_v87,rv_v89,rv_vl86);
fv rv_v91=f_load(&Y[t9][2 * t11][(2 * t13) + 1][t15],4,rv_vl86);
fv rv_v92=f_load(&Y[t9][(2 * t11) + 1][(2 * t13) + 1][t15],4,rv_vl86);
mv rv_v93=f_ge(rv_v91,rv_v92,rv_vl86);
fv rv_v94=f_sel(rv_v92,rv_v91,rv_v93,rv_vl86);
mv rv_v95=f_ge(rv_v90,rv_v94,rv_vl86);
fv rv_v96=f_sel(rv_v94,rv_v90,rv_v95,rv_vl86);
f_store(&P[t9][t11][t13][t15],4,rv_v96,rv_vl86);
fv rv_v97=f_load(&Y[t9][2 * t11][2 * t13][t15],4,rv_vl86);
fv rv_v98=f_load(&Y[t9][(2 * t11) + 1][2 * t13][t15],4,rv_vl86);
mv rv_v99=f_ge(rv_v97,rv_v98,rv_vl86);
fv rv_v100=f_load(&Y[t9][2 * t11][(2 * t13) + 1][t15],4,rv_vl86);
mv rv_v101=f_ge(rv_v97,rv_v100,rv_vl86);
mv rv_v102=m_and(rv_v99,rv_v101,rv_vl86);
fv rv_v103=f_load(&Y[t9][(2 * t11) + 1][(2 * t13) + 1][t15],4,rv_vl86);
mv rv_v104=f_ge(rv_v97,rv_v103,rv_vl86);
mv rv_v105=m_and(rv_v102,rv_v104,rv_vl86);
iv rv_v106=i_splat((int32_t)(0),rv_vl86);
mv rv_v107=f_ge(rv_v98,rv_v100,rv_vl86);
mv rv_v108=f_ge(rv_v98,rv_v103,rv_vl86);
mv rv_v109=m_and(rv_v107,rv_v108,rv_vl86);
iv rv_v110=i_splat((int32_t)(2),rv_vl86);
mv rv_v111=f_ge(rv_v100,rv_v103,rv_vl86);
iv rv_v112=i_splat((int32_t)(1),rv_vl86);
iv rv_v113=i_splat((int32_t)(3),rv_vl86);
iv rv_v114=i_sel(rv_v113,rv_v112,rv_v111,rv_vl86);
iv rv_v115=i_sel(rv_v114,rv_v110,rv_v109,rv_vl86);
iv rv_v116=i_sel(rv_v115,rv_v106,rv_v105,rv_vl86);
i_store(&PoolIdx[t9][t11][t13][t15],4,rv_v116,rv_vl86);
}
t15+=(int)rv_vl86*1;
}
}
}
}
}
}
}
}

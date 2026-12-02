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
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl1=16;
{
fv rv_v2=f_splat((float)(0.0f),rv_vl1);
f_store(&bn_sqsum[t5],4,rv_v2,rv_vl1);
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl3=16;
{
fv rv_v4=f_load(&bias[t5],4,rv_vl3);
f_store(&O[0][0][0][t5],4,rv_v4,rv_vl3);
}
}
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
for(size_t z=0;z<rv_region6_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][1][(-2) + t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region6_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][(-2) + t7][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region6_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region6_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][0][0][t5]=vr[0][0];
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl7=16;
{
fv rv_v8=f_splat((float)(0.0f),rv_vl7);
f_store(&bn_sum[t5],4,rv_v8,rv_vl7);
}
}
}
}
for(t4 = 2;t4 <= 3;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= min(6, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region9_vl=16;float vr[32][16];
vr[0][0]=O[0][0][0][t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region9_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][2][(-4) + t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][(-4) + t7][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region9_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][0][0][t5]=vr[0][0];
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl10=16;
{
fv rv_v11=f_load(&O[0][0][0][t5],4,rv_vl10);
fv rv_v12=f_splat((float)(0.0f),rv_vl10);
mv rv_v13=f_gt(rv_v11,rv_v12,rv_vl10);
fv rv_v14=f_sel(rv_v12,rv_v11,rv_v13,rv_vl10);
f_store(&R[0][0][0][t5],4,rv_v14,rv_vl10);
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl15=16;
{
fv rv_v16=f_load(&R[0][0][0][t5],4,rv_vl15);
fv rv_v17=f_load(&bn_sum[t5],4,rv_vl15);
fv rv_v18=f_add(rv_v17,rv_v16,rv_vl15);
f_store(&bn_sum[t5],4,rv_v18,rv_vl15);
}
}
}
}
for(t4 = 0;t4 <= 7;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(1, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
{
long v_origin;
size_t rv_region19_vl=16;float vr[32][16];
for(size_t z=0;z<rv_region19_vl;z++)vr[0][z]=bias[t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region19_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0][t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][0][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region19_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0][1 + t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region19_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][0][2 + t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region19_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][1][t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][0][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region19_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][1][1 + t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region19_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][1][2 + t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region19_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][2][t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][0][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region19_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][2][1 + t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region19_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][2][2 + t7][v_origin])+z*(4));
for(size_t z=0;z<rv_region19_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region19_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region19_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][0][t7][t5]=vr[0][0];
for(size_t z=0;z<rv_region19_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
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
{
long v_origin;
size_t rv_region20_vl=16;float vr[32][16];
for(size_t z=0;z<rv_region20_vl;z++)vr[0][z]=bias[t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][0][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7][1 + t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][t7][2 + t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][1 + t7][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][0][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][1 + t7][1 + t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][1 + t7][2 + t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][2 + t7][t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][0][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][2 + t7][1 + t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region20_vl;z++) vr[1][z]=*(float*)((char*)(&I[0][2 + t7][2 + t9][v_origin])+z*(4));
for(size_t z=0;z<rv_region20_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region20_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region20_vl;z++) vr[0][0]+=vr[5][z];
}
O[0][t7][t9][t5]=vr[0][0];
for(size_t z=0;z<rv_region20_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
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
{
long v_origin;
size_t rv_region21_vl=16;float vr[32][16];
for(size_t z=0;z<rv_region21_vl;z++)vr[0][z]=bias[t5];
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region21_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9][t11][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][0][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region21_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9][1 + t11][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region21_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][t9][2 + t11][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][z]=*(float*)((char*)(&W[0][2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region21_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][1 + t9][t11][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][0][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region21_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][1 + t9][1 + t11][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region21_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][1 + t9][2 + t11][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][z]=*(float*)((char*)(&W[1][2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region21_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][2 + t9][t11][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][0][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region21_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][2 + t9][1 + t11][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][1][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[5][z];
}
for(v_origin=0;v_origin<(0)+64;v_origin+=16){
for(size_t z=0;z<rv_region21_vl;z++) vr[1][z]=*(float*)((char*)(&I[t7][2 + t9][2 + t11][v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][z]=*(float*)((char*)(&W[2][2][v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region21_vl;z++)vr[5][z]=vr[1][z]*vr[2][z];
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[5][z];
}
O[t7][t9][t11][t5]=vr[0][0];
for(size_t z=0;z<rv_region21_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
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
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl22=16;
{
fv rv_v23=f_load(&bn_sum[t5],4,rv_vl22);
fv rv_v24=f_splat((float)(1.0f / 8192),rv_vl22);
fv rv_v25=f_mul(rv_v23,rv_v24,rv_vl22);
f_store(&bn_mean[t5],4,rv_v25,rv_vl22);
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl26=16;
{
fv rv_v27=f_splat((float)(1.0f - 0.1f),rv_vl26);
fv rv_v28=f_load(&bn_running_mean[t5],4,rv_vl26);
fv rv_v29=f_mul(rv_v27,rv_v28,rv_vl26);
fv rv_v30=f_splat((float)(0.1f),rv_vl26);
fv rv_v31=f_load(&bn_mean[t5],4,rv_vl26);
fv rv_v32=f_mul(rv_v30,rv_v31,rv_vl26);
fv rv_v33=f_add(rv_v29,rv_v32,rv_vl26);
f_store(&bn_running_mean[t5],4,rv_v33,rv_vl26);
}
}
}
}
for(t4 = 15;t4 <= 31;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region34_vl=16;float vr[32][16];
vr[0][0]=bn_sqsum[t5];
for(t9 = 15;t9 <= 30;t9++){
for(v_origin=15;v_origin<(15)+16;v_origin+=16){
for(size_t z=0;z<rv_region34_vl;z++) vr[1][z]=*(float*)((char*)(&R[(-31) + t7][(-15) + t9][(-15) + v_origin][t5])+z*(256));
for(size_t z=0;z<rv_region34_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region34_vl;z++) vr[0][0]+=vr[3][z];
}
}
bn_sqsum[t5]=vr[0][0];
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl35=16;
{
fv rv_v36=f_load(&bn_sqsum[t5],4,rv_vl35);
fv rv_v37=f_splat((float)(1.0f / 8192),rv_vl35);
fv rv_v38=f_mul(rv_v36,rv_v37,rv_vl35);
f_store(&bn_var[t5],4,rv_v38,rv_vl35);
}
}
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl39=16;
{
fv rv_v40=f_load(&R[0][0][0][t5],4,rv_vl39);
fv rv_v41=f_load(&bn_mean[t5],4,rv_vl39);
fv rv_v42=f_sub(rv_v40,rv_v41,rv_vl39);
fv rv_v43=f_load(&bn_invstd[0][t5],4,rv_vl39);
fv rv_v44=f_mul(rv_v42,rv_v43,rv_vl39);
f_store(&Xnorm[0][0][0][t5],4,rv_v44,rv_vl39);
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl45=16;
{
fv rv_v46=f_load(&bn_gamma[t5],4,rv_vl45);
fv rv_v47=f_load(&Xnorm[0][0][0][t5],4,rv_vl45);
fv rv_v48=f_mul(rv_v46,rv_v47,rv_vl45);
fv rv_v49=f_load(&bn_beta[t5],4,rv_vl45);
fv rv_v50=f_add(rv_v48,rv_v49,rv_vl45);
f_store(&Y[0][0][0][t5],4,rv_v50,rv_vl45);
}
}
}
}
{
t5 = 32 * t2;
for(;t5<(32 * t2)+32;t5+=16){
{
size_t rv_vl51=16;
{
fv rv_v52=f_splat((float)(1.0f - 0.1f),rv_vl51);
fv rv_v53=f_load(&bn_running_var[t5],4,rv_vl51);
fv rv_v54=f_mul(rv_v52,rv_v53,rv_vl51);
fv rv_v55=f_splat((float)(0.1f),rv_vl51);
fv rv_v56=f_load(&bn_var[t5],4,rv_vl51);
fv rv_v57=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl51);
fv rv_v58=f_mul(rv_v56,rv_v57,rv_vl51);
fv rv_v59=f_mul(rv_v55,rv_v58,rv_vl51);
fv rv_v60=f_add(rv_v54,rv_v59,rv_vl51);
f_store(&bn_running_var[t5],4,rv_v60,rv_vl51);
}
}
}
}
for(t4 = 15;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = max(31, 2 * t4);
while(t7<=((2 * t4) + 1)){
size_t rv_vl61=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v62=f_load(&R[0][0][t7 - 30][t5],256,rv_vl61);
fv rv_v63=f_splat((float)(bn_mean[t5]),rv_vl61);
fv rv_v64=f_sub(rv_v62,rv_v63,rv_vl61);
fv rv_v65=f_splat((float)(bn_invstd[0][t5]),rv_vl61);
fv rv_v66=f_mul(rv_v64,rv_v65,rv_vl61);
f_store(&Xnorm[0][0][t7 - 30][t5],256,rv_v66,rv_vl61);
fv rv_v67=f_splat((float)(bn_gamma[t5]),rv_vl61);
fv rv_v68=f_mul(rv_v67,rv_v66,rv_vl61);
fv rv_v69=f_splat((float)(bn_beta[t5]),rv_vl61);
fv rv_v70=f_add(rv_v68,rv_v69,rv_vl61);
f_store(&Y[0][0][t7 - 30][t5],256,rv_v70,rv_vl61);
}
t7+=(int)rv_vl61*1;
}
}
}
}
for(t4 = 15;t4 <= 18;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(31, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
{
t9 = 30;
{
size_t rv_vl71=16;
{
fv rv_v72=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl71);
fv rv_v73=f_splat((float)(bn_mean[t5]),rv_vl71);
fv rv_v74=f_sub(rv_v72,rv_v73,rv_vl71);
fv rv_v75=f_splat((float)(bn_invstd[0][t5]),rv_vl71);
fv rv_v76=f_mul(rv_v74,rv_v75,rv_vl71);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v76,rv_vl71);
fv rv_v77=f_splat((float)(bn_gamma[t5]),rv_vl71);
fv rv_v78=f_mul(rv_v77,rv_v76,rv_vl71);
fv rv_v79=f_splat((float)(bn_beta[t5]),rv_vl71);
fv rv_v80=f_add(rv_v78,rv_v79,rv_vl71);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v80,rv_vl71);
}
}
t9+=16;
}
}
}
}
for(t4 = 19;t4 <= 22;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 30;
{
size_t rv_vl81=8;
{
fv rv_v82=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl81);
fv rv_v83=f_splat((float)(bn_mean[t5]),rv_vl81);
fv rv_v84=f_sub(rv_v82,rv_v83,rv_vl81);
fv rv_v85=f_splat((float)(bn_invstd[0][t5]),rv_vl81);
fv rv_v86=f_mul(rv_v84,rv_v85,rv_vl81);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v86,rv_vl81);
fv rv_v87=f_splat((float)(bn_gamma[t5]),rv_vl81);
fv rv_v88=f_mul(rv_v87,rv_v86,rv_vl81);
fv rv_v89=f_splat((float)(bn_beta[t5]),rv_vl81);
fv rv_v90=f_add(rv_v88,rv_v89,rv_vl81);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v90,rv_vl81);
}
}
t9+=8;
}
{
t9 = 38;
{
size_t rv_vl91=8;
{
fv rv_v92=f_load(&R[0][t7 - 30][t9 - 30][t5],256,rv_vl91);
fv rv_v93=f_splat((float)(bn_mean[t5]),rv_vl91);
fv rv_v94=f_sub(rv_v92,rv_v93,rv_vl91);
fv rv_v95=f_splat((float)(bn_invstd[0][t5]),rv_vl91);
fv rv_v96=f_mul(rv_v94,rv_v95,rv_vl91);
f_store(&Xnorm[0][t7 - 30][t9 - 30][t5],256,rv_v96,rv_vl91);
fv rv_v97=f_splat((float)(bn_gamma[t5]),rv_vl91);
fv rv_v98=f_mul(rv_v97,rv_v96,rv_vl91);
fv rv_v99=f_splat((float)(bn_beta[t5]),rv_vl91);
fv rv_v100=f_add(rv_v98,rv_v99,rv_vl91);
f_store(&Y[0][t7 - 30][t9 - 30][t5],256,rv_v100,rv_vl91);
fv rv_v101=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 76][t5],512,rv_vl91);
fv rv_v102=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 76][t5],512,rv_vl91);
mv rv_v103=f_ge(rv_v101,rv_v102,rv_vl91);
fv rv_v104=f_load(&Y[0][(2 * t7) - 76][(2 * t9) - 75][t5],512,rv_vl91);
mv rv_v105=f_ge(rv_v101,rv_v104,rv_vl91);
mv rv_v106=m_and(rv_v103,rv_v105,rv_vl91);
fv rv_v107=f_load(&Y[0][(2 * t7) - 75][(2 * t9) - 75][t5],512,rv_vl91);
mv rv_v108=f_ge(rv_v101,rv_v107,rv_vl91);
mv rv_v109=m_and(rv_v106,rv_v108,rv_vl91);
iv rv_v110=i_splat((int32_t)(0),rv_vl91);
mv rv_v111=f_ge(rv_v102,rv_v104,rv_vl91);
mv rv_v112=f_ge(rv_v102,rv_v107,rv_vl91);
mv rv_v113=m_and(rv_v111,rv_v112,rv_vl91);
iv rv_v114=i_splat((int32_t)(2),rv_vl91);
mv rv_v115=f_ge(rv_v104,rv_v107,rv_vl91);
iv rv_v116=i_splat((int32_t)(1),rv_vl91);
iv rv_v117=i_splat((int32_t)(3),rv_vl91);
iv rv_v118=i_sel(rv_v117,rv_v116,rv_v115,rv_vl91);
iv rv_v119=i_sel(rv_v118,rv_v114,rv_v113,rv_vl91);
iv rv_v120=i_sel(rv_v119,rv_v110,rv_v109,rv_vl91);
i_store(&PoolIdx[0][t7 - 38][t9 - 38][t5],256,rv_v120,rv_vl91);
fv rv_v121=f_sel(rv_v102,rv_v101,rv_v103,rv_vl91);
fv rv_v122=f_sel(rv_v107,rv_v104,rv_v115,rv_vl91);
mv rv_v123=f_ge(rv_v121,rv_v122,rv_vl91);
fv rv_v124=f_sel(rv_v122,rv_v121,rv_v123,rv_vl91);
f_store(&P[0][t7 - 38][t9 - 38][t5],256,rv_v124,rv_vl91);
}
}
t9+=8;
}
}
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = bn_invstd[0][t5];
for(t9 = 30;t9 <= 37;t9++){
{
t11 = 30;
{
size_t rv_vl125=16;
{
fv rv_v126=f_load(&R[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_vl125);
fv rv_v127=f_splat((float)(bn_mean[t5]),rv_vl125);
fv rv_v128=f_sub(rv_v126,rv_v127,rv_vl125);
fv rv_v129=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl125);
fv rv_v130=f_mul(rv_v128,rv_v129,rv_vl125);
f_store(&Xnorm[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v130,rv_vl125);
fv rv_v131=f_splat((float)(bn_gamma[t5]),rv_vl125);
fv rv_v132=f_mul(rv_v131,rv_v130,rv_vl125);
fv rv_v133=f_splat((float)(bn_beta[t5]),rv_vl125);
fv rv_v134=f_add(rv_v132,rv_v133,rv_vl125);
f_store(&Y[t7 - 62][t9 - 30][t11 - 30][t5],256,rv_v134,rv_vl125);
}
}
t11+=16;
}
}
for(t9 = 38;t9 <= 45;t9++){
{
t11 = 30;
{
size_t rv_vl135=8;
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
}
t11+=8;
}
{
t11 = 38;
{
size_t rv_vl145=8;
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
fv rv_v155=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 76][t5],512,rv_vl145);
fv rv_v156=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 76][t5],512,rv_vl145);
mv rv_v157=f_ge(rv_v155,rv_v156,rv_vl145);
fv rv_v158=f_load(&Y[t7 - 62][(2 * t9) - 76][(2 * t11) - 75][t5],512,rv_vl145);
mv rv_v159=f_ge(rv_v155,rv_v158,rv_vl145);
mv rv_v160=m_and(rv_v157,rv_v159,rv_vl145);
fv rv_v161=f_load(&Y[t7 - 62][(2 * t9) - 75][(2 * t11) - 75][t5],512,rv_vl145);
mv rv_v162=f_ge(rv_v155,rv_v161,rv_vl145);
mv rv_v163=m_and(rv_v160,rv_v162,rv_vl145);
iv rv_v164=i_splat((int32_t)(0),rv_vl145);
mv rv_v165=f_ge(rv_v156,rv_v158,rv_vl145);
mv rv_v166=f_ge(rv_v156,rv_v161,rv_vl145);
mv rv_v167=m_and(rv_v165,rv_v166,rv_vl145);
iv rv_v168=i_splat((int32_t)(2),rv_vl145);
mv rv_v169=f_ge(rv_v158,rv_v161,rv_vl145);
iv rv_v170=i_splat((int32_t)(1),rv_vl145);
iv rv_v171=i_splat((int32_t)(3),rv_vl145);
iv rv_v172=i_sel(rv_v171,rv_v170,rv_v169,rv_vl145);
iv rv_v173=i_sel(rv_v172,rv_v168,rv_v167,rv_vl145);
iv rv_v174=i_sel(rv_v173,rv_v164,rv_v163,rv_vl145);
i_store(&PoolIdx[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v174,rv_vl145);
fv rv_v175=f_sel(rv_v156,rv_v155,rv_v157,rv_vl145);
fv rv_v176=f_sel(rv_v161,rv_v158,rv_v169,rv_vl145);
mv rv_v177=f_ge(rv_v175,rv_v176,rv_vl145);
fv rv_v178=f_sel(rv_v176,rv_v175,rv_v177,rv_vl145);
f_store(&P[t7 - 62][t9 - 38][t11 - 38][t5],256,rv_v178,rv_vl145);
}
}
t11+=8;
}
}
}
}
}
}
}
}

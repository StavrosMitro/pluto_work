#include <math.h>
#include "fusion_rvv.h"
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[32][64][288];
float R[32][64][288];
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
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 2);t5 += 3){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl5=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v6=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7][t5][t9],4,rv_v6,rv_vl5);
fv rv_v7=f_splat((float)(bias[t5 + 1]),rv_vl5);
f_store(&O[t7][t5 + 1][t9],4,rv_v7,rv_vl5);
fv rv_v8=f_splat((float)(bias[t5 + 2]),rv_vl5);
f_store(&O[t7][t5 + 2][t9],4,rv_v8,rv_vl5);
}
t9+=(int)rv_vl5*1;
}
}
{
long v_origin;
size_t rv_region9_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region9_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7][t5][v_origin + 16])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 16])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 16])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7][t5][v_origin + 32])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 32])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 32])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&O[t7][t5][v_origin + 48])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[10][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 48])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[11][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 48])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[12][z]=*(float*)((char*)(&O[t7][t5][v_origin + 64])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[13][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 64])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[14][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 64])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[15][z]=*(float*)((char*)(&O[t7][t5][v_origin + 80])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[16][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 80])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[17][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 80])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[18][z]=*(float*)((char*)(&O[t7][t5][v_origin + 96])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[19][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 96])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[20][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 96])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[21][z]=*(float*)((char*)(&O[t7][t5][v_origin + 112])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[22][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 112])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[23][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 112])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&O[t7][t5][v_origin + 128])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 128])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[26][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 128])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[27][z]=*(float*)((char*)(&O[t7][t5][v_origin + 144])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[28][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 144])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[29][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 144])+z*(4));
for(t9 = 0;t9 <= 63;t9++){
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + v_origin]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + v_origin]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + v_origin]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + v_origin]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + v_origin]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + v_origin]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 16)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 16)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 16)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 16)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 16)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 16)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 32)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 32)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 32)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 32)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 32)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 32)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[11][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 48)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[11][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 48)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[11][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 48)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[11][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 48)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[11][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 48)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[11][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 48)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[14][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 64)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[14][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 64)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[14][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 64)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[14][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 64)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[14][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 64)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[14][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 64)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[17][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 80)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[17][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 80)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[17][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 80)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[17][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 80)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[17][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 80)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[17][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 80)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[20][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 96)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[20][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 96)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[20][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 96)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[20][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 96)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[20][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 96)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[20][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 96)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[23][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 112)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[23][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 112)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[23][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 112)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[23][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 112)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 128)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[23][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 112)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[23][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 112)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[24][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[24][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 128)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[25][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[25][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[26][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[26][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 128)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[24][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[24][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[25][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[25][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[26][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[26][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 128)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[24][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[24][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[25][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[25][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[26][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[26][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[24][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[24][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 128)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[25][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[25][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[26][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[26][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 128)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[24][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[24][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[25][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[25][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[26][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[26][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 128)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[24][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[24][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[25][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[25][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[26][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[26][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[24][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[24][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 144)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[25][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[25][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[26][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[26][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 128)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[24][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[24][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[25][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[25][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[26][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[26][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 128)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[24][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[24][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[25][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[25][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[26][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[26][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[27][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[27][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 144)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[28][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[28][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[29][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[29][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 144)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[27][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[27][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[28][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[28][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[29][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[29][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 144)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[27][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[27][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[28][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[28][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[29][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[29][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[27][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[27][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 144)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[28][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[28][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[29][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[29][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 144)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[27][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[27][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[28][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[28][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[29][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[29][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 144)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[27][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[27][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[28][z]=__builtin_fmaf(vr[30][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[28][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[29][z]=__builtin_fmaf(vr[30][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[29][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[27][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[27][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[28][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[28][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[29][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[29][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 144)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[27][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[27][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[28][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[28][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[29][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[29][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 144)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[27][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[27][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[28][z]=__builtin_fmaf(vr[31][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[28][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[29][z]=__builtin_fmaf(vr[31][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[29][z]);
}
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 16])[z]=vr[3][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 16])[z]=vr[4][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 16])[z]=vr[5][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 32])[z]=vr[6][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 32])[z]=vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 32])[z]=vr[8][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 48])[z]=vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 48])[z]=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 48])[z]=vr[11][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 64])[z]=vr[12][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 64])[z]=vr[13][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 64])[z]=vr[14][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 80])[z]=vr[15][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 80])[z]=vr[16][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 80])[z]=vr[17][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 96])[z]=vr[18][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 96])[z]=vr[19][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 96])[z]=vr[20][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 112])[z]=vr[21][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 112])[z]=vr[22][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 112])[z]=vr[23][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 128])[z]=vr[24][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 128])[z]=vr[25][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 128])[z]=vr[26][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 144])[z]=vr[27][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 144])[z]=vr[28][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 144])[z]=vr[29][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 16])[z]=vr[3][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 16])[z]=vr[4][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 16])[z]=vr[5][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 32])[z]=vr[6][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 32])[z]=vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 32])[z]=vr[8][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 48])[z]=vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 48])[z]=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 48])[z]=vr[11][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 64])[z]=vr[12][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 64])[z]=vr[13][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=vr[14][z]>0.0f?vr[14][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 64])[z]=vr[14][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=vr[15][z]>0.0f?vr[15][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 80])[z]=vr[15][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=vr[16][z]>0.0f?vr[16][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 80])[z]=vr[16][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=vr[17][z]>0.0f?vr[17][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 80])[z]=vr[17][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=vr[18][z]>0.0f?vr[18][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 96])[z]=vr[18][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=vr[19][z]>0.0f?vr[19][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 96])[z]=vr[19][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=vr[20][z]>0.0f?vr[20][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 96])[z]=vr[20][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=vr[21][z]>0.0f?vr[21][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 112])[z]=vr[21][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=vr[22][z]>0.0f?vr[22][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 112])[z]=vr[22][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=vr[23][z]>0.0f?vr[23][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 112])[z]=vr[23][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[24][z]=vr[24][z]>0.0f?vr[24][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 128])[z]=vr[24][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[25][z]=vr[25][z]>0.0f?vr[25][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 128])[z]=vr[25][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[26][z]=vr[26][z]>0.0f?vr[26][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 128])[z]=vr[26][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[27][z]=vr[27][z]>0.0f?vr[27][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 144])[z]=vr[27][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[28][z]=vr[28][z]>0.0f?vr[28][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 144])[z]=vr[28][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[29][z]=vr[29][z]>0.0f?vr[29][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 144])[z]=vr[29][z];
v_origin=(0)+160;
for(size_t z=0;z<rv_region9_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7][t5][v_origin + 16])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 16])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 16])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7][t5][v_origin + 32])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[7][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 32])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[8][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 32])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[9][z]=*(float*)((char*)(&O[t7][t5][v_origin + 48])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[10][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 48])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[11][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 48])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[12][z]=*(float*)((char*)(&O[t7][t5][v_origin + 64])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[13][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 64])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[14][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 64])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[15][z]=*(float*)((char*)(&O[t7][t5][v_origin + 80])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[16][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 80])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[17][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 80])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[18][z]=*(float*)((char*)(&O[t7][t5][v_origin + 96])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[19][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 96])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[20][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 96])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[21][z]=*(float*)((char*)(&O[t7][t5][v_origin + 112])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[22][z]=*(float*)((char*)(&O[t7][t5 + 1][v_origin + 112])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++) vr[23][z]=*(float*)((char*)(&O[t7][t5 + 2][v_origin + 112])+z*(4));
for(t9 = 0;t9 <= 63;t9++){
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + v_origin]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + v_origin]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + v_origin]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + v_origin]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + v_origin]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + v_origin]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 16)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 16)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 16)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 16)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 16)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 16)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 32)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 32)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 32)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 32)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 32)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 32)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[11][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 48)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[11][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 48)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[11][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 48)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[11][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 48)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[11][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 48)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[11][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 48)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[14][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 64)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[14][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 64)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[14][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 64)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[14][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 64)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[14][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 64)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[14][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 64)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[17][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 80)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[17][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 80)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[17][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 80)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[17][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 80)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[17][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 80)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[17][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 80)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[20][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 96)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[20][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 96)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[20][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 96)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[20][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 96)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[20][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 96)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[20][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 96)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[24][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[23][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 112)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[23][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 112)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++) vr[25][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[23][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 112)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[23][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[24][z]=vr[24][z+1];vr[24][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 112)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[24][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[24][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[24][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[23][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 112)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[23][z]);
for(size_t z=0;z+1<rv_region9_vl;z++) vr[25][z]=vr[25][z+1];vr[25][rv_region9_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 112)]+rv_region9_vl-1);
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=__builtin_fmaf(vr[25][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=__builtin_fmaf(vr[25][z],(W[t5 + 1][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=__builtin_fmaf(vr[25][z],(W[t5 + 2][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[23][z]);
}
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 16])[z]=vr[3][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 16])[z]=vr[4][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 16])[z]=vr[5][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 32])[z]=vr[6][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 32])[z]=vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 32])[z]=vr[8][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 48])[z]=vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 48])[z]=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 48])[z]=vr[11][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 64])[z]=vr[12][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 64])[z]=vr[13][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 64])[z]=vr[14][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 80])[z]=vr[15][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 80])[z]=vr[16][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 80])[z]=vr[17][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 96])[z]=vr[18][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 96])[z]=vr[19][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 96])[z]=vr[20][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5][v_origin + 112])[z]=vr[21][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 1][v_origin + 112])[z]=vr[22][z];
for(size_t z=0;z<rv_region9_vl;z++) (&O[t7][t5 + 2][v_origin + 112])[z]=vr[23][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin])[z]=vr[1][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin])[z]=vr[2][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 16])[z]=vr[3][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 16])[z]=vr[4][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 16])[z]=vr[5][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 32])[z]=vr[6][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 32])[z]=vr[7][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 32])[z]=vr[8][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 48])[z]=vr[9][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 48])[z]=vr[10][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 48])[z]=vr[11][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 64])[z]=vr[12][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 64])[z]=vr[13][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[14][z]=vr[14][z]>0.0f?vr[14][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 64])[z]=vr[14][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[15][z]=vr[15][z]>0.0f?vr[15][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 80])[z]=vr[15][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[16][z]=vr[16][z]>0.0f?vr[16][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 80])[z]=vr[16][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[17][z]=vr[17][z]>0.0f?vr[17][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 80])[z]=vr[17][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[18][z]=vr[18][z]>0.0f?vr[18][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 96])[z]=vr[18][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[19][z]=vr[19][z]>0.0f?vr[19][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 96])[z]=vr[19][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[20][z]=vr[20][z]>0.0f?vr[20][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 96])[z]=vr[20][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[21][z]=vr[21][z]>0.0f?vr[21][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5][v_origin + 112])[z]=vr[21][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[22][z]=vr[22][z]>0.0f?vr[22][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 1][v_origin + 112])[z]=vr[22][z];
for(size_t z=0;z<rv_region9_vl;z++)vr[23][z]=vr[23][z]>0.0f?vr[23][z]:0.0f;
for(size_t z=0;z<rv_region9_vl;z++) (&R[t7][t5 + 2][v_origin + 112])[z]=vr[23][z];
}
{
long v_origin;
size_t rv_region10_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
vr[1][0]=bn_sum[t5 + 1];
vr[2][0]=bn_sum[t5 + 2];
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
for(size_t z=0;z<rv_region10_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region10_vl;z++) vr[4][z]=*(float*)((char*)(&R[t7][t5 + 1][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region10_vl;z++) vr[0][0]+=vr[3][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[3][z]=*(float*)((char*)(&R[t7][t5 + 2][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region10_vl;z++) vr[1][0]+=vr[4][z];
for(size_t z=0;z<rv_region10_vl;z++) vr[2][0]+=vr[3][z];
}
}
bn_sum[t5]=vr[0][0];
bn_sum[t5 + 1]=vr[1][0];
bn_sum[t5 + 2]=vr[2][0];
}
}
}
for(t5 = t5;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl11=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v12=f_splat((float)(bias[t5]),rv_vl11);
f_store(&O[t7][t5][t9],4,rv_v12,rv_vl11);
}
t9+=(int)rv_vl11*1;
}
}
{
long v_origin;
size_t rv_region13_vl=16;float vr[32][16];
v_origin=0;
for(size_t z=0;z<rv_region13_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5][v_origin + 16])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5][v_origin + 32])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7][t5][v_origin + 48])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][v_origin + 64])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5][v_origin + 80])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7][t5][v_origin + 96])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&O[t7][t5][v_origin + 112])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&O[t7][t5][v_origin + 128])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&O[t7][t5][v_origin + 144])+z*(4));
for(t9 = 0;t9 <= 63;t9++){
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + v_origin]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + v_origin]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + v_origin]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + v_origin]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + v_origin]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + v_origin]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 16)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 16)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 16)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 16)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 16)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 16)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 32)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 32)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 32)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 32)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 32)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 32)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 48)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 48)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 48)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 48)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 48)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 48)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 64)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 64)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 64)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 64)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 64)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 64)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 80)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 80)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 80)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 80)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 80)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 80)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 96)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 96)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 96)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 96)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 96)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 96)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 112)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 112)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 112)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 112)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 128)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 112)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 112)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[8][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 128)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 128)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[8][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 128)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[8][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[8][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 128)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 128)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[8][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 128)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[8][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[8][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 144)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 128)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[8][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 128)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[8][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[9][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[10][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 144)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 144)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[9][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 144)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[9][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[9][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[11][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 144)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 144)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[9][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[10][z]=vr[10][z+1];vr[10][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 144)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[9][z]=__builtin_fmaf(vr[10][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[9][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 144)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[9][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[11][z]=vr[11][z+1];vr[11][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 144)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[9][z]=__builtin_fmaf(vr[11][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[9][z]);
}
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 16])[z]=vr[1][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 32])[z]=vr[2][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 48])[z]=vr[3][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 64])[z]=vr[4][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 80])[z]=vr[5][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 96])[z]=vr[6][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 112])[z]=vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 128])[z]=vr[8][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 144])[z]=vr[9][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 16])[z]=vr[1][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 32])[z]=vr[2][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 48])[z]=vr[3][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 64])[z]=vr[4][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 80])[z]=vr[5][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 96])[z]=vr[6][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 112])[z]=vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 128])[z]=vr[8][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 144])[z]=vr[9][z];
v_origin=(0)+160;
for(size_t z=0;z<rv_region13_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5][v_origin + 16])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5][v_origin + 32])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7][t5][v_origin + 48])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][v_origin + 64])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5][v_origin + 80])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7][t5][v_origin + 96])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++) vr[7][z]=*(float*)((char*)(&O[t7][t5][v_origin + 112])+z*(4));
for(t9 = 0;t9 <= 63;t9++){
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + v_origin]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + v_origin]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + v_origin]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + v_origin]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + v_origin]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + v_origin]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 16)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 16)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 16)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 16)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 16)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 16)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 32)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 32)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 32)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 32)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 32)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 32)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 48)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 48)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 48)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 48)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 48)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 48)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 64)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 64)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 64)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 64)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 64)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 64)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 80)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 80)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 80)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 80)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 80)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 80)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 96)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 96)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 96)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 96)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 96)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 96)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[8][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 112)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 112)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region13_vl;z++) vr[9][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 112)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[8][z]=vr[8][z+1];vr[8][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 112)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[8][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 112)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z+1<rv_region13_vl;z++) vr[9][z]=vr[9][z+1];vr[9][rv_region13_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 112)]+rv_region13_vl-1);
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=__builtin_fmaf(vr[9][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[7][z]);
}
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 16])[z]=vr[1][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 32])[z]=vr[2][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 48])[z]=vr[3][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 64])[z]=vr[4][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 80])[z]=vr[5][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 96])[z]=vr[6][z];
for(size_t z=0;z<rv_region13_vl;z++) (&O[t7][t5][v_origin + 112])[z]=vr[7][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 16])[z]=vr[1][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 32])[z]=vr[2][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 48])[z]=vr[3][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 64])[z]=vr[4][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 80])[z]=vr[5][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 96])[z]=vr[6][z];
for(size_t z=0;z<rv_region13_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region13_vl;z++) (&R[t7][t5][v_origin + 112])[z]=vr[7][z];
}
{
long v_origin;
size_t rv_region14_vl=16;float vr[32][16];
vr[0][0]=bn_sum[t5];
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
for(size_t z=0;z<rv_region14_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region14_vl;z++) vr[0][0]+=vr[1][z];
}
}
bn_sum[t5]=vr[0][0];
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl15=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v16=f_load(&bn_sum[t5],4,rv_vl15);
fv rv_v17=f_splat((float)(1.0f / 8192),rv_vl15);
fv rv_v18=f_mul(rv_v16,rv_v17,rv_vl15);
f_store(&bn_mean[t5],4,rv_v18,rv_vl15);
}
t5+=(int)rv_vl15*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl19=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v20=f_splat((float)(1.0f - 0.1f),rv_vl19);
fv rv_v21=f_load(&bn_running_mean[t5],4,rv_vl19);
fv rv_v22=f_mul(rv_v20,rv_v21,rv_vl19);
fv rv_v23=f_splat((float)(0.1f),rv_vl19);
fv rv_v24=f_load(&bn_mean[t5],4,rv_vl19);
fv rv_v25=f_mul(rv_v23,rv_v24,rv_vl19);
fv rv_v26=f_add(rv_v22,rv_v25,rv_vl19);
f_store(&bn_running_mean[t5],4,rv_v26,rv_vl19);
}
t5+=(int)rv_vl19*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 28);t5 += 29){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region27_vl=16;float vr[32][16];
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
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 1][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 1]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 2][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 2]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 3][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 3]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 4][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 4]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 5][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 6][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 6]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 7][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 7]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 8][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 8]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 9][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 9]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 10][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 10]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 11][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 11]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 12][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 12]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 13][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 13]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 14][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 14]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 15][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 15]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 16][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 16]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 17][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 17]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 18][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 18]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 19][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 19]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 20][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 20]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 21][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 21]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 22][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 22]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 23][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 23]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 24][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 24]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 25][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 25]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 26][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 26]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 27][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[26][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 27]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 28][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region27_vl;z++) vr[27][0]+=vr[31][z];
for(size_t z=0;z<rv_region27_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 28]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region27_vl;z++) vr[28][0]+=vr[31][z];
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
size_t rv_region28_vl=16;float vr[32][16];
vr[0][0]=bn_sqsum[t5];
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=16){
for(size_t z=0;z<rv_region28_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t5][(3 * t9) + v_origin])+z*(0));
for(size_t z=0;z<rv_region28_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region28_vl;z++) vr[0][0]+=vr[3][z];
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
size_t rv_vl29=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v30=f_load(&bn_sqsum[t5],4,rv_vl29);
fv rv_v31=f_splat((float)(1.0f / 8192),rv_vl29);
fv rv_v32=f_mul(rv_v30,rv_v31,rv_vl29);
f_store(&bn_var[t5],4,rv_v32,rv_vl29);
}
t5+=(int)rv_vl29*1;
}
}
for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
{
  bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
}

for(t4 = 0;t4 <= 7;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
{
t7 = 2 * t4;
while(t7<=((2 * t4) + 1)){
size_t rv_vl33=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v34=f_load(&R[0][t5][t7],4,rv_vl33);
fv rv_v35=f_splat((float)(bn_mean[t5]),rv_vl33);
fv rv_v36=f_sub(rv_v34,rv_v35,rv_vl33);
fv rv_v37=f_splat((float)(bn_invstd[0][t5]),rv_vl33);
fv rv_v38=f_mul(rv_v36,rv_v37,rv_vl33);
f_store(&Xnorm[0][t5][0][t7],4,rv_v38,rv_vl33);
fv rv_v39=f_splat((float)(bn_gamma[t5]),rv_vl33);
fv rv_v40=f_mul(rv_v39,rv_v38,rv_vl33);
fv rv_v41=f_splat((float)(bn_beta[t5]),rv_vl33);
fv rv_v42=f_add(rv_v40,rv_v41,rv_vl33);
f_store(&Y[0][t5][0][t7],4,rv_v42,rv_vl33);
}
t7+=(int)rv_vl33*1;
}
}
}
}
for(t4 = 0;t4 <= 7;t4++){
if(t4 >= 1){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
Xnorm[0][t5][2 * t4][0] = (R[0][t5][(18 * 2) * t4] - bn_mean[t5]) * bn_invstd[0][t5];
Y[0][t5][2 * t4][0] = (bn_gamma[t5] * Xnorm[0][t5][2 * t4][0]) + bn_beta[t5];
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl43=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v44=f_load(&R[0][t5][((18 * 2) * t4) + t9],4,rv_vl43);
fv rv_v45=f_splat((float)(bn_mean[t5]),rv_vl43);
fv rv_v46=f_sub(rv_v44,rv_v45,rv_vl43);
fv rv_v47=f_splat((float)(bn_invstd[0][t5]),rv_vl43);
fv rv_v48=f_mul(rv_v46,rv_v47,rv_vl43);
f_store(&Xnorm[0][t5][2 * t4][t9],4,rv_v48,rv_vl43);
fv rv_v49=f_splat((float)(bn_gamma[t5]),rv_vl43);
fv rv_v50=f_mul(rv_v49,rv_v48,rv_vl43);
fv rv_v51=f_splat((float)(bn_beta[t5]),rv_vl43);
fv rv_v52=f_add(rv_v50,rv_v51,rv_vl43);
f_store(&Y[0][t5][2 * t4][t9],4,rv_v52,rv_vl43);
}
t9+=(int)rv_vl43*1;
}
}
Xnorm[0][t5][(2 * t4) + 1][0] = (R[0][t5][18 * ((2 * t4) + 1)] - bn_mean[t5]) * bn_invstd[0][t5];
Y[0][t5][(2 * t4) + 1][0] = (bn_gamma[t5] * Xnorm[0][t5][(2 * t4) + 1][0]) + bn_beta[t5];
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl53=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v54=f_load(&R[0][t5][(18 * ((2 * t4) + 1)) + t9],4,rv_vl53);
fv rv_v55=f_splat((float)(bn_mean[t5]),rv_vl53);
fv rv_v56=f_sub(rv_v54,rv_v55,rv_vl53);
fv rv_v57=f_splat((float)(bn_invstd[0][t5]),rv_vl53);
fv rv_v58=f_mul(rv_v56,rv_v57,rv_vl53);
f_store(&Xnorm[0][t5][(2 * t4) + 1][t9],4,rv_v58,rv_vl53);
fv rv_v59=f_splat((float)(bn_gamma[t5]),rv_vl53);
fv rv_v60=f_mul(rv_v59,rv_v58,rv_vl53);
fv rv_v61=f_splat((float)(bn_beta[t5]),rv_vl53);
fv rv_v62=f_add(rv_v60,rv_v61,rv_vl53);
f_store(&Y[0][t5][(2 * t4) + 1][t9],4,rv_v62,rv_vl53);
}
{
int rv_saved66=t9;int rv_end64=t9+(int)rv_vl53-1;
for(int rv_odd63=t9+((t9%2)==0);rv_odd63<=rv_end64;){
size_t rv_vl65=f_vl((size_t)((rv_end64-rv_odd63)/2+1));t9=rv_odd63;
{
fv rv_v67=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl65);
fv rv_v68=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl65);
mv rv_v69=f_ge(rv_v67,rv_v68,rv_vl65);
fv rv_v70=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl65);
mv rv_v71=f_ge(rv_v67,rv_v70,rv_vl65);
mv rv_v72=m_and(rv_v69,rv_v71,rv_vl65);
fv rv_v73=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl65);
mv rv_v74=f_ge(rv_v67,rv_v73,rv_vl65);
mv rv_v75=m_and(rv_v72,rv_v74,rv_vl65);
iv rv_v76=i_splat((int32_t)(0),rv_vl65);
mv rv_v77=f_ge(rv_v68,rv_v70,rv_vl65);
mv rv_v78=f_ge(rv_v68,rv_v73,rv_vl65);
mv rv_v79=m_and(rv_v77,rv_v78,rv_vl65);
iv rv_v80=i_splat((int32_t)(2),rv_vl65);
mv rv_v81=f_ge(rv_v70,rv_v73,rv_vl65);
iv rv_v82=i_splat((int32_t)(1),rv_vl65);
iv rv_v83=i_splat((int32_t)(3),rv_vl65);
iv rv_v84=i_sel(rv_v83,rv_v82,rv_v81,rv_vl65);
iv rv_v85=i_sel(rv_v84,rv_v80,rv_v79,rv_vl65);
iv rv_v86=i_sel(rv_v85,rv_v76,rv_v75,rv_vl65);
i_store(&PoolIdx[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v86,rv_vl65);
}
rv_odd63+=2*(int)rv_vl65;}
t9=rv_saved66;
}
{
int rv_saved90=t9;int rv_end88=t9+(int)rv_vl53-1;
for(int rv_odd87=t9+((t9%2)==0);rv_odd87<=rv_end88;){
size_t rv_vl89=f_vl((size_t)((rv_end88-rv_odd87)/2+1));t9=rv_odd87;
{
fv rv_v91=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl89);
fv rv_v92=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl89);
mv rv_v93=f_ge(rv_v91,rv_v92,rv_vl89);
fv rv_v94=f_sel(rv_v92,rv_v91,rv_v93,rv_vl89);
fv rv_v95=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl89);
fv rv_v96=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl89);
mv rv_v97=f_ge(rv_v95,rv_v96,rv_vl89);
fv rv_v98=f_sel(rv_v96,rv_v95,rv_v97,rv_vl89);
mv rv_v99=f_ge(rv_v94,rv_v98,rv_vl89);
fv rv_v100=f_sel(rv_v98,rv_v94,rv_v99,rv_vl89);
f_store(&P[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v100,rv_vl89);
}
rv_odd87+=2*(int)rv_vl89;}
t9=rv_saved90;
}
t9+=(int)rv_vl53*1;
}
}
}
}
if(t4 == 0){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
Xnorm[0][t5][1][0] = (R[0][t5][18 * 1] - bn_mean[t5]) * bn_invstd[0][t5];
Y[0][t5][1][0] = (bn_gamma[t5] * Xnorm[0][t5][1][0]) + bn_beta[t5];
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl101=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v102=f_load(&R[0][t5][(18 * 1) + t9],4,rv_vl101);
fv rv_v103=f_splat((float)(bn_mean[t5]),rv_vl101);
fv rv_v104=f_sub(rv_v102,rv_v103,rv_vl101);
fv rv_v105=f_splat((float)(bn_invstd[0][t5]),rv_vl101);
fv rv_v106=f_mul(rv_v104,rv_v105,rv_vl101);
f_store(&Xnorm[0][t5][1][t9],4,rv_v106,rv_vl101);
fv rv_v107=f_splat((float)(bn_gamma[t5]),rv_vl101);
fv rv_v108=f_mul(rv_v107,rv_v106,rv_vl101);
fv rv_v109=f_splat((float)(bn_beta[t5]),rv_vl101);
fv rv_v110=f_add(rv_v108,rv_v109,rv_vl101);
f_store(&Y[0][t5][1][t9],4,rv_v110,rv_vl101);
}
{
int rv_saved114=t9;int rv_end112=t9+(int)rv_vl101-1;
for(int rv_odd111=t9+((t9%2)==0);rv_odd111<=rv_end112;){
size_t rv_vl113=f_vl((size_t)((rv_end112-rv_odd111)/2+1));t9=rv_odd111;
{
fv rv_v115=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl113);
fv rv_v116=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl113);
mv rv_v117=f_ge(rv_v115,rv_v116,rv_vl113);
fv rv_v118=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl113);
mv rv_v119=f_ge(rv_v115,rv_v118,rv_vl113);
mv rv_v120=m_and(rv_v117,rv_v119,rv_vl113);
fv rv_v121=f_load(&Y[0][t5][1][t9],8,rv_vl113);
mv rv_v122=f_ge(rv_v115,rv_v121,rv_vl113);
mv rv_v123=m_and(rv_v120,rv_v122,rv_vl113);
iv rv_v124=i_splat((int32_t)(0),rv_vl113);
mv rv_v125=f_ge(rv_v116,rv_v118,rv_vl113);
mv rv_v126=f_ge(rv_v116,rv_v121,rv_vl113);
mv rv_v127=m_and(rv_v125,rv_v126,rv_vl113);
iv rv_v128=i_splat((int32_t)(2),rv_vl113);
mv rv_v129=f_ge(rv_v118,rv_v121,rv_vl113);
iv rv_v130=i_splat((int32_t)(1),rv_vl113);
iv rv_v131=i_splat((int32_t)(3),rv_vl113);
iv rv_v132=i_sel(rv_v131,rv_v130,rv_v129,rv_vl113);
iv rv_v133=i_sel(rv_v132,rv_v128,rv_v127,rv_vl113);
iv rv_v134=i_sel(rv_v133,rv_v124,rv_v123,rv_vl113);
i_store(&PoolIdx[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v134,rv_vl113);
}
rv_odd111+=2*(int)rv_vl113;}
t9=rv_saved114;
}
{
int rv_saved138=t9;int rv_end136=t9+(int)rv_vl101-1;
for(int rv_odd135=t9+((t9%2)==0);rv_odd135<=rv_end136;){
size_t rv_vl137=f_vl((size_t)((rv_end136-rv_odd135)/2+1));t9=rv_odd135;
{
fv rv_v139=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl137);
fv rv_v140=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl137);
mv rv_v141=f_ge(rv_v139,rv_v140,rv_vl137);
fv rv_v142=f_sel(rv_v140,rv_v139,rv_v141,rv_vl137);
fv rv_v143=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl137);
fv rv_v144=f_load(&Y[0][t5][1][t9],8,rv_vl137);
mv rv_v145=f_ge(rv_v143,rv_v144,rv_vl137);
fv rv_v146=f_sel(rv_v144,rv_v143,rv_v145,rv_vl137);
mv rv_v147=f_ge(rv_v142,rv_v146,rv_vl137);
fv rv_v148=f_sel(rv_v146,rv_v142,rv_v147,rv_vl137);
f_store(&P[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v148,rv_vl137);
}
rv_odd135+=2*(int)rv_vl137;}
t9=rv_saved138;
}
t9+=(int)rv_vl101*1;
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl149=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v150=f_splat((float)(1.0f - 0.1f),rv_vl149);
fv rv_v151=f_load(&bn_running_var[t5],4,rv_vl149);
fv rv_v152=f_mul(rv_v150,rv_v151,rv_vl149);
fv rv_v153=f_splat((float)(0.1f),rv_vl149);
fv rv_v154=f_load(&bn_var[t5],4,rv_vl149);
fv rv_v155=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl149);
fv rv_v156=f_mul(rv_v154,rv_v155,rv_vl149);
fv rv_v157=f_mul(rv_v153,rv_v156,rv_vl149);
fv rv_v158=f_add(rv_v152,rv_v157,rv_vl149);
f_store(&bn_running_var[t5],4,rv_v158,rv_vl149);
}
t5+=(int)rv_vl149*1;
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
{
t9 = 0;
while(t9<=(15)){
size_t rv_vl159=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v160=f_load(&R[t7 - 62][t5][t9],4,rv_vl159);
fv rv_v161=f_splat((float)(bn_mean[t5]),rv_vl159);
fv rv_v162=f_sub(rv_v160,rv_v161,rv_vl159);
fv rv_v163=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl159);
fv rv_v164=f_mul(rv_v162,rv_v163,rv_vl159);
f_store(&Xnorm[t7 - 62][t5][0][t9],4,rv_v164,rv_vl159);
fv rv_v165=f_splat((float)(bn_gamma[t5]),rv_vl159);
fv rv_v166=f_mul(rv_v165,rv_v164,rv_vl159);
fv rv_v167=f_splat((float)(bn_beta[t5]),rv_vl159);
fv rv_v168=f_add(rv_v166,rv_v167,rv_vl159);
f_store(&Y[t7 - 62][t5][0][t9],4,rv_v168,rv_vl159);
}
t9+=(int)rv_vl159*1;
}
}
for(t9 = 1;t9 <= 15;t9++){
Xnorm[t7 - 62][t5][t9][0] = (R[t7 - 62][t5][18 * t9] - bn_mean[t5]) * bn_invstd[t7 - 62][t5];
Y[t7 - 62][t5][t9][0] = (bn_gamma[t5] * Xnorm[t7 - 62][t5][t9][0]) + bn_beta[t5];
{
t11 = 1;
while(t11<=(15)){
size_t rv_vl169=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v170=f_load(&R[t7 - 62][t5][(18 * t9) + t11],4,rv_vl169);
fv rv_v171=f_splat((float)(bn_mean[t5]),rv_vl169);
fv rv_v172=f_sub(rv_v170,rv_v171,rv_vl169);
fv rv_v173=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl169);
fv rv_v174=f_mul(rv_v172,rv_v173,rv_vl169);
f_store(&Xnorm[t7 - 62][t5][t9][t11],4,rv_v174,rv_vl169);
fv rv_v175=f_splat((float)(bn_gamma[t5]),rv_vl169);
fv rv_v176=f_mul(rv_v175,rv_v174,rv_vl169);
fv rv_v177=f_splat((float)(bn_beta[t5]),rv_vl169);
fv rv_v178=f_add(rv_v176,rv_v177,rv_vl169);
f_store(&Y[t7 - 62][t5][t9][t11],4,rv_v178,rv_vl169);
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved182=t11;int rv_end180=t11+(int)rv_vl169-1;
for(int rv_odd179=t11+((t11%2)==0);rv_odd179<=rv_end180;){
size_t rv_vl181=f_vl((size_t)((rv_end180-rv_odd179)/2+1));t11=rv_odd179;
{
fv rv_v183=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl181);
fv rv_v184=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl181);
mv rv_v185=f_ge(rv_v183,rv_v184,rv_vl181);
fv rv_v186=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl181);
mv rv_v187=f_ge(rv_v183,rv_v186,rv_vl181);
mv rv_v188=m_and(rv_v185,rv_v187,rv_vl181);
fv rv_v189=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl181);
mv rv_v190=f_ge(rv_v183,rv_v189,rv_vl181);
mv rv_v191=m_and(rv_v188,rv_v190,rv_vl181);
iv rv_v192=i_splat((int32_t)(0),rv_vl181);
mv rv_v193=f_ge(rv_v184,rv_v186,rv_vl181);
mv rv_v194=f_ge(rv_v184,rv_v189,rv_vl181);
mv rv_v195=m_and(rv_v193,rv_v194,rv_vl181);
iv rv_v196=i_splat((int32_t)(2),rv_vl181);
mv rv_v197=f_ge(rv_v186,rv_v189,rv_vl181);
iv rv_v198=i_splat((int32_t)(1),rv_vl181);
iv rv_v199=i_splat((int32_t)(3),rv_vl181);
iv rv_v200=i_sel(rv_v199,rv_v198,rv_v197,rv_vl181);
iv rv_v201=i_sel(rv_v200,rv_v196,rv_v195,rv_vl181);
iv rv_v202=i_sel(rv_v201,rv_v192,rv_v191,rv_vl181);
i_store(&PoolIdx[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v202,rv_vl181);
}
rv_odd179+=2*(int)rv_vl181;}
t11=rv_saved182;
}
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved206=t11;int rv_end204=t11+(int)rv_vl169-1;
for(int rv_odd203=t11+((t11%2)==0);rv_odd203<=rv_end204;){
size_t rv_vl205=f_vl((size_t)((rv_end204-rv_odd203)/2+1));t11=rv_odd203;
{
fv rv_v207=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl205);
fv rv_v208=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl205);
mv rv_v209=f_ge(rv_v207,rv_v208,rv_vl205);
fv rv_v210=f_sel(rv_v208,rv_v207,rv_v209,rv_vl205);
fv rv_v211=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl205);
fv rv_v212=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl205);
mv rv_v213=f_ge(rv_v211,rv_v212,rv_vl205);
fv rv_v214=f_sel(rv_v212,rv_v211,rv_v213,rv_vl205);
mv rv_v215=f_ge(rv_v210,rv_v214,rv_vl205);
fv rv_v216=f_sel(rv_v214,rv_v210,rv_v215,rv_vl205);
f_store(&P[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v216,rv_vl205);
}
rv_odd203+=2*(int)rv_vl205;}
t11=rv_saved206;
}
}
t11+=(int)rv_vl169*1;
}
}
}
}
}
}
}
}
}

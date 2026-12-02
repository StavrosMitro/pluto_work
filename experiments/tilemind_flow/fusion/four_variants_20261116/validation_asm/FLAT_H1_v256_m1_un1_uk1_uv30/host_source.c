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
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = 2 * t4;t7 <= ((2 * t4) + 1);t7++){
{
t9 = 0;
while(t9<=(287)){
size_t rv_vl5=f_vl((size_t)(((287)-t9)/1+1));
{
fv rv_v6=f_splat((float)(bias[t5]),rv_vl5);
f_store(&O[t7][t5][t9],4,rv_v6,rv_vl5);
}
t9+=(int)rv_vl5*1;
}
}
{
long v_origin;
size_t rv_region7_vl=8;float vr[32][8];
v_origin=0;
for(size_t z=0;z<rv_region7_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5][v_origin + 16])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7][t5][v_origin + 24])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][v_origin + 32])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5][v_origin + 40])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[6][z]=*(float*)((char*)(&O[t7][t5][v_origin + 48])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[7][z]=*(float*)((char*)(&O[t7][t5][v_origin + 56])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[8][z]=*(float*)((char*)(&O[t7][t5][v_origin + 64])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[9][z]=*(float*)((char*)(&O[t7][t5][v_origin + 72])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[10][z]=*(float*)((char*)(&O[t7][t5][v_origin + 80])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[11][z]=*(float*)((char*)(&O[t7][t5][v_origin + 88])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[12][z]=*(float*)((char*)(&O[t7][t5][v_origin + 96])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[13][z]=*(float*)((char*)(&O[t7][t5][v_origin + 104])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[14][z]=*(float*)((char*)(&O[t7][t5][v_origin + 112])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[15][z]=*(float*)((char*)(&O[t7][t5][v_origin + 120])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[16][z]=*(float*)((char*)(&O[t7][t5][v_origin + 128])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[17][z]=*(float*)((char*)(&O[t7][t5][v_origin + 136])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[18][z]=*(float*)((char*)(&O[t7][t5][v_origin + 144])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[19][z]=*(float*)((char*)(&O[t7][t5][v_origin + 152])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[20][z]=*(float*)((char*)(&O[t7][t5][v_origin + 160])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[21][z]=*(float*)((char*)(&O[t7][t5][v_origin + 168])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[22][z]=*(float*)((char*)(&O[t7][t5][v_origin + 176])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[23][z]=*(float*)((char*)(&O[t7][t5][v_origin + 184])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[24][z]=*(float*)((char*)(&O[t7][t5][v_origin + 192])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[25][z]=*(float*)((char*)(&O[t7][t5][v_origin + 200])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[26][z]=*(float*)((char*)(&O[t7][t5][v_origin + 208])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[27][z]=*(float*)((char*)(&O[t7][t5][v_origin + 216])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[28][z]=*(float*)((char*)(&O[t7][t5][v_origin + 224])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[29][z]=*(float*)((char*)(&O[t7][t5][v_origin + 232])+z*(4));
for(t9 = 0;t9 <= 63;t9++){
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 8)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 8)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 8)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 8)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 8)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 8)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 16)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 16)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 16)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 16)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 24)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 16)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 16)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 24)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 24)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 24)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 24)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 24)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 24)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 24)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 24)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 32)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 32)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 32)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 32)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 40)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 32)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 32)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 40)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 40)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 40)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 40)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 40)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 40)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 40)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 40)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 48)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[6][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 48)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 48)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 48)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[6][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 48)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 56)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 48)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[6][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 48)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[6][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 56)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 56)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[7][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 56)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 56)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 56)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[7][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 56)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 56)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[7][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 56)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[7][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 64)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[8][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 64)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 64)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 64)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[8][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 64)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 72)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 64)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[8][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 64)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[8][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 72)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 72)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[9][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 72)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 72)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 72)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[9][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 72)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 72)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[9][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 72)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[9][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 80)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[10][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 80)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 80)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 80)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[10][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 80)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 88)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 80)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[10][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 80)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[10][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 88)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 88)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[11][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 88)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 88)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 88)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[11][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 88)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 88)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[11][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 88)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[11][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 96)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[12][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 96)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 96)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 96)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[12][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 96)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 104)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 96)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[12][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 96)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[12][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 104)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 104)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[13][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 104)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 104)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 104)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[13][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 104)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 104)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[13][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 104)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[13][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[14][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[14][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 112)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[14][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[14][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 112)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[14][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[14][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[14][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 112)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 112)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[14][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[14][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 112)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[14][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[14][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[14][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 120)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 112)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[14][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[14][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 112)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[14][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[14][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[15][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 120)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 120)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[15][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[15][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 120)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[15][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[15][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 120)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 120)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[15][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[15][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 120)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[15][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[15][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[15][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 128)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 120)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[15][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[15][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 120)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[15][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[15][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 128)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 128)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[16][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 128)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 128)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 128)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[16][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 128)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[16][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 136)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 128)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[16][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 128)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[16][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[17][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[17][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 136)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 136)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[17][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[17][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 136)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[17][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[17][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[17][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 136)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 136)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[17][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[17][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 136)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[17][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[17][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[17][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 144)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 136)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[17][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[17][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 136)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[17][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[17][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[18][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 144)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 144)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[18][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[18][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 144)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[18][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[18][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 144)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 144)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[18][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[18][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 144)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[18][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[18][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[18][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 152)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 144)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[18][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[18][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 144)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[18][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[18][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[19][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 152)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 152)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[19][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[19][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 152)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[19][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[19][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 152)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 152)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[19][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[19][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 152)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[19][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[19][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[19][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 160)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 152)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[19][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[19][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 152)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[19][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[19][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[20][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[20][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 160)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 160)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[20][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[20][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 160)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[20][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[20][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[20][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 160)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 160)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[20][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[20][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 160)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[20][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[20][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[20][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 168)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 160)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[20][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[20][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 160)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[20][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[20][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[21][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 168)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 168)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[21][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[21][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 168)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[21][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[21][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 168)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 168)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[21][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[21][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 168)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[21][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[21][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[21][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 176)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 168)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[21][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[21][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 168)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[21][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[21][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[22][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 176)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 176)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[22][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[22][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 176)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[22][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[22][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 176)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 176)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[22][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[22][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 176)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[22][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[22][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[22][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 184)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 176)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[22][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[22][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 176)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[22][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[22][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[23][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[23][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 184)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 184)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[23][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[23][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 184)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[23][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[23][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[23][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 184)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 184)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[23][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[23][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 184)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[23][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[23][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[23][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 192)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 184)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[23][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[23][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 184)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[23][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[23][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[24][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[24][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 192)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 192)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[24][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[24][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 192)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[24][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[24][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[24][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[24][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 192)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 192)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[24][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[24][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 192)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[24][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[24][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[24][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[24][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 200)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 192)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[24][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[24][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 192)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[24][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[24][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[25][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[25][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 200)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 200)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[25][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[25][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 200)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[25][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[25][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[25][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[25][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 200)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 200)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[25][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[25][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 200)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[25][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[25][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[25][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[25][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 208)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 200)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[25][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[25][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 200)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[25][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[25][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[26][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[26][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 208)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 208)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[26][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[26][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 208)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[26][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[26][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[26][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[26][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 208)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 208)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[26][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[26][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 208)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[26][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[26][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[26][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[26][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 216)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 208)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[26][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[26][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 208)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[26][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[26][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[27][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[27][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 216)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 216)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[27][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[27][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 216)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[27][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[27][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[27][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[27][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 216)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 216)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[27][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[27][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 216)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[27][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[27][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[27][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[27][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 224)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 216)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[27][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[27][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 216)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[27][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[27][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[28][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[28][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 224)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 224)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[28][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[28][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 224)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[28][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[28][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[28][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[28][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 224)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 224)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[28][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[28][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 224)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[28][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[28][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[28][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[28][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 232)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 224)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[28][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[28][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 224)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[28][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[28][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[29][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[29][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[30][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 232)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 232)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[29][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[29][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 232)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[29][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[29][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[29][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[29][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[31][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 232)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 232)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[29][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[29][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[30][z]=vr[30][z+1];vr[30][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 232)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[29][z]=__builtin_fmaf(vr[30][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[29][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[29][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[29][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 232)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[29][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[29][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[31][z]=vr[31][z+1];vr[31][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 232)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[29][z]=__builtin_fmaf(vr[31][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[29][z]);
}
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 8])[z]=vr[1][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 16])[z]=vr[2][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 24])[z]=vr[3][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 32])[z]=vr[4][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 40])[z]=vr[5][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 48])[z]=vr[6][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 56])[z]=vr[7][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 64])[z]=vr[8][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 72])[z]=vr[9][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 80])[z]=vr[10][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 88])[z]=vr[11][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 96])[z]=vr[12][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 104])[z]=vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 112])[z]=vr[14][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 120])[z]=vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 128])[z]=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 136])[z]=vr[17][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 144])[z]=vr[18][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 152])[z]=vr[19][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 160])[z]=vr[20][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 168])[z]=vr[21][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 176])[z]=vr[22][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 184])[z]=vr[23][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 192])[z]=vr[24][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 200])[z]=vr[25][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 208])[z]=vr[26][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 216])[z]=vr[27][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 224])[z]=vr[28][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 232])[z]=vr[29][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 8])[z]=vr[1][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 16])[z]=vr[2][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 24])[z]=vr[3][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 32])[z]=vr[4][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 40])[z]=vr[5][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[6][z]=vr[6][z]>0.0f?vr[6][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 48])[z]=vr[6][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[7][z]=vr[7][z]>0.0f?vr[7][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 56])[z]=vr[7][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[8][z]=vr[8][z]>0.0f?vr[8][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 64])[z]=vr[8][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[9][z]=vr[9][z]>0.0f?vr[9][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 72])[z]=vr[9][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[10][z]=vr[10][z]>0.0f?vr[10][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 80])[z]=vr[10][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[11][z]=vr[11][z]>0.0f?vr[11][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 88])[z]=vr[11][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[12][z]=vr[12][z]>0.0f?vr[12][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 96])[z]=vr[12][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[13][z]=vr[13][z]>0.0f?vr[13][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 104])[z]=vr[13][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[14][z]=vr[14][z]>0.0f?vr[14][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 112])[z]=vr[14][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[15][z]=vr[15][z]>0.0f?vr[15][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 120])[z]=vr[15][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[16][z]=vr[16][z]>0.0f?vr[16][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 128])[z]=vr[16][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[17][z]=vr[17][z]>0.0f?vr[17][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 136])[z]=vr[17][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[18][z]=vr[18][z]>0.0f?vr[18][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 144])[z]=vr[18][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[19][z]=vr[19][z]>0.0f?vr[19][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 152])[z]=vr[19][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[20][z]=vr[20][z]>0.0f?vr[20][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 160])[z]=vr[20][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[21][z]=vr[21][z]>0.0f?vr[21][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 168])[z]=vr[21][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[22][z]=vr[22][z]>0.0f?vr[22][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 176])[z]=vr[22][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[23][z]=vr[23][z]>0.0f?vr[23][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 184])[z]=vr[23][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[24][z]=vr[24][z]>0.0f?vr[24][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 192])[z]=vr[24][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[25][z]=vr[25][z]>0.0f?vr[25][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 200])[z]=vr[25][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[26][z]=vr[26][z]>0.0f?vr[26][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 208])[z]=vr[26][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[27][z]=vr[27][z]>0.0f?vr[27][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 216])[z]=vr[27][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[28][z]=vr[28][z]>0.0f?vr[28][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 224])[z]=vr[28][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[29][z]=vr[29][z]>0.0f?vr[29][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 232])[z]=vr[29][z];
v_origin=(0)+240;
for(size_t z=0;z<rv_region7_vl;z++) vr[0][z]=*(float*)((char*)(&O[t7][t5][v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[1][z]=*(float*)((char*)(&O[t7][t5][v_origin + 8])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[2][z]=*(float*)((char*)(&O[t7][t5][v_origin + 16])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[3][z]=*(float*)((char*)(&O[t7][t5][v_origin + 24])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[4][z]=*(float*)((char*)(&O[t7][t5][v_origin + 32])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++) vr[5][z]=*(float*)((char*)(&O[t7][t5][v_origin + 40])+z*(4));
for(t9 = 0;t9 <= 63;t9++){
for(size_t z=0;z<rv_region7_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + v_origin])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[0][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + v_origin]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[0][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 8)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 8)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 8)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 8)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 8)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 8)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[1][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 8)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[1][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 16)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 16)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 16)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 16)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 16)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 24)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 16)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[2][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 16)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[2][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 24)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 24)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 24)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 24)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 24)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 24)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 24)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[3][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 24)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[3][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 32)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[4][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 32)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 32)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 32)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[4][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 32)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)) + (v_origin + 40)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 32)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[4][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 32)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[4][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[6][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)) + (v_origin + 40)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)) + (v_origin + 40)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)) + (v_origin + 40)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 0)][(((-2) * t9) - (2 * ((2 * t9) + 0))) + (((2 * t9) + (2 * ((2 * t9) + 0))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 0)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++) vr[7][z]=*(float*)((char*)(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)) + (v_origin + 40)])+z*(4));
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)) + (v_origin + 40)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[6][z]=vr[6][z+1];vr[6][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)) + (v_origin + 40)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[6][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 1)][(((-2) * t9) - (2 * ((2 * t9) + 1))) + (((2 * t9) + (2 * ((2 * t9) + 1))) + 2)]),vr[5][z]);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 0)]),vr[5][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)) + (v_origin + 40)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 1)]),vr[5][z]);
for(size_t z=0;z+1<rv_region7_vl;z++) vr[7][z]=vr[7][z+1];vr[7][rv_region7_vl-1]=*(&I[t7][t9][((((-38) * t9) + (16 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)) + (v_origin + 40)]+rv_region7_vl-1);
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=__builtin_fmaf(vr[7][z],(W[t5][t9][((-2) * t9) + ((2 * t9) + 2)][(((-2) * t9) - (2 * ((2 * t9) + 2))) + (((2 * t9) + (2 * ((2 * t9) + 2))) + 2)]),vr[5][z]);
}
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 8])[z]=vr[1][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 16])[z]=vr[2][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 24])[z]=vr[3][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 32])[z]=vr[4][z];
for(size_t z=0;z<rv_region7_vl;z++) (&O[t7][t5][v_origin + 40])[z]=vr[5][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[0][z]=vr[0][z]>0.0f?vr[0][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin])[z]=vr[0][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[1][z]=vr[1][z]>0.0f?vr[1][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 8])[z]=vr[1][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[2][z]=vr[2][z]>0.0f?vr[2][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 16])[z]=vr[2][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[3][z]=vr[3][z]>0.0f?vr[3][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 24])[z]=vr[3][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[4][z]=vr[4][z]>0.0f?vr[4][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 32])[z]=vr[4][z];
for(size_t z=0;z<rv_region7_vl;z++)vr[5][z]=vr[5][z]>0.0f?vr[5][z]:0.0f;
for(size_t z=0;z<rv_region7_vl;z++) (&R[t7][t5][v_origin + 40])[z]=vr[5][z];
}
{
long v_origin;
size_t rv_region8_vl=8;float vr[32][8];
vr[0][0]=bn_sum[t5];
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=8){
for(size_t z=0;z<rv_region8_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7][t5][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region8_vl;z++) vr[0][0]+=vr[1][z];
}
}
bn_sum[t5]=vr[0][0];
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl9=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v10=f_load(&bn_sum[t5],4,rv_vl9);
fv rv_v11=f_splat((float)(1.0f / 8192),rv_vl9);
fv rv_v12=f_mul(rv_v10,rv_v11,rv_vl9);
f_store(&bn_mean[t5],4,rv_v12,rv_vl9);
}
t5+=(int)rv_vl9*1;
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl13=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v14=f_splat((float)(1.0f - 0.1f),rv_vl13);
fv rv_v15=f_load(&bn_running_mean[t5],4,rv_vl13);
fv rv_v16=f_mul(rv_v14,rv_v15,rv_vl13);
fv rv_v17=f_splat((float)(0.1f),rv_vl13);
fv rv_v18=f_load(&bn_mean[t5],4,rv_vl13);
fv rv_v19=f_mul(rv_v17,rv_v18,rv_vl13);
fv rv_v20=f_add(rv_v16,rv_v19,rv_vl13);
f_store(&bn_running_mean[t5],4,rv_v20,rv_vl13);
}
t5+=(int)rv_vl13*1;
}
}
for(t4 = 15;t4 <= 31;t4++){
{
for(t5 = 32 * t2;t5 <= (((32 * t2) + 31) - 28);t5 += 29){
for(t7 = max(31, 2 * t4);t7 <= min(62, (2 * t4) + 1);t7++){
long v_origin;
size_t rv_region21_vl=8;float vr[32][8];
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
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=8){
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 1][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[0][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 1]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 2][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[1][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 2]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 3][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[2][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 3]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 4][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[3][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 4]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 5][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[4][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 5]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 6][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[5][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 6]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 7][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[6][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 7]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 8][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[7][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 8]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 9][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[8][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 9]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 10][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[9][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 10]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 11][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[10][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 11]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 12][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[11][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 12]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 13][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[12][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 13]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 14][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[13][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 14]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 15][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[14][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 15]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 16][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[15][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 16]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 17][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[16][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 17]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 18][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[17][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 18]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 19][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[18][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 19]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 20][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[19][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 20]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 21][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[20][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 21]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 22][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[21][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 22]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 23][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[22][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 23]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 24][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[23][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 24]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 25][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[24][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 25]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 26][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[25][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 26]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[30][z]=*(float*)((char*)(&R[t7 - 31][t5 + 27][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[26][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[30][z]-(bn_mean[t5 + 27]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[29][z]=*(float*)((char*)(&R[t7 - 31][t5 + 28][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region21_vl;z++) vr[27][0]+=vr[31][z];
for(size_t z=0;z<rv_region21_vl;z++){float d=vr[29][z]-(bn_mean[t5 + 28]);vr[31][z]=d*d;}
for(size_t z=0;z<rv_region21_vl;z++) vr[28][0]+=vr[31][z];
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
size_t rv_region22_vl=8;float vr[32][8];
vr[0][0]=bn_sqsum[t5];
for(t9 = 0;t9 <= 15;t9++){
for(v_origin=15 * t9;v_origin<(15 * t9)+16;v_origin+=8){
for(size_t z=0;z<rv_region22_vl;z++) vr[1][z]=*(float*)((char*)(&R[t7 - 31][t5][(3 * t9) + v_origin])+z*(4));
for(size_t z=0;z<rv_region22_vl;z++){float d=vr[1][z]-(bn_mean[t5]);vr[3][z]=d*d;}
for(size_t z=0;z<rv_region22_vl;z++) vr[0][0]+=vr[3][z];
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
size_t rv_vl23=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v24=f_load(&bn_sqsum[t5],4,rv_vl23);
fv rv_v25=f_splat((float)(1.0f / 8192),rv_vl23);
fv rv_v26=f_mul(rv_v24,rv_v25,rv_vl23);
f_store(&bn_var[t5],4,rv_v26,rv_vl23);
}
t5+=(int)rv_vl23*1;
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
size_t rv_vl27=f_vl((size_t)((((2 * t4) + 1)-t7)/1+1));
{
fv rv_v28=f_load(&R[0][t5][t7],4,rv_vl27);
fv rv_v29=f_splat((float)(bn_mean[t5]),rv_vl27);
fv rv_v30=f_sub(rv_v28,rv_v29,rv_vl27);
fv rv_v31=f_splat((float)(bn_invstd[0][t5]),rv_vl27);
fv rv_v32=f_mul(rv_v30,rv_v31,rv_vl27);
f_store(&Xnorm[0][t5][0][t7],4,rv_v32,rv_vl27);
fv rv_v33=f_splat((float)(bn_gamma[t5]),rv_vl27);
fv rv_v34=f_mul(rv_v33,rv_v32,rv_vl27);
fv rv_v35=f_splat((float)(bn_beta[t5]),rv_vl27);
fv rv_v36=f_add(rv_v34,rv_v35,rv_vl27);
f_store(&Y[0][t5][0][t7],4,rv_v36,rv_vl27);
}
t7+=(int)rv_vl27*1;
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
size_t rv_vl37=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v38=f_load(&R[0][t5][((18 * 2) * t4) + t9],4,rv_vl37);
fv rv_v39=f_splat((float)(bn_mean[t5]),rv_vl37);
fv rv_v40=f_sub(rv_v38,rv_v39,rv_vl37);
fv rv_v41=f_splat((float)(bn_invstd[0][t5]),rv_vl37);
fv rv_v42=f_mul(rv_v40,rv_v41,rv_vl37);
f_store(&Xnorm[0][t5][2 * t4][t9],4,rv_v42,rv_vl37);
fv rv_v43=f_splat((float)(bn_gamma[t5]),rv_vl37);
fv rv_v44=f_mul(rv_v43,rv_v42,rv_vl37);
fv rv_v45=f_splat((float)(bn_beta[t5]),rv_vl37);
fv rv_v46=f_add(rv_v44,rv_v45,rv_vl37);
f_store(&Y[0][t5][2 * t4][t9],4,rv_v46,rv_vl37);
}
t9+=(int)rv_vl37*1;
}
}
Xnorm[0][t5][(2 * t4) + 1][0] = (R[0][t5][18 * ((2 * t4) + 1)] - bn_mean[t5]) * bn_invstd[0][t5];
Y[0][t5][(2 * t4) + 1][0] = (bn_gamma[t5] * Xnorm[0][t5][(2 * t4) + 1][0]) + bn_beta[t5];
{
t9 = 1;
while(t9<=(15)){
size_t rv_vl47=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v48=f_load(&R[0][t5][(18 * ((2 * t4) + 1)) + t9],4,rv_vl47);
fv rv_v49=f_splat((float)(bn_mean[t5]),rv_vl47);
fv rv_v50=f_sub(rv_v48,rv_v49,rv_vl47);
fv rv_v51=f_splat((float)(bn_invstd[0][t5]),rv_vl47);
fv rv_v52=f_mul(rv_v50,rv_v51,rv_vl47);
f_store(&Xnorm[0][t5][(2 * t4) + 1][t9],4,rv_v52,rv_vl47);
fv rv_v53=f_splat((float)(bn_gamma[t5]),rv_vl47);
fv rv_v54=f_mul(rv_v53,rv_v52,rv_vl47);
fv rv_v55=f_splat((float)(bn_beta[t5]),rv_vl47);
fv rv_v56=f_add(rv_v54,rv_v55,rv_vl47);
f_store(&Y[0][t5][(2 * t4) + 1][t9],4,rv_v56,rv_vl47);
}
{
int rv_saved60=t9;int rv_end58=t9+(int)rv_vl47-1;
for(int rv_odd57=t9+((t9%2)==0);rv_odd57<=rv_end58;){
size_t rv_vl59=f_vl((size_t)((rv_end58-rv_odd57)/2+1));t9=rv_odd57;
{
fv rv_v61=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl59);
fv rv_v62=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl59);
mv rv_v63=f_ge(rv_v61,rv_v62,rv_vl59);
fv rv_v64=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl59);
mv rv_v65=f_ge(rv_v61,rv_v64,rv_vl59);
mv rv_v66=m_and(rv_v63,rv_v65,rv_vl59);
fv rv_v67=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl59);
mv rv_v68=f_ge(rv_v61,rv_v67,rv_vl59);
mv rv_v69=m_and(rv_v66,rv_v68,rv_vl59);
iv rv_v70=i_splat((int32_t)(0),rv_vl59);
mv rv_v71=f_ge(rv_v62,rv_v64,rv_vl59);
mv rv_v72=f_ge(rv_v62,rv_v67,rv_vl59);
mv rv_v73=m_and(rv_v71,rv_v72,rv_vl59);
iv rv_v74=i_splat((int32_t)(2),rv_vl59);
mv rv_v75=f_ge(rv_v64,rv_v67,rv_vl59);
iv rv_v76=i_splat((int32_t)(1),rv_vl59);
iv rv_v77=i_splat((int32_t)(3),rv_vl59);
iv rv_v78=i_sel(rv_v77,rv_v76,rv_v75,rv_vl59);
iv rv_v79=i_sel(rv_v78,rv_v74,rv_v73,rv_vl59);
iv rv_v80=i_sel(rv_v79,rv_v70,rv_v69,rv_vl59);
i_store(&PoolIdx[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v80,rv_vl59);
}
rv_odd57+=2*(int)rv_vl59;}
t9=rv_saved60;
}
{
int rv_saved84=t9;int rv_end82=t9+(int)rv_vl47-1;
for(int rv_odd81=t9+((t9%2)==0);rv_odd81<=rv_end82;){
size_t rv_vl83=f_vl((size_t)((rv_end82-rv_odd81)/2+1));t9=rv_odd81;
{
fv rv_v85=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1],8,rv_vl83);
fv rv_v86=f_load(&Y[0][t5][(2 * t4) + 1][t9 - 1],8,rv_vl83);
mv rv_v87=f_ge(rv_v85,rv_v86,rv_vl83);
fv rv_v88=f_sel(rv_v86,rv_v85,rv_v87,rv_vl83);
fv rv_v89=f_load(&Y[0][t5][((2 * t4) + 1) - 1][t9],8,rv_vl83);
fv rv_v90=f_load(&Y[0][t5][(2 * t4) + 1][t9],8,rv_vl83);
mv rv_v91=f_ge(rv_v89,rv_v90,rv_vl83);
fv rv_v92=f_sel(rv_v90,rv_v89,rv_v91,rv_vl83);
mv rv_v93=f_ge(rv_v88,rv_v92,rv_vl83);
fv rv_v94=f_sel(rv_v92,rv_v88,rv_v93,rv_vl83);
f_store(&P[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2],4,rv_v94,rv_vl83);
}
rv_odd81+=2*(int)rv_vl83;}
t9=rv_saved84;
}
t9+=(int)rv_vl47*1;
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
size_t rv_vl95=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v96=f_load(&R[0][t5][(18 * 1) + t9],4,rv_vl95);
fv rv_v97=f_splat((float)(bn_mean[t5]),rv_vl95);
fv rv_v98=f_sub(rv_v96,rv_v97,rv_vl95);
fv rv_v99=f_splat((float)(bn_invstd[0][t5]),rv_vl95);
fv rv_v100=f_mul(rv_v98,rv_v99,rv_vl95);
f_store(&Xnorm[0][t5][1][t9],4,rv_v100,rv_vl95);
fv rv_v101=f_splat((float)(bn_gamma[t5]),rv_vl95);
fv rv_v102=f_mul(rv_v101,rv_v100,rv_vl95);
fv rv_v103=f_splat((float)(bn_beta[t5]),rv_vl95);
fv rv_v104=f_add(rv_v102,rv_v103,rv_vl95);
f_store(&Y[0][t5][1][t9],4,rv_v104,rv_vl95);
}
{
int rv_saved108=t9;int rv_end106=t9+(int)rv_vl95-1;
for(int rv_odd105=t9+((t9%2)==0);rv_odd105<=rv_end106;){
size_t rv_vl107=f_vl((size_t)((rv_end106-rv_odd105)/2+1));t9=rv_odd105;
{
fv rv_v109=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl107);
fv rv_v110=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl107);
mv rv_v111=f_ge(rv_v109,rv_v110,rv_vl107);
fv rv_v112=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl107);
mv rv_v113=f_ge(rv_v109,rv_v112,rv_vl107);
mv rv_v114=m_and(rv_v111,rv_v113,rv_vl107);
fv rv_v115=f_load(&Y[0][t5][1][t9],8,rv_vl107);
mv rv_v116=f_ge(rv_v109,rv_v115,rv_vl107);
mv rv_v117=m_and(rv_v114,rv_v116,rv_vl107);
iv rv_v118=i_splat((int32_t)(0),rv_vl107);
mv rv_v119=f_ge(rv_v110,rv_v112,rv_vl107);
mv rv_v120=f_ge(rv_v110,rv_v115,rv_vl107);
mv rv_v121=m_and(rv_v119,rv_v120,rv_vl107);
iv rv_v122=i_splat((int32_t)(2),rv_vl107);
mv rv_v123=f_ge(rv_v112,rv_v115,rv_vl107);
iv rv_v124=i_splat((int32_t)(1),rv_vl107);
iv rv_v125=i_splat((int32_t)(3),rv_vl107);
iv rv_v126=i_sel(rv_v125,rv_v124,rv_v123,rv_vl107);
iv rv_v127=i_sel(rv_v126,rv_v122,rv_v121,rv_vl107);
iv rv_v128=i_sel(rv_v127,rv_v118,rv_v117,rv_vl107);
i_store(&PoolIdx[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v128,rv_vl107);
}
rv_odd105+=2*(int)rv_vl107;}
t9=rv_saved108;
}
{
int rv_saved132=t9;int rv_end130=t9+(int)rv_vl95-1;
for(int rv_odd129=t9+((t9%2)==0);rv_odd129<=rv_end130;){
size_t rv_vl131=f_vl((size_t)((rv_end130-rv_odd129)/2+1));t9=rv_odd129;
{
fv rv_v133=f_load(&Y[0][t5][1 - 1][t9 - 1],8,rv_vl131);
fv rv_v134=f_load(&Y[0][t5][1][t9 - 1],8,rv_vl131);
mv rv_v135=f_ge(rv_v133,rv_v134,rv_vl131);
fv rv_v136=f_sel(rv_v134,rv_v133,rv_v135,rv_vl131);
fv rv_v137=f_load(&Y[0][t5][1 - 1][t9],8,rv_vl131);
fv rv_v138=f_load(&Y[0][t5][1][t9],8,rv_vl131);
mv rv_v139=f_ge(rv_v137,rv_v138,rv_vl131);
fv rv_v140=f_sel(rv_v138,rv_v137,rv_v139,rv_vl131);
mv rv_v141=f_ge(rv_v136,rv_v140,rv_vl131);
fv rv_v142=f_sel(rv_v140,rv_v136,rv_v141,rv_vl131);
f_store(&P[0][t5][(1 - 1) / 2][(t9 - 1) / 2],4,rv_v142,rv_vl131);
}
rv_odd129+=2*(int)rv_vl131;}
t9=rv_saved132;
}
t9+=(int)rv_vl95*1;
}
}
}
}
}
{
t5 = 32 * t2;
while(t5<=((32 * t2) + 31)){
size_t rv_vl143=f_vl((size_t)((((32 * t2) + 31)-t5)/1+1));
{
fv rv_v144=f_splat((float)(1.0f - 0.1f),rv_vl143);
fv rv_v145=f_load(&bn_running_var[t5],4,rv_vl143);
fv rv_v146=f_mul(rv_v144,rv_v145,rv_vl143);
fv rv_v147=f_splat((float)(0.1f),rv_vl143);
fv rv_v148=f_load(&bn_var[t5],4,rv_vl143);
fv rv_v149=f_splat((float)(((float) 8192) / (((float) 8192) - 1.0f)),rv_vl143);
fv rv_v150=f_mul(rv_v148,rv_v149,rv_vl143);
fv rv_v151=f_mul(rv_v147,rv_v150,rv_vl143);
fv rv_v152=f_add(rv_v146,rv_v151,rv_vl143);
f_store(&bn_running_var[t5],4,rv_v152,rv_vl143);
}
t5+=(int)rv_vl143*1;
}
}
for(t4 = 31;t4 <= 46;t4++){
for(t5 = 32 * t2;t5 <= ((32 * t2) + 31);t5++){
for(t7 = max(63, 2 * t4);t7 <= ((2 * t4) + 1);t7++){
bn_invstd[t7 - 62][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
{
t9 = 0;
while(t9<=(15)){
size_t rv_vl153=f_vl((size_t)(((15)-t9)/1+1));
{
fv rv_v154=f_load(&R[t7 - 62][t5][t9],4,rv_vl153);
fv rv_v155=f_splat((float)(bn_mean[t5]),rv_vl153);
fv rv_v156=f_sub(rv_v154,rv_v155,rv_vl153);
fv rv_v157=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl153);
fv rv_v158=f_mul(rv_v156,rv_v157,rv_vl153);
f_store(&Xnorm[t7 - 62][t5][0][t9],4,rv_v158,rv_vl153);
fv rv_v159=f_splat((float)(bn_gamma[t5]),rv_vl153);
fv rv_v160=f_mul(rv_v159,rv_v158,rv_vl153);
fv rv_v161=f_splat((float)(bn_beta[t5]),rv_vl153);
fv rv_v162=f_add(rv_v160,rv_v161,rv_vl153);
f_store(&Y[t7 - 62][t5][0][t9],4,rv_v162,rv_vl153);
}
t9+=(int)rv_vl153*1;
}
}
for(t9 = 1;t9 <= 15;t9++){
Xnorm[t7 - 62][t5][t9][0] = (R[t7 - 62][t5][18 * t9] - bn_mean[t5]) * bn_invstd[t7 - 62][t5];
Y[t7 - 62][t5][t9][0] = (bn_gamma[t5] * Xnorm[t7 - 62][t5][t9][0]) + bn_beta[t5];
{
t11 = 1;
while(t11<=(15)){
size_t rv_vl163=f_vl((size_t)(((15)-t11)/1+1));
{
fv rv_v164=f_load(&R[t7 - 62][t5][(18 * t9) + t11],4,rv_vl163);
fv rv_v165=f_splat((float)(bn_mean[t5]),rv_vl163);
fv rv_v166=f_sub(rv_v164,rv_v165,rv_vl163);
fv rv_v167=f_splat((float)(bn_invstd[t7 - 62][t5]),rv_vl163);
fv rv_v168=f_mul(rv_v166,rv_v167,rv_vl163);
f_store(&Xnorm[t7 - 62][t5][t9][t11],4,rv_v168,rv_vl163);
fv rv_v169=f_splat((float)(bn_gamma[t5]),rv_vl163);
fv rv_v170=f_mul(rv_v169,rv_v168,rv_vl163);
fv rv_v171=f_splat((float)(bn_beta[t5]),rv_vl163);
fv rv_v172=f_add(rv_v170,rv_v171,rv_vl163);
f_store(&Y[t7 - 62][t5][t9][t11],4,rv_v172,rv_vl163);
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved176=t11;int rv_end174=t11+(int)rv_vl163-1;
for(int rv_odd173=t11+((t11%2)==0);rv_odd173<=rv_end174;){
size_t rv_vl175=f_vl((size_t)((rv_end174-rv_odd173)/2+1));t11=rv_odd173;
{
fv rv_v177=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl175);
fv rv_v178=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl175);
mv rv_v179=f_ge(rv_v177,rv_v178,rv_vl175);
fv rv_v180=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl175);
mv rv_v181=f_ge(rv_v177,rv_v180,rv_vl175);
mv rv_v182=m_and(rv_v179,rv_v181,rv_vl175);
fv rv_v183=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl175);
mv rv_v184=f_ge(rv_v177,rv_v183,rv_vl175);
mv rv_v185=m_and(rv_v182,rv_v184,rv_vl175);
iv rv_v186=i_splat((int32_t)(0),rv_vl175);
mv rv_v187=f_ge(rv_v178,rv_v180,rv_vl175);
mv rv_v188=f_ge(rv_v178,rv_v183,rv_vl175);
mv rv_v189=m_and(rv_v187,rv_v188,rv_vl175);
iv rv_v190=i_splat((int32_t)(2),rv_vl175);
mv rv_v191=f_ge(rv_v180,rv_v183,rv_vl175);
iv rv_v192=i_splat((int32_t)(1),rv_vl175);
iv rv_v193=i_splat((int32_t)(3),rv_vl175);
iv rv_v194=i_sel(rv_v193,rv_v192,rv_v191,rv_vl175);
iv rv_v195=i_sel(rv_v194,rv_v190,rv_v189,rv_vl175);
iv rv_v196=i_sel(rv_v195,rv_v186,rv_v185,rv_vl175);
i_store(&PoolIdx[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v196,rv_vl175);
}
rv_odd173+=2*(int)rv_vl175;}
t11=rv_saved176;
}
}
if(((t9 + 1) % 2) == 0){
{
int rv_saved200=t11;int rv_end198=t11+(int)rv_vl163-1;
for(int rv_odd197=t11+((t11%2)==0);rv_odd197<=rv_end198;){
size_t rv_vl199=f_vl((size_t)((rv_end198-rv_odd197)/2+1));t11=rv_odd197;
{
fv rv_v201=f_load(&Y[t7 - 62][t5][t9 - 1][t11 - 1],8,rv_vl199);
fv rv_v202=f_load(&Y[t7 - 62][t5][t9][t11 - 1],8,rv_vl199);
mv rv_v203=f_ge(rv_v201,rv_v202,rv_vl199);
fv rv_v204=f_sel(rv_v202,rv_v201,rv_v203,rv_vl199);
fv rv_v205=f_load(&Y[t7 - 62][t5][t9 - 1][t11],8,rv_vl199);
fv rv_v206=f_load(&Y[t7 - 62][t5][t9][t11],8,rv_vl199);
mv rv_v207=f_ge(rv_v205,rv_v206,rv_vl199);
fv rv_v208=f_sel(rv_v206,rv_v205,rv_v207,rv_vl199);
mv rv_v209=f_ge(rv_v204,rv_v208,rv_vl199);
fv rv_v210=f_sel(rv_v208,rv_v204,rv_v209,rv_vl199);
f_store(&P[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2],4,rv_v210,rv_vl199);
}
rv_odd197+=2*(int)rv_vl199;}
t11=rv_saved200;
}
}
t11+=(int)rv_vl163*1;
}
}
}
}
}
}
}
}
}
